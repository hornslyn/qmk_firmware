/* 
Copyright 2023 Horns Lyn (@hornslyn)
SPDX-License-Identifier: GPL-2.0-or-later */
#include QMK_KEYBOARD_H

#define ___ KC_TRNS

enum layer_names {
  _BASE = 0,
  _FN1,
  _FN2
};

/* custom keycodes for winlock */
enum custom_keycodes {
    KC_00 = SAFE_RANGE,
    KC_WLCK
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

  /* 0: Base Layer */
  [_BASE] = LAYOUT_64_ansi(
    QK_GESC,        KC_1,       KC_2,       KC_3,       KC_4,       KC_5,       KC_6,       KC_7,       KC_8,       KC_9,       KC_0,       KC_MINS,        KC_EQL,     KC_BSPC,
    KC_TAB,         KC_Q,       KC_W,       KC_E,       KC_R,       KC_T,       KC_Y,       KC_U,       KC_I,       KC_O,       KC_P,       KC_LBRC,        KC_RBRC,    KC_BSLS,
    KC_CAPS,        KC_A,       KC_S,       KC_D,       KC_F,       KC_G,       KC_H,       KC_J,       KC_K,       KC_L,       KC_SCLN,    KC_QUOT,        KC_ENT,
    KC_LSFT,        KC_Z,       KC_X,       KC_C,       KC_V,       KC_B,       KC_N,       KC_M,       KC_COMM,    KC_DOT,     KC_SLSH,    MO(2),          KC_UP,      KC_DEL,
    KC_LCTL,        KC_LGUI,    KC_LALT,                            KC_SPC,                                         MO(1),      KC_RCTL,    KC_LEFT,        KC_DOWN,    KC_RIGHT),

  /* 1: Function Layer */
  [_FN1] = LAYOUT_64_ansi(
    KC_GRV,         KC_F1,      KC_F2,      KC_F3,      KC_F4,      KC_F5,      KC_F6,      KC_F7,      KC_F8,      KC_F9,      KC_F10,     KC_F11,         KC_F12,     ___,
    ___,            ___,        ___,        ___,        ___,        ___,        ___,        ___,        ___,        ___,        KC_PSCR,    ___,            ___,        ___,
    ___,            ___,        ___,        ___,        ___,        ___,        ___,        ___,        ___,        ___,        ___,        ___,            ___,
    ___,            ___,        ___,        ___,        ___,        ___,        NK_TOGG,    ___,        ___,        ___,        ___,        ___,            KC_PGUP,    KC_INS,
    ___,            KC_WLCK,    ___,                                ___,                                            ___,        ___,        KC_HOME,        KC_PGDN,    KC_END),

  /* 2: Function Layer 2 */
  [_FN2] = LAYOUT_64_ansi(
    ___,            ___,        ___,        ___,        ___,        ___,        ___,        ___,        ___,        ___,        KC_MUTE,    KC_VOLD,        KC_VOLU,    QK_BOOT,
    ___,            RGB_TOG,    RGB_MOD,    RGB_HUI,    RGB_HUD,    ___,        ___,        ___,        ___,        ___,        ___,        ___,            ___,        ___,
    ___,            RGB_SAI,    RGB_SAD,    ___,        ___,        ___,        ___,        ___,        ___,        ___,        ___,        ___,            ___,
    ___,            RGB_VAI,    RGB_VAD,    ___,        ___,        ___,        ___,        ___,        ___,        ___,        ___,        ___,            ___,        ___,
    ___,            ___,        ___,                                ___,                                            ___,        ___,        ___,            ___,        ___)
};

/* winkey lock; start; */
// process keycodes;
__attribute__ ((weak))  bool process_record_keymap(uint16_t keycode, keyrecord_t *record) { return true; }

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!process_record_keymap(keycode, record)) { return false; }
    switch (keycode) {
        case KC_00:
            if (record->event.pressed) {
                SEND_STRING("00");
            }
            else { unregister_code16(keycode); }
        break;
        case KC_WLCK:
            if (record->event.pressed) {
                keymap_config.no_gui = !keymap_config.no_gui;
            }
            else { unregister_code16(keycode); }
        break;
    }
    return true;
};
/* winkey lock; end; */

/* capslock - rgb underglow; start; */
const rgblight_segment_t PROGMEM my_capslock_layer[] = RGBLIGHT_LAYER_SEGMENTS( {0, 14, HSV_RED} );

/* light all LEDs in cyan when keyboard layer 1 is active; */
const rgblight_segment_t PROGMEM my_layer1_layer[] = RGBLIGHT_LAYER_SEGMENTS( {7, 1, HSV_CYAN} );
const rgblight_segment_t PROGMEM my_layer2_layer[] = RGBLIGHT_LAYER_SEGMENTS( {7, 1, HSV_GREEN} );

const rgblight_segment_t* const PROGMEM my_rgb_layers[] = RGBLIGHT_LAYERS_LIST( 
    my_capslock_layer,
    my_layer1_layer,
    my_layer2_layer
);

bool led_update_user(led_t led_state) {
    rgblight_set_layer_state(0, led_state.caps_lock);
    return true;
}

layer_state_t default_layer_state_set_user(layer_state_t state) {
    return state;
}

layer_state_t layer_state_set_user(layer_state_t state) {
    rgblight_set_layer_state(_FN1, layer_state_cmp(state, _FN1));
    rgblight_set_layer_state(_FN2, layer_state_cmp(state, _FN2));
    return state;
}

void keyboard_post_init_user(void) {
    /* Enable the LED layers */
    rgblight_layers = my_rgb_layers;
}
/* capslock - rgb underglow; end; */

/* key overrides; start; */
const key_override_t delete_key_override = ko_make_basic(MOD_MASK_SHIFT, KC_BSPC, KC_DELETE);

// this globally defines all key overrides to be used
const key_override_t **key_overrides = (const key_override_t *[]){
    &delete_key_override,
    NULL // Null terminate the array of overrides!
};
/* key overrides; end; */

