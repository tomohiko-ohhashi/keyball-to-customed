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
};

// PC 側のキーボード配列は US（英語）前提。
// 2026-12 に JIS 前提から US 前提へ直した（記号が JIS の位置のままだと、US の PC では別の記号が出るため）。
// 親指の KC_LNG1（かな／IME オン）・KC_LNG2（英数／IME オフ）は OS の配列に関係なく効くので、そのまま。
// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  // keymap for default (VIA)
  [0] = LAYOUT_universal(
    KC_ESC   , KC_Q     , KC_W     , KC_E     , KC_R     , KC_T     ,                                        KC_Y     , KC_U     , KC_I     , KC_O     , KC_P     , KC_DEL   ,
    KC_TAB   , KC_A     , KC_S     , KC_D     , KC_F     , KC_G     ,                                        KC_H     , KC_J     , KC_K     , KC_L     , KC_SCLN  , KC_QUOT  ,
    KC_LSFT  , KC_Z     , KC_X     , KC_C     , KC_V     , KC_B     ,                                        KC_N     , KC_M     , KC_COMM  , KC_DOT   , KC_SLSH  , KC_BSLS  ,
              KC_LALT,KC_LGUI,LCTL_T(KC_LNG2)     ,LT(1,KC_SPC),LT(3,KC_LNG1),                  KC_BSPC,LT(2,KC_ENT), RCTL_T(KC_LNG2),     KC_RALT  , KC_PSCR
  ),

  [1] = LAYOUT_universal(
    SSNP_FRE ,  KC_F1   , KC_F2    , KC_F3   , KC_F4    , KC_F5    ,                                         KC_F6    , KC_F7    , KC_F8    , KC_F9    , KC_F10   , KC_F11   ,
    SSNP_VRT ,  _______ , _______  , KC_UP   , KC_ENT   , KC_DEL   ,                                         KC_PGUP  , KC_BTN1  , KC_UP    , KC_BTN2  , KC_BTN3  , KC_F12   ,
    SSNP_HOR ,  _______ , KC_LEFT  , KC_DOWN , KC_RGHT  , KC_BSPC  ,                                         KC_PGDN  , KC_LEFT  , KC_DOWN  , KC_RGHT  , _______  , _______  ,
                  _______  , _______ , _______  ,         _______  , _______  ,                   _______  , _______  , _______       , _______  , _______
  ),

  [2] = LAYOUT_universal(
    _______  , KC_ASTR  , KC_7     , KC_8    , KC_9     , KC_LPRN  ,                                         KC_RPRN  , KC_EXLM  , KC_AMPR  , KC_AT    , KC_DLR   , _______  ,
    _______  , KC_PLUS  , KC_4     , KC_5    , KC_6     , KC_LBRC  ,                                         KC_RBRC  , KC_MINS  , KC_TILD  , KC_HASH  , KC_COLN  , KC_DQUO  ,
    _______  , KC_EQL   , KC_1     , KC_2    , KC_3     , KC_LCBR  ,                                         KC_RCBR  , KC_UNDS  , KC_CIRC  , KC_GRV   , KC_QUES  , KC_PIPE  ,
                  KC_0     , KC_DOT  , _______  ,         _______  , _______  ,                   KC_DEL   , _______  , _______       , _______  , _______
  ),

  [3] = LAYOUT_universal(
    RGB_TOG  , AML_TO   , AML_I50  , AML_D50  , _______  , _______  ,                                        RGB_M_P  , RGB_M_B  , RGB_M_R  , RGB_M_SW , RGB_M_SN , RGB_M_K  ,
    RGB_MOD  , RGB_HUI  , RGB_SAI  , RGB_VAI  , _______  , SCRL_DVI ,                                        RGB_M_X  , RGB_M_G  , RGB_M_T  , RGB_M_TW , _______  , _______  ,
    RGB_RMOD , RGB_HUD  , RGB_SAD  , RGB_VAD  , _______  , SCRL_DVD ,                                        CPI_D1K  , CPI_D100 , CPI_I100 , CPI_I1K  , _______  , KBC_SAVE ,
                  QK_BOOT  , KBC_RST  , _______  ,        _______  , _______  ,                   _______  , _______  , _______       , KBC_RST  , QK_BOOT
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
