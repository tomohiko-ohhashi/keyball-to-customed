/*
This is the c configuration file for the keymap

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

#pragma once

#ifdef RGBLIGHT_ENABLE
// 光りかたの効果。1つ入れるごとに数百バイト増える（2026-12-11 に測った値。残り 1,100 バイトのとき）：
//   STATIC_GRADIENT +244 / ALTERNATING +624 / RGB_TEST +632 / RAINBOW_MOOD +650 / RAINBOW_SWIRL +704
//   KNIGHT +830 / SNAKE +846 / BREATHING +920 / CHRISTMAS +928 / TWINKLE +1,630（入らない）
// 入れたのは RAINBOW_SWIRL（流れる虹）だけ。Remap のライティングの画面で選べる
//#    define RGBLIGHT_EFFECT_BREATHING
//#    define RGBLIGHT_EFFECT_RAINBOW_MOOD
#    define RGBLIGHT_EFFECT_RAINBOW_SWIRL
//#    define RGBLIGHT_EFFECT_SNAKE
//#    define RGBLIGHT_EFFECT_KNIGHT
//#    define RGBLIGHT_EFFECT_CHRISTMAS
//#    define RGBLIGHT_EFFECT_STATIC_GRADIENT
//#    define RGBLIGHT_EFFECT_RGB_TEST
//#    define RGBLIGHT_EFFECT_ALTERNATING
//#    define RGBLIGHT_EFFECT_TWINKLE
#endif

#define TAP_CODE_DELAY 5

// OLED自動消灯時間
#define OLED_TIMEOUT 200000 // ミリ秒

// layer数設定
#define DYNAMIC_KEYMAP_LAYER_COUNT 7

// マウススクロール速度 常にこの値となる 数値が大きいほど移動が少なくなる デフォルトは5
#define KEYBALL_SCROLL_DIV_DEFAULT 7

// tap/holdの切り替わるまでの時間 デフォルト200
#define TAPPING_TERM 190

// 文字キーなどにHOLD設定している場合にMODキーによる誤入力を防ぐ すでにデフォルトのため、不要
// #define IGNORE_MOD_TAP_INTERRUPT

// レイヤーが切り替わっても指定した1つのレイヤーのみをコンボキーとして利用
// #define COMBO_ONLY_FROM_LAYER 0

// コンボキー同時押し判定時間 ms
// #define COMBO_TERM 150

// コンボキーで最初のキー押下時のみタイマー開始
// #define COMBO_NO_TIMER

// コンボキーのタイマー無効化
// #define COMBO_STRICT_TIMER

// マウス動かしてるときだけレイヤー切り替え
#define POINTING_DEVICE_AUTO_MOUSE_ENABLE // 有効化
#define AUTO_MOUSE_DEFAULT_LAYER 1 // 切り替えるマウスレイヤー番号を指定
#define AUTO_MOUSE_TIME 350 // マウスが止まってから元のレイヤーに戻るまでの時間(ms)

// マウスプレシジョンモード
#define PRECISION_ENABLE // 有効化
#define PRECISION_CPI 2  // 下げた時のCPI (1/100の値を指定。左記ならCPI 200。OLED にも 200 と出る)
// #define PRECISION_LAYER 2 // このレイヤーにいる間だけCPIを下げる。今は使っていない（実際の配置ではレイヤー2は Space／Enter 長押しの移動レイヤーなので）。使うならレイヤー番号を入れて有効にする

// see keyball/lib/README.md
// マウスホイールの水平方向を有効にする 1:有効
#define KEYBALL_SCROLLSNAP_ENABLE 1

// see keyball/lib/README.md
// この機能はスナップモードとフリーモードから構成される。
// 初期状態はスナップモードで、このモードではスクロール方向は垂直に制限される。
// スナップモードで水平の一定方向に一定カウント(デフォルトは12)以上スクロールするとフリーモードに遷移する。
// なおこのカウントはスクロール除数適用後のカウントである。
// フリーモードでは制限が取り払われ、水平と垂直どちらにも自由にスクロールできる。
// フリーモードで一定時間(デフォルトは 100 ミリ秒)、スクロール操作を行わないとスナップモードに遷移する。

// フリーモードに遷移するためのカウント数を変更するには `KEYBALL_SCROLLSNAP_TENSION_THRESHOLD` を、
// スナップモードに遷移するためのインターバル(ミリ秒)を変更するには `KEYBALL_SCROLLSNAP_RESET_TIMER` を、それぞれ config.h で設定できる。
#define KEYBALL_SCROLLSNAP_TENSION_THRESHOLD 3
#define KEYBALL_SCROLLSNAP_RESET_TIMER 200

// 左右両方にボールがあるとき、子機側のボールも親機側と同じモードにする（lib/keyball/keyball.c）。
// ふだんはどちらもカーソル、スクロールモード（レイヤー3）ではどちらもスクロール。
// これを消すと元の動き（子機側のボールだけ逆のモード＝ふだんはスクロール）に戻る
#define KEYBALL_DUAL_BALL_SAME_MODE

// アグモンに肉をあげたことをサブ側に知らせる（custom_oled.c）
#define SPLIT_TRANSACTION_IDS_USER USER_AGU_FEED
