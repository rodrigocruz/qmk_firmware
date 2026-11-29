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

// Layers and macros live in keymap.json. QMK generates a keymap.c from it and
// includes this file at the end, so only what JSON can't express stays here.

const uint16_t PROGMEM jk_combo[] = { RCTL_T(KC_J), RSFT_T(KC_K), COMBO_END };
const uint16_t PROGMEM df_combo[] = { LSFT_T(KC_D), LCTL_T(KC_F), COMBO_END };
const uint16_t PROGMEM kl_combo[] = { RSFT_T(KC_K), RGUI_T(KC_L), COMBO_END };
const uint16_t PROGMEM zc_combo[] = { KC_Z, KC_C, COMBO_END };

combo_t key_combos[] = {
    COMBO(jk_combo, KC_ESC),
    COMBO(df_combo, KC_TAB),
    COMBO(kl_combo, KC_BSPC),
    COMBO(zc_combo, US_CCED),
};
