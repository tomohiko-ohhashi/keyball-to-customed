"""VIA raw HID read-only dumper. Sends ONLY read commands (whitelist)."""
import hid, json, sys, time

VID, PID = 0x5957, 0x0400
READ_ONLY = {0x01, 0x02, 0x08, 0x0C, 0x0D, 0x0E, 0x11, 0x12}  # get-only commands

def open_dev():
    for d in hid.enumerate(VID, PID):
        if d['usage_page'] == 0xFF60 and d['usage'] == 0x61:
            h = hid.device(); h.open_path(d['path']); return h
    sys.exit('raw HID interface not found')

def cmd(h, data):
    assert data[0] in READ_ONLY, 'refusing non-read command'
    pkt = bytes([0x00]) + bytes(data) + bytes(32 - len(data))
    h.write(pkt)
    r = h.read(32, 1000)
    if not r: raise RuntimeError('timeout')
    r = bytes(r)
    if r[0] == 0xFF: raise RuntimeError(f'unhandled cmd {data[0]:#x}')
    return r

def main(out):
    h = open_dev()
    res = {}
    r = cmd(h, [0x01]); res['protocol_version'] = (r[1] << 8) | r[2]
    for name, vid in [('uptime', 0x01), ('layout_options', 0x02), ('firmware_version', 0x04)]:
        try:
            r = cmd(h, [0x02, vid]); res[name] = int.from_bytes(r[2:6], 'big')
        except Exception as e: res[name] = f'n/a ({e})'
    r = cmd(h, [0x11]); layers = r[1]; res['layer_count'] = layers
    rows, cols = 8, 6
    total = layers * rows * cols * 2
    buf = bytearray(); off = 0
    while off < total:
        n = min(28, total - off)
        r = cmd(h, [0x12, off >> 8, off & 0xFF, n]); buf += r[4:4 + n]; off += n
    res['keymap'] = [[[ (buf[((l*rows+row)*cols+c)*2] << 8) | buf[((l*rows+row)*cols+c)*2+1]
                       for c in range(cols)] for row in range(rows)] for l in range(layers)]
    r = cmd(h, [0x0C]); res['macro_count'] = r[1]
    r = cmd(h, [0x0D]); size = (r[1] << 8) | r[2]; res['macro_buffer_size'] = size
    mb = bytearray(); off = 0
    while off < size:
        n = min(28, size - off)
        r = cmd(h, [0x0E, off >> 8, off & 0xFF, n]); mb += r[4:4 + n]; off += n
    res['macro_buffer_hex'] = mb.hex()
    # rgblight channel (2): brightness/effect/speed/color, read only
    rgb = {}
    for name, vid in [('brightness', 0x80), ('effect', 0x81), ('effect_speed', 0x82), ('color', 0x83)]:
        try:
            r = cmd(h, [0x08, 0x02, vid]); rgb[name] = list(r[3:5])
        except Exception as e: rgb[name] = f'n/a ({e})'
    res['rgblight'] = rgb
    h.close()
    json.dump(res, open(out, 'w'), indent=1)
    print('protocol', res['protocol_version'], 'layers', layers, 'macros', res['macro_count'], 'macro buf', size)

if __name__ == '__main__':
    main(sys.argv[1])
