import json, re, sys
raw_path, kc_h, outdir = sys.argv[1], sys.argv[2], sys.argv[3]
d = json.load(open(raw_path))

# --- keycode names from QMK 0.22.14 quantum/keycodes.h ---
src = open(kc_h, encoding='utf-8').read()
enum = {}
pairs = re.findall(r'^\s+([A-Z][A-Z0-9_]*)\s*=\s*(0x[0-9A-Fa-f]+),', src, re.M)
allnames = {n for n, _ in pairs}
for name, val in pairs:
    if name.endswith('_MAX') or name + '_MAX' in allnames: continue
    enum.setdefault(int(val, 16), name)
alias = {}
for a, t in re.findall(r'^\s+([A-Z][A-Z0-9_]*)\s*=\s*([A-Z][A-Z0-9_]*),', src, re.M):
    alias.setdefault(t, []).append(a)
NAMES = {}
for v, n in enum.items():
    cands = [n] + alias.get(n, [])
    NAMES[v] = min(cands, key=len)
NAMES[0x00] = 'XXXXXXX'; NAMES[0x01] = '_______'
KB = ['KBC_RST','KBC_SAVE','CPI_I100','CPI_D100','CPI_I1K','CPI_D1K','SCRL_TO','SCRL_MO','SCRL_DVI','SCRL_DVD','AML_TO','AML_I50','AML_D50','SSNP_VRT','SSNP_HOR','SSNP_FRE']
USER = ['LAY_TOG','PRC_TOG','PRC_SW']
# US shifted symbols (QMK names)
SHIFTED = {0x1E:'KC_EXLM',0x1F:'KC_AT',0x20:'KC_HASH',0x21:'KC_DLR',0x22:'KC_PERC',0x23:'KC_CIRC',0x24:'KC_AMPR',0x25:'KC_ASTR',
           0x26:'KC_LPRN',0x27:'KC_RPRN',0x2D:'KC_UNDS',0x2E:'KC_PLUS',0x2F:'KC_LCBR',0x30:'KC_RCBR',0x31:'KC_PIPE',0x33:'KC_COLN',
           0x34:'KC_DQUO',0x35:'KC_TILD',0x36:'KC_LABK',0x37:'KC_RABK',0x38:'KC_QUES'}
MODBITS = [(0x01,'C'),(0x02,'S'),(0x04,'A'),(0x08,'G')]
def modname(m, short=False):
    side = 'R' if m & 0x10 else 'L'
    parts = [side + c for b, c in MODBITS if m & b]
    return '|'.join('MOD_' + p for p in parts)
MOD_FN = {0x01:'LCTL',0x02:'LSFT',0x04:'LALT',0x08:'LGUI'}
def kc(v):
    if v in NAMES and v < 0x100: return NAMES[v]
    if 0x0100 <= v <= 0x1FFF:
        m, b = (v >> 8) & 0x1F, v & 0xFF
        if m == 0x02 and b in SHIFTED: return SHIFTED[b]
        s = kc(b)
        side = 'R' if m & 0x10 else 'L'
        for bit, c in reversed(MODBITS):
            if m & bit: s = f'{side}{ {"C":"CTL","S":"SFT","A":"ALT","G":"GUI"}[c] }({s})'
        return s
    if 0x2000 <= v <= 0x3FFF:
        m, b = (v >> 8) & 0x1F, v & 0xFF
        side = 'R' if m & 0x10 else 'L'
        single = {0x01:'CTL',0x02:'SFT',0x04:'ALT',0x08:'GUI'}
        if (m & 0x0F) in single: return f'{side}{single[m & 0x0F]}_T({kc(b)})'
        return f'MT({modname(m)}, {kc(b)})'
    if 0x4000 <= v <= 0x4FFF: return f'LT({(v >> 8) & 0xF}, {kc(v & 0xFF)})'
    if 0x5000 <= v <= 0x51FF: return f'LM({(v >> 5) & 0xF}, {modname(v & 0x1F)})'
    for base, fn in [(0x5200,'TO'),(0x5220,'MO'),(0x5240,'DF'),(0x5260,'TG'),(0x5280,'OSL'),(0x52C0,'TT')]:
        if base <= v <= base + 0x1F: return f'{fn}({v - base})'
    if 0x52A0 <= v <= 0x52BF: return f'OSM({modname(v & 0x1F)})'
    if 0x5700 <= v <= 0x57FF: return f'TD({v & 0xFF})'
    if 0x7700 <= v <= 0x777F: return f'QK_MACRO_{v - 0x7700}'
    if 0x7E00 <= v <= 0x7E3F: i = v - 0x7E00; return KB[i] if i < len(KB) else f'QK_KB_{i}'
    if 0x7E40 <= v <= 0x7E7F: i = v - 0x7E40; return (USER[i] if i < len(USER) else f'QK_USER_{i}')
    if v in NAMES: return NAMES[v]
    return f'0x{v:04X}'

# matrix -> LAYOUT_universal arg order
L = lambda r, c: (r, c)
order = [[L(r, c) for c in range(6)] + [L(r + 4, c) for c in range(5, -1, -1)] for r in range(3)]
order.append([L(3, c) for c in range(1, 6)] + [L(7, c) for c in range(5, 0, -1)])

km = d['keymap']
names = [[[kc(km[l][r][c]) for c in range(6)] for r in range(8)] for l in range(len(km))]

