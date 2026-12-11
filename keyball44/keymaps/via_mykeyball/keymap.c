/*
Copyright 2022 @Yowkees
Copyright 2022 MURAOKA Taro (aka KoRoN, @kaoriya)

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include QMK_KEYBOARD_H

#include "quantum.h"

#ifdef PRECISION_ENABLE
void precision_layer_update(layer_state_t state); // cpi_precision.c
#endif

// マウスプレシジョンモードキーコード
// キーマップの任意の場所に「PRC_TOG」、「PRC_SW」を追加
// 例：
//  [3] = LAYOUT_universal(
//    RGB_TOG  , LAY_TOG  , PRC_TOG, PRC_SW
enum my_keyball_keycodes {
    LAY_TOG = KEYBALL_SAFE_RANGE, // レイヤーLEDトグル
    PRC_TOG,                      // Precision モードトグル REMAP User 1 キーで設定
    PRC_SW,                       // Precision モードスイッチ REMAP User 2 キーで設定
    F15_END,                      // F15 → End と続けて押す（もとは Remap の Macro 0。書きこんでも消えないようソースに入れた）。REMAP User 3
    AGU_FEED,                     // アグモンに肉をあげる（サブ側の OLED で食べる）。REMAP User 4（Any なら 0x7E44）
};

// キー配置は、2026-12-11 にキーボードから読み出した Remap（VIA）の配置をそのまま写したもの（backup/2026-12-11/）。
// 書きこむと Remap で変えた配置はこのソースの配置に戻る（VIA はビルド日が変わると初期化する）ので、
// Remap で変えたらここにも写すこと。
// - PC 側のキーボード配列は US（英語）前提。記号は US のキーコードで書く
// - 日本語入力：英数（KC_LNG2）は左親指の長押しレイヤー3のキー、かな（KC_LNG1）はレイヤー2の右親指
// - トラックボールは左右両方（Remap の Ball availability = Dual）。ボールの下になる L32・L33・R33・R32 は押せないが、キーボードの中の値をそのまま写してある
// - レイヤー2の左親指のいちばん外は、もと Remap の Macro 0（F15 → End）。マクロは書きこむと消えるので、同じ動きの F15_END に置きかえた
// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  // 0: 文字（ホームの長押しでレイヤー：D=5、F・J=3、G・H=4）
  [0] = LAYOUT_universal(
    KC_TAB,      KC_Q,        KC_W,        KC_E,        KC_R,        KC_T,                  KC_Y,        KC_U,        KC_I,        KC_O,        KC_P,        KC_ESC,
    KC_LCTL,     KC_A,        KC_S,        LT(5,KC_D),  LT(3,KC_F),  LT(4,KC_G),            LT(4,KC_H),  LT(3,KC_J),  KC_K,        KC_L,        KC_MINS,     KC_RGUI,
    KC_LSFT,     KC_Z,        KC_X,        KC_C,        KC_V,        KC_B,                  KC_N,        KC_M,        KC_COMM,     KC_DOT,      KC_SLSH,     KC_RALT,
    LT(4,KC_F15),KC_LGUI,     LCTL_T(KC_LNG2),LT(2,KC_SPC),LT(3,KC_LNG2),          LT(3,KC_BSPC),LT(2,KC_ENT),LT(5,KC_BSPC),KC_RALT,     KC_F17
  ),

  // 1: マウス（ボールを動かすと自動で入る。A・; は押している間プレシジョン）
  [1] = LAYOUT_universal(
    _______,     _______,     _______,     _______,     _______,     _______,               _______,     _______,     _______,     _______,     _______,     _______,
    _______,     PRC_SW,      KC_BTN2,     LT(1,KC_D),  KC_BTN1,     KC_BTN3,               KC_BTN3,     KC_BTN1,     LT(1,KC_K),  KC_BTN2,     PRC_SW,      _______,
    _______,     _______,     _______,     _______,     _______,     _______,               _______,     _______,     _______,     _______,     _______,     _______,
    _______,     _______,     _______,     KC_SPC,      _______,               _______,     KC_ENT,      KC_BSPC,     _______,     _______
  ),

  // 2: 移動・編集（Space／Enter 長押し）
  [2] = LAYOUT_universal(
    _______,     LCA(KC_TAB), LALT(KC_LEFT),KC_UP,       LALT(KC_RGHT),LCTL(KC_TAB),          KC_INS,      _______,     KC_UP,       _______,     KC_PSCR,     _______,
    _______,     KC_ESC,      KC_LEFT,     KC_DOWN,     KC_RGHT,     KC_PGUP,               KC_TAB,      KC_LEFT,     KC_DOWN,     KC_RGHT,     KC_RGUI,     _______,
    _______,     KC_TAB,      KC_LALT,     KC_LCTL,     KC_LSFT,     KC_PGDN,               KC_LGUI,     KC_PGUP,     KC_PGDN,     KC_HOME,     KC_END,      _______,
    F15_END,     KC_DOT,      _______,     _______,     _______,               KC_LNG2,     KC_LNG1,     KC_BSPC,     _______,     _______
  ),

  // 3: 記号（F・J・英数・BS 長押し。このレイヤーではボールがスクロールになる）
  // 書きこみモード（QK_BOOT）：F か J を押したまま、外側のいちばん上の角（Tab／Esc の位置）。
  // 両方にボールがあると右の親指の QK_BOOT はボールの下で押せないので、角にも置いた（左右とも同じ覚え方）
  [3] = LAYOUT_universal(
    QK_BOOT,     KC_QUOT,     KC_DQUO,     KC_EQL,      KC_ASTR,     KC_TILD,               _______,     _______,     KC_LPRN,     KC_RPRN,     KC_PLUS,     QK_BOOT,
    _______,     KC_AT,       KC_SCLN,     KC_DLR,      _______,     KC_GRV,                KC_HASH,     _______,     KC_LBRC,     KC_RBRC,     _______,     _______,
    _______,     KC_PERC,     KC_EXLM,     KC_CIRC,     KC_PIPE,     KC_BSLS,               KC_AMPR,     KC_COLN,     KC_LCBR,     KC_RCBR,     _______,     _______,
    QK_BOOT,     KBC_RST,     _______,     _______,     _______,               _______,     KC_ENT,      KC_DEL,      _______,     QK_BOOT
  ),

  // 4: ファンクション・Win+数字（G・H・F15 長押し）
  // 左手の外側いちばん上は、アグモンに肉をあげる AGU_FEED（2026-12-11 本人が Remap で User 4 を置いたのを写した）
  [4] = LAYOUT_universal(
    AGU_FEED,    LGUI(KC_1),  LGUI(KC_2),  LGUI(KC_3),  LGUI(KC_4),  LGUI(KC_5),            KC_F1,       KC_F2,       KC_F3,       KC_F4,       KC_F5,       _______,
    _______,     _______,     _______,     _______,     _______,     _______,               KC_F6,       KC_F7,       KC_F8,       KC_F9,       KC_F10,      _______,
    _______,     LALT(KC_F4), _______,     _______,     _______,     _______,               KC_F11,      KC_F12,      _______,     _______,     _______,     _______,
    _______,     _______,     _______,     _______,     _______,               _______,     _______,     _______,     _______,     _______
  ),

  // 5: テンキーとマウス（D 長押し）
  [5] = LAYOUT_universal(
    _______,     _______,     _______,     _______,     _______,     _______,               KC_PSLS,     KC_7,        KC_8,        KC_9,        KC_PMNS,     _______,
    _______,     PRC_SW,      KC_BTN2,     LT(5,KC_D),  KC_BTN1,     KC_BTN3,               KC_PAST,     KC_4,        KC_5,        KC_6,        KC_PPLS,     _______,
    _______,     _______,     _______,     _______,     _______,     _______,               KC_0,        KC_1,        KC_2,        KC_3,        KC_PDOT,     _______,
    _______,     _______,     _______,     KC_SPC,      _______,               _______,     KC_ENT,      KC_BSPC,     _______,     _______
  ),
};
// clang-format on

layer_state_t layer_state_set_user(layer_state_t state) {
    // Auto enable scroll mode when the highest layer is 3
    keyball_set_scroll_mode(get_highest_layer(state) == 3);

    // マウス自動レイヤー切り替えの除外設定 特に除外したいレイヤーがないのでコメントアウト
    #ifdef POINTING_DEVICE_AUTO_MOUSE_ENABLE
    switch(get_highest_layer(remove_auto_mouse_layer(state, true))) {
        // レイヤーで除外
        // case 1:
        //     state = remove_auto_mouse_layer(state, false);
        //     set_auto_mouse_enable(false);
        //     break;
        default:
            set_auto_mouse_enable(true);
            break;
    }
    #endif

    // CPIをレイヤーに応じ変更する（PRECISION_LAYER のレイヤーにいる間だけ PRECISION_CPI に下げる。cpi_precision.c）
    #ifdef PRECISION_ENABLE
    precision_layer_update(state);
    #endif

    return state;
}

#ifdef OLED_ENABLE

#include "lib/oledkit/oledkit.h"

// カスタムOLEDをインポート
#include "custom_oled.c"

// OLED画像回転
oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    // 両側を回転
    // return OLED_ROTATION_270;

    // 片側ずつ回転
    return is_keyboard_master() ? OLED_ROTATION_180 : OLED_ROTATION_270;
}

void oledkit_render_info_user(void) {
    keyball_oled_render_keyinfo();
    keyball_oled_render_ballinfo();
    keyball_oled_render_layerinfo();
}
#endif

// OLEDのサブ(logoを上書きする)
void oledkit_render_logo_user(void) {
  keyball_oled_render_mysub();
}

// コンボキー設定 ここでキーコードを定義する
// #ifdef COMBO_ENABLE
// const uint16_t PROGMEM combo_tab[] = {KC_Q, KC_W, COMBO_END};
// combo_t key_combos[] = {
//     COMBO(combo_tab, KC_TAB),
// };
// #endif

// マウスレイヤー自動切替
#ifdef POINTING_DEVICE_AUTO_MOUSE_ENABLE
void pointing_device_init_user(void) {
    set_auto_mouse_enable(true);
}
#endif

// CPIプレシジョン
#include "cpi_precision.c"
