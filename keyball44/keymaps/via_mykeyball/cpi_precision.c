#include QMK_KEYBOARD_H

// CPIのプレシジョンモード実装
// 細かく動かす（CPI を PRECISION_CPI に下げる）きっかけは3つ。どれか1つでも入っていれば下げ、全部外れたら元の CPI に戻す。
//   - PRC_TOG：押すたびにオン／オフ
//   - PRC_SW ：押している間だけ
//   - PRECISION_LAYER（config.h）のレイヤーに入っている間だけ
#ifdef PRECISION_ENABLE

static uint8_t  latest_cpi    = 1;     // 下げる前の CPI（戻すときに使う）
static bool     cpi_state     = false; // PRC_TOG でオン
static bool     sw_pressed    = false; // PRC_SW を押している
static bool     layer_precise = false; // PRECISION_LAYER に入っている
static bool     applied       = false; // 今 CPI を下げている

static void precision_apply(void) {
    bool want = cpi_state || sw_pressed || layer_precise;
    if (want && !applied) {
        latest_cpi = keyball_get_cpi();
        keyball_set_cpi(PRECISION_CPI);
    } else if (!want && applied) {
        keyball_set_cpi(latest_cpi);
    }
    applied = want;
}

// トグルで切り替え
void precision_toggle(bool pressed) {
    if (!pressed) {
        return;
    }
    cpi_state = !cpi_state;
    precision_apply();
}

// キー押下中だけ切り替え
void precision_switch(bool pressed) {
    sw_pressed = pressed;
    precision_apply();
}

// レイヤーが変わったときに layer_state_set_user から呼ぶ
void precision_layer_update(layer_state_t state) {
#    ifdef PRECISION_LAYER
    layer_precise = layer_state_cmp(state, PRECISION_LAYER);
    precision_apply();
#    endif
}

#endif

// プレジション
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        // レイヤーでLEDの色を変える (未実装)
        #ifdef LAYER_LED_ENABLE
        case LAY_TOG: toggle_layer_led(record->event.pressed); return true;
        #endif

        // CPI変更
        #ifdef PRECISION_ENABLE
        case PRC_SW:  precision_switch(record->event.pressed); return false;
        case PRC_TOG: precision_toggle(record->event.pressed); return false;
        #endif
        // F15 → End（もとは Remap の Macro 0）
        case F15_END:
            if (record->event.pressed) {
                tap_code(KC_F15);
                tap_code(KC_END);
            }
            return false;
        #ifdef OLED_ENABLE
        // アグモンに肉をあげる（custom_oled.c）
        case AGU_FEED:
            if (record->event.pressed) agumon_feed();
            return false;
        #endif
        default: break;
    }
    return true;
}