# --- macros ---
buf = bytes.fromhex(d['macro_buffer_hex'])
macros = buf.split(b'\x00')[:d['macro_count']]
def decode_macro(m):
    out, i = [], 0
    while i < len(m):
        if m[i] == 0x01 and i + 1 < len(m):
            t = m[i + 1]
            if t in (1, 2, 3): out.append(({1:'tap',2:'down',3:'up'}[t], kc(m[i + 2]))); i += 3; continue
            if t == 4:
                j = m.index(b'|'[0], i + 2); out.append(('delay', int(m[i + 2:j]))); i = j + 1; continue
            if t in (5, 6, 7):
                out.append(({5:'tap',6:'down',7:'up'}[t], kc((m[i + 2] << 8) | m[i + 3]))); i += 4; continue
        j = i
        while j < len(m) and m[j] != 0x01: j += 1
        out.append(('text', m[i:j].decode('utf-8', 'replace'))); i = j
    return out
dm = [decode_macro(m) for m in macros]
def via_macro(steps):  # VIA save-format string
    s = ''
    for k, v in steps:
        if k == 'text': s += v
        elif k == 'delay': s += '{%d}' % v
        elif k == 'tap': s += '{%s}' % v
        elif k == 'down': s += '{+%s}' % v
        elif k == 'up': s += '{-%s}' % v
    return s
def human_macro(steps):
    if not steps: return '（空）'
    t = {'tap':'押す','down':'押しっぱなし','up':'はなす'}
    return ' → '.join(f'「{v}」を入力' if k == 'text' else f'{v}ミリ秒まつ' if k == 'delay' else f'{v} を{t[k]}' for k, v in steps)

# --- VIA-like JSON ---
via = {'name': 'Keyball44', 'vendorProductId': (0x5957 << 16) | 0x0400,
       'macros': [via_macro(s) for s in dm],
       'layers': [[{'_______':'KC_TRNS','XXXXXXX':'KC_NO'}.get(names[l][r][c], names[l][r][c]).replace(', ', ',') for r in range(8) for c in range(6)] for l in range(len(km))],
       'encoders': []}
json.dump(via, open(f'{outdir}/keyball44_current_via.json', 'w', encoding='utf-8'), indent=2, ensure_ascii=False)

# --- keymap.c style ---
lines = ['// clang-format off', 'const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {']
for l in range(len(km)):
    lines.append(f'  [{l}] = LAYOUT_universal(')
    for ri, row in enumerate(order):
        cells = [names[l][r][c] for r, c in row]
        cells = ['_______' if x == '_______' else x for x in cells]
        if ri < 3:
            left = ' , '.join(f'{x:<9}' for x in cells[:6]); right = ' , '.join(f'{x:<9}' for x in cells[6:])
            lines.append(f'    {left},                                        {right},')
        else:
            left = ' , '.join(cells[:5]); right = ' , '.join(cells[5:])
            lines.append(f'              {left},                  {right}')
    lines.append('  ),' if l < len(km) - 1 else '  ),')
    lines.append('')
lines += ['};', '// clang-format on']
open(f'{outdir}/keyball44_current_keymap.c.txt', 'w', encoding='utf-8').write('\n'.join(lines) + '\n')

# --- markdown ---
md = ['# Keyball44 の今の設定（キーボードから読み出し）', '',
      f'- 読み出した日：{sys.argv[4]}（VIA の raw HID の読み取りコマンドだけを使用。キーボードには書きこんでいない）',
      f'- VIA プロトコル：{d["protocol_version"]}（QMK 0.19 以降の新しいキーコード）',
      f'- レイヤー数：{d["layer_count"]}、マクロ数：{d["macro_count"]}（マクロ用の領域 {d["macro_buffer_size"]} バイト）',
      f'- レイアウトオプション（Ball availability）：{d["layout_options"]}', '',
      '`_______` は下のレイヤーのキーを使う（KC_TRNS）、`XXXXXXX` は何もしない（KC_NO）。',
      'ソースに貼れる形は [keyball44_current_keymap.c.txt](keyball44_current_keymap.c.txt)、VIA の保存形式に近い JSON は [keyball44_current_via.json](keyball44_current_via.json)。', '',
      '## マクロ', '', '| マクロ | 中身 | VIA の書き方 |', '|---|---|---|']
for i, s in enumerate(dm):
    if s or i < 1: md.append(f'| Macro {i} | {human_macro(s)} | `{via_macro(s) or "（空）"}` |')
empty = [i for i, s in enumerate(dm) if not s]
if empty: md += ['', f'Macro {empty[0]}〜{empty[-1]} は空。' if empty == list(range(empty[0], empty[-1] + 1)) else f'空：{empty}']
md += ['', '## レイヤー', '']
hdr = '| | L1 | L2 | L3 | L4 | L5 | L6 | R6 | R5 | R4 | R3 | R2 | R1 |'
for l in range(len(km)):
    md += [f'### レイヤー {l}', '', hdr, '|' + '---|' * 13]
    for ri, row in enumerate(order):
        cells = [names[l][r][c] for r, c in row]
        if ri == 3: cells = [''] + cells[:5] + cells[5:] + ['']
        md.append(f'| {"上中下親"[ri]} | ' + ' | '.join(f'`{x}`' if x else '' for x in cells) + ' |')
    md.append('')
md += ['## 生データ', '', 'レイヤーごとのキーコード（16進、行列の順）は [keyball44_current_raw.json](keyball44_current_raw.json)。']
open(f'{outdir}/README.md', 'w', encoding='utf-8').write('\n'.join(md) + '\n')
print('\n'.join(md[:20]))
