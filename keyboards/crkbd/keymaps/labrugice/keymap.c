/*
Copyright 2019 @foostan
Copyright 2020 Drashna Jaelre <@drashna>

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

#include <stdint.h>
#include QMK_KEYBOARD_H
#include "keymap_us_international.h"
#include "sendstring_us_international.h"

// Left-hand home row mods
#define HOME_A LALT_T(KC_A)
#define HOME_S LGUI_T(KC_S)
#define HOME_D LSFT_T(KC_D)
#define HOME_F LCTL_T(KC_F)

// Right-hand home row mods
#define HOME_J RCTL_T(KC_J)
#define HOME_K RSFT_T(KC_K)
#define HOME_L RGUI_T(KC_L)
#define HOME_BS LALT_T(KC_BSLS)

enum combos {
    JK_ESC,
    DF_TAB,
    KL_BSPC,
    ZC_C
};

enum custom_keycodes {
    ARR_ONE = SAFE_RANGE,
    ARR_TWO,
    D_DOT,
    ALFRED,
    SOURCE,
    THINGS,
    W_LEFT,
    W_RIGHT,
    W_CENTER,
    W_QTRL,
    W_QTRR,
    W_CUT,
    W_COPY,
    W_PASTE,
    W_UNDO,
    W_EURO,
    KC_GPT,
    KC_MOUSE,
    W_MENU
};

const uint16_t PROGMEM jk_combo[] = { HOME_J, HOME_K, COMBO_END };
const uint16_t PROGMEM df_combo[] = { HOME_D, HOME_F, COMBO_END };
const uint16_t PROGMEM kl_combo[] = { HOME_K, HOME_L, COMBO_END };
const uint16_t PROGMEM zc_combo[] = { KC_Z, KC_C, COMBO_END };
// const uint16_t PROGMEM xc_combo[] = { KC_X, KC_C, COMBO_END };
// const uint16_t PROGMEM cv_combo[] = { KC_C, KC_V, COMBO_END };

combo_t key_combos[] = {
    [JK_ESC] = COMBO(jk_combo, KC_ESC),
    [DF_TAB] = COMBO(df_combo, KC_TAB),
    [KL_BSPC] = COMBO(kl_combo, KC_BSPC),
    [ZC_C] = COMBO(zc_combo, US_CCED),
};

bool process_record_user(uint16_t keycode, keyrecord_t* record) {
    switch (keycode) {
        case ARR_ONE:  // Arrow macro, types ->.
            if (record->event.pressed) {
                SEND_STRING("->");
            }
            return false;

        case ARR_TWO:  // Arrow macro, types =>.
            if (record->event.pressed) {
                SEND_STRING("=>");
            }
            return false;

        case D_DOT:  // Double-dot macro, types ::
            if (record->event.pressed) {
                SEND_STRING("::");
            }
            return false;
        case ALFRED:  // ALFRED macro, types ~
            if (record->event.pressed) {
                register_code(KC_LALT);
                tap_code(KC_SPC);
                unregister_code(KC_LALT);
            }
            return false;
        case SOURCE:
            if (record->event.pressed) {
                register_code(KC_LSFT);
                register_code(KC_LGUI);
                tap_code(KC_SPC);
                unregister_code(KC_LSFT);
                unregister_code(KC_LGUI);
             }
            return false;
        case THINGS:
            if (record->event.pressed) {
                register_code(KC_LSFT);
                register_code(KC_LGUI);
                tap_code(KC_N);
                unregister_code(KC_LSFT);
                unregister_code(KC_LGUI);
            }
            return false;
        case W_LEFT:
            if (record->event.pressed) {
                register_code(KC_LCTL);
                register_code(KC_LALT);
                tap_code(KC_LEFT);
                unregister_code(KC_LALT);
                unregister_code(KC_LCTL);
            }
            return false;
        case W_RIGHT:
            if (record->event.pressed) {
                register_code(KC_LCTL);
                register_code(KC_LALT);
                tap_code(KC_RIGHT);
                unregister_code(KC_LALT);
                unregister_code(KC_LCTL);
            }
            return false;
        case W_CENTER:
            if (record->event.pressed) {
                register_code(KC_LCTL);
                register_code(KC_LALT);
                tap_code(KC_ENT);
                unregister_code(KC_LALT);
                unregister_code(KC_LCTL);
            }
            return false;
        case W_QTRL:
            if (record->event.pressed) {
                register_code(KC_LCTL);
                register_code(KC_LALT);
                tap_code(KC_D);
                unregister_code(KC_LALT);
                unregister_code(KC_LCTL);
            }
            return false;
        case W_QTRR:
            if (record->event.pressed) {
                register_code(KC_LCTL);
                register_code(KC_LALT);
                tap_code(KC_G);
                unregister_code(KC_LALT);
                unregister_code(KC_LCTL);
            }
            return false;
        case W_CUT:
            if (record->event.pressed) {
                register_code(KC_LGUI);
                tap_code(KC_X);
                unregister_code(KC_LGUI);
            }
            return false;
        case W_COPY:
            if (record->event.pressed) {
                register_code(KC_LGUI);
                tap_code(KC_C);
                unregister_code(KC_LGUI);
            }
            return false;
         case W_PASTE:
            if (record->event.pressed) {
                register_code(KC_LGUI);
                tap_code(KC_V);
                unregister_code(KC_LGUI);
            }
            return false;
         case W_UNDO:
            if (record->event.pressed) {
                register_code(KC_LGUI);
                tap_code(KC_Z);
                unregister_code(KC_LGUI);
            }
            return false;
        case W_EURO:
            if (record->event.pressed) {
                register_code(KC_LOPT);
                register_code(KC_LSFT);
                tap_code(KC_2);
                unregister_code(KC_LSFT);
                unregister_code(KC_LOPT);
            }
            return false;
        case KC_GPT:
            if (record->event.pressed) {
                register_code(KC_LGUI);
                register_code(KC_LCTL);
                SEND_STRING("g");
                unregister_code(KC_LGUI);
                unregister_code(KC_LCTL);
            }
            return false;
        case KC_MOUSE:
            if (record->event.pressed) {
                register_code(KC_LGUI);
                register_code(KC_LSFT);
                SEND_STRING("g");
                unregister_code(KC_LGUI);
                unregister_code(KC_LSFT);
            }
            return false;
        case W_MENU:
            if (record->event.pressed) {
                register_code(KC_LGUI);
                register_code(KC_LCTL);
                SEND_STRING("m");
                unregister_code(KC_LGUI);
                unregister_code(KC_LCTL);
            }
            return false;
    }
  return true;
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT_split_3x6_3(
  //,-----------------------------------------------------.                    ,-----------------------------------------------------.
     KC_MOUSE,    KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                         KC_Y,    KC_U,    KC_I,    KC_O,   KC_P,   KC_GPT,
  //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
       W_MENU,  HOME_A,  HOME_S,  HOME_D,  HOME_F,    KC_G,                         KC_H,  HOME_J,  HOME_K,  HOME_L, HOME_BS,  THINGS,
  //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
       SOURCE,    KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,                         KC_N,    KC_M, KC_COMM,  KC_DOT, KC_SLSH,  ALFRED,
  //|--------+--------+--------+--------+--------+--------+--------|  |--------+--------+--------+--------+--------+--------+--------|
                                     W_EURO, MO(3),  LT(1, KC_SPC),     LT(4, KC_ENT), MO(2), MO(6)
                                      //`--------------------------'  `--------------------------'

  ),

    [1] = LAYOUT_split_3x6_3(
  //,-----------------------------------------------------.                    ,-----------------------------------------------------.
      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                      XXXXXXX,   W_CUT,  W_COPY, W_PASTE, KC_PGUP,  W_UNDO,
  //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
      XXXXXXX, KC_LALT, KC_LGUI, KC_LSFT, KC_LCTL, XXXXXXX,                      KC_LEFT, KC_DOWN,   KC_UP,KC_RIGHT, KC_PGDN, XXXXXXX,
  //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                       W_QTRL,  W_LEFT,W_CENTER, W_RIGHT,  W_QTRR, XXXXXXX,
  //|--------+--------+--------+--------+--------+--------+--------|  |--------+--------+--------+--------+--------+--------+--------|
                                          XXXXXXX, _______, XXXXXXX,   XXXXXXX,   MO(5), XXXXXXX
                                      //`--------------------------'  `--------------------------'
  ),

    [2] = LAYOUT_split_3x6_3(
  //,-----------------------------------------------------.                    ,-----------------------------------------------------.
      XXXXXXX, XXXXXXX,    KC_7,    KC_8,    KC_9, KC_ASTR,                      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
      XXXXXXX, KC_SCLN,    KC_4,    KC_5,    KC_6, KC_PLUS,                      XXXXXXX, KC_LCTL, KC_LSFT, KC_LGUI, KC_LALT, XXXXXXX,
  //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
      XXXXXXX,  KC_GRV,    KC_1,    KC_2,    KC_3, KC_PDOT,                      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  //|--------+--------+--------+--------+--------+--------+--------|  |--------+--------+--------+--------+--------+--------+--------|
                                          KC_PDOT,    KC_0, KC_MINS,    XXXXXXX, _______, XXXXXXX
                                      //`--------------------------'  `--------------------------'
  ),

    [3] = LAYOUT_split_3x6_3(
  //,-----------------------------------------------------.                    ,-----------------------------------------------------.
      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                      KC_AMPR, KC_LCBR, KC_RCBR, KC_MINS, KC_PAST, KC_CIRC,
  //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
      XXXXXXX, KC_LALT, KC_LGUI ,KC_LSFT, KC_LCTL,  W_EURO,                       KC_DLR, KC_LPRN, KC_RPRN,  KC_EQL, KC_PIPE, KC_PERC,
  //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                      KC_HASH, KC_LBRC, KC_RBRC, KC_UNDS, KC_SCLN, KC_TILD,
  //|--------+--------+--------+--------+--------+--------+--------|  |--------+--------+--------+--------+--------+--------+--------|
                                          XXXXXXX, _______, XXXXXXX,     KC_COLN, KC_DQUO, KC_QUOT
                                      //`--------------------------'  `--------------------------'
  ),

    [4] = LAYOUT_split_3x6_3(
  //,-----------------------------------------------------.                    ,-----------------------------------------------------.
      XXXXXXX, XXXXXXX, KC_COLN, KC_SCLN, KC_DQUO, KC_QUOT,                      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
      XXXXXXX, XXXXXXX,   D_DOT, ARR_TWO, ARR_ONE, XXXXXXX,                      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  //|--------+--------+--------+--------+--------+--------+--------|  |--------+--------+--------+--------+--------+--------+--------|
                                          XXXXXXX, _______, XXXXXXX,    XXXXXXX, _______, XXXXXXX
                                      //`--------------------------'  `--------------------------'
 ),
    [5] = LAYOUT_split_3x6_3(
  //,-----------------------------------------------------.                    ,-----------------------------------------------------.
      QK_BOOT, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                      XXXXXXX, XXXXXXX, XXXXXXX, KC_MPLY, XXXXXXX, XXXXXXX,
  //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
      XXXXXXX, XXXXXXX, XXXXXXX,   KC_F1,   KC_F2, XXXXXXX,                      KC_MPRV, KC_VOLD, KC_VOLU, KC_MNXT, XXXXXXX, XXXXXXX,
  //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                      XXXXXXX, XXXXXXX, XXXXXXX, KC_MUTE, XXXXXXX, XXXXXXX,
  //|--------+--------+--------+--------+--------+--------+--------|  |--------+--------+--------+--------+--------+--------+--------|
                                          XXXXXXX, _______, XXXXXXX,    XXXXXXX, _______, XXXXXXX
                                      //`--------------------------'  `--------------------------'
 ),
    [6] = LAYOUT_split_3x6_3(
  //,-----------------------------------------------------.                    ,-----------------------------------------------------.
      XXXXXXX,  KC_F12,   KC_F7,   KC_F8,   KC_F9, XXXXXXX,                      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
      XXXXXXX,  KC_F11,   KC_F4,   KC_F5,   KC_F6, XXXXXXX,                      XXXXXXX, KC_LCTL, KC_LSFT, KC_LGUI, KC_LALT, XXXXXXX,
  //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
      XXXXXXX,  KC_F10,   KC_F1,   KC_F2,   KC_F3, XXXXXXX,                      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  //|--------+--------+--------+--------+--------+--------+--------|  |--------+--------+--------+--------+--------+--------+--------|
                                          XXXXXXX, _______, XXXXXXX,    XXXXXXX, _______, XXXXXXX
                                      //`--------------------------'  `--------------------------'
 ),
};

