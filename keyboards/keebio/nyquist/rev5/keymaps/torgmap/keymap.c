// Copyright 2025 Torgeir Thoresen (@torgeir)
// SPDX-License-Identifier: GPL-2.0-or-later

// apple iso layout, no_nb (norwgian bokmaal)
// qmk compile -kb keebio/nyquist/rev5 -km torgmap && qmk flash -kb keebio/nyquist/rev5 -km torgmap

#include QMK_KEYBOARD_H
#include "keymap_norwegian.h" // NO_*
#ifdef RGB_MATRIX_ENABLE
#include "rgb_matrix.h"
#endif

const uint8_t X[3] = {RGB_OFF};    // X for off/none
const uint8_t R[3] = {RGB_RED};
const uint8_t B[3] = {RGB_BLUE};
const uint8_t G[3] = {RGB_GREEN};
const uint8_t W[3] = {RGB_WHITE};
const uint8_t Y[3] = {RGB_YELLOW};
const uint8_t O[3] = {RGB_ORANGE};
const uint8_t P[3] = {RGB_PINK};
const uint8_t C[3] = {RGB_CYAN};

// order matters: base layers first, then layers that must override them
enum layer_names {
    _QWERTY,
    _FUN,
    _FUN_NUM,
    _ONEHAND,
    _LOWER,
    _RAISE,
    _ADJUST,
    _NAV,
};

enum planck_keycodes {
  LOWER = SAFE_RANGE,
  RAISE,
  OS_GUI, // like OSM(MOD_LGUI), but registers the mod on press, so mouse + mod works
  OS_CTL  // like OSM(MOD_LCTL), ditto
};

// S(kc) is Left shift
// A(kc) is Alt
// ALGR(kc) is AltGr
// OSM(MOD_LSFT) not nescessary to keep shift pressed to make next typed letter uppercase, does not work with double tap like intellij wants
//
// MT takes MOD_-prefixed modifiers, not KC_
//
// OSL one shot layer - next key is from layer
//
//

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
[_QWERTY] = LAYOUT_ortho_4x12(
  KC_TAB,               KC_Q,    KC_W,    KC_E,    KC_R,  KC_T, /**/  KC_Y,   KC_U,  KC_I,    KC_O,    KC_P,         KC_BSPC,
  MT(MOD_LCTL, KC_ESC), KC_A,    KC_S,    KC_D,    KC_F,  KC_G, /**/  KC_H,   KC_J, KC_K, KC_L, KC_SCLN/*ø*/, KC_QUOT/*æ*/,
  OSM(MOD_LSFT),        KC_Z,    KC_X,    KC_C,    KC_V,  KC_B, /**/  KC_N,   KC_M,  KC_COMM, KC_DOT,  KC_SLSH,      KC_ENT,
  OSM(MOD_HYPR),        OS_CTL,        OSM(MOD_LALT), OS_GUI,        LOWER, KC_SPC, /**/  LT(_ONEHAND,KC_SPC), RAISE, MT(MOD_LGUI,KC_LEFT), MT(MOD_LALT,KC_DOWN), MT(MOD_LCTL,KC_UP), HYPR_T(KC_RGHT)
),
[_FUN] = LAYOUT_ortho_4x12(
  _______, _______, _______, _______, _______, _______,  /**/ _______, _______, _______, _______, _______, _______,
  KC_ESC,  _______, _______, _______, _______, _______,  /**/ _______, _______, _______, _______, _______, _______,
  KC_LSFT, _______, _______, _______, _______, _______,  /**/ _______, _______, _______, _______, _______, _______,
  KC_LCTL, KC_LCTL, KC_LALT, KC_LGUI, MO(_FUN_NUM), _______, /**/ KC_SPC, _______, KC_LEFT, KC_DOWN, KC_UP, KC_RGHT
),
[_FUN_NUM] = LAYOUT_ortho_4x12(
  _______, KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    /**/ _______, _______, _______, _______, _______, _______,
  _______, _______, _______, _______, _______, _______, /**/ _______, _______, _______, _______, _______, _______,
  _______, _______, _______, _______, _______, _______, /**/ _______, _______, _______, _______, _______, _______,
  _______, _______, _______, _______, _______, _______, /**/ _______, _______, _______, _______, _______, _______
),
[_LOWER] = LAYOUT_ortho_4x12(
  KC_GRV/*'*/, KC_EXLM/*!*/, KC_AT/*"*/,   KC_HASH/*#*/,    KC_DLR/*$*/, KC_PERC/*%*/, /**/  KC_CIRC,         NO_LCBR/*|*/, KC_ASTR/*(*/,    KC_LPRN/*)*/,    S(KC_MINS)/*?*/, S(KC_EQL)/*`*/,
  _______,     _______,      NO_LBRC/*[*/, NO_RBRC/*]*/,    _______,     _______,      /**/  S(NO_LCBR)/*\*/, KC_PSLS/*/*/, S(KC_8)/*(*/,    S(KC_9)/*)*/,    S(KC_RBRC)/*^*/, KC_PEQL/*=*/,
  _______,     _______,      KC_NUBS/*<*/, S(KC_NUBS)/*>*/, _______,     _______,      /**/  _______,         KC_PLUS/*+*/, S(NO_LBRC)/*{*/, S(NO_RBRC)/*}*/, KC_PMNS/*-*/,    ALGR(KC_RBRC)/*~*/,
  TO(_RAISE),  _______,      _______,      _______,         _______,     KC_BSPC,      /**/  _______,         _______,      _______,         _______,         _______,         _______
),
[_RAISE] = LAYOUT_ortho_4x12(
  KC_EQL,      KC_1,               KC_2,                KC_3,                KC_4,   KC_5,        /**/ KC_6,         KC_7,        KC_8, KC_9,   KC_0,         KC_LBRC/*å*/,
  S(KC_BSPC),  KC_F1,              KC_F2,               KC_F3,               KC_F4,  KC_PERC,     /**/ NO_SLSH/*/*/, KC_4,        KC_5, KC_6,   KC_PAST/***/, KC_PEQL/*=*/,
  KC_LSFT,     KC_F5,              KC_F6,               KC_F7,               KC_F8,  _______,     /**/ NO_PLUS/*+*/, KC_1,        KC_2, KC_3,   KC_PMNS/*-*/, KC_BSLS/*@*/,
  TO(_QWERTY), MT(KC_LCTL, KC_F9), MT(KC_LALT, KC_F10), MT(KC_LGUI, KC_F11), KC_F12, TO(_QWERTY), /**/ OSL(_ONEHAND),TO(_QWERTY), KC_0, KC_DOT, KC_COMM,      TO(_NAV)
),
[_ADJUST] = LAYOUT_ortho_4x12(
  _______,  _______,  MS_WHLD, MS_UP,   MS_WHLU, _______, /**/ _______, KC_PGDN, KC_PGUP, KC_MPRV, KC_MPLY, KC_MNXT,
  _______,  _______,  MS_LEFT, MS_DOWN, MS_RGHT, _______, /**/ KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, KC_MUTE, KC_VOLU,
  RGB_TOG,  RGB_MOD,  RGB_HUI, RGB_VAI, RGB_SPI, EE_CLR,  /**/ _______, MS_BTN1, MS_BTN3, MS_BTN2, _______, KC_VOLD,
  TO(_FUN), RGB_RMOD, RGB_HUD, RGB_VAD, RGB_SPD, QK_RBT,  /**/ QK_BOOT, _______, _______, _______, _______, TO(_QWERTY)
),
[_ONEHAND] = LAYOUT_ortho_4x12(
  KC_TAB,               KC_Q,    KC_W,    KC_E,    KC_R,  KC_T,
  KC_TAB,               KC_Q,    KC_W,    KC_E,    KC_R,  KC_T,
  MT(MOD_LCTL, KC_ESC), KC_A,    KC_S,    KC_D,    KC_F,  KC_G,
  MT(MOD_LCTL, KC_ESC), KC_A,    KC_S,    KC_D,    KC_F,  KC_G,
  OSM(MOD_LSFT),        KC_Z,    KC_X,    KC_C,    KC_V,  KC_B,
  OSM(MOD_LSFT),        KC_Z,    KC_X,    KC_C,    KC_V,  KC_B,
  OSM(MOD_HYPR),        KC_LCTL, KC_LALT, KC_LGUI, LOWER, KC_SPC,
  TO(_QWERTY),          KC_LCTL, KC_LALT, KC_LGUI, LOWER, KC_SPC
),
[_NAV] = LAYOUT_ortho_4x12(
  _______, _______, MS_WHLD, MS_UP,   MS_WHLU, _______, /**/ _______, KC_PGDN,     KC_PGUP, _______, _______, _______,
  _______, _______, MS_LEFT, MS_DOWN, MS_RGHT, _______, /**/ KC_LEFT, KC_DOWN,     KC_UP,   KC_RGHT, _______, _______,
  _______, _______, _______, _______, _______, _______, /**/ _______, MS_BTN1,     MS_BTN3, MS_BTN2, _______, _______,
  _______, _______, _______, _______, _______, _______, /**/ _______, TO(_QWERTY), _______, _______, _______, _______
)
};

const uint8_t* led_layout_nav[][6] = {
    // left
    {X, X, C, Y, C, X},
    {X, X, Y, Y, Y, X},
    {X, X, X, X, X, X},
    {X, X, X, X, X, X},

    // right
    {X, C, C, X, X, X},
    {G, G, G, G, X, X},
    {X, Y, Y, Y, X, X},
    {X, W, X, X, X, X},
};

const uint8_t* led_layout_fun[][6] = {
    // left
    {X, X, C, X, X, X},
    {B, C, C, C, X, X},
    {B, X, X, X, X, X},
    {B, X, X, X, O, X},

    // right
    {X, X, X, X, X, X},
    {X, X, X, X, X, X},
    {X, X, X, X, X, X},
    {X, O, X, X, X, X},
};

const uint8_t* led_layout_fun_num[][6] = {
    // left
    {X, G, G, G, G, G},
    {X, X, X, X, X, X},
    {X, X, X, X, X, X},
    {X, X, X, X, O, X},

    // right
    {X, X, X, X, X, X},
    {X, X, X, X, X, X},
    {X, X, X, X, X, X},
    {X, X, X, X, X, X},
};

const uint8_t* led_layout_adjust[][6] = {
    // left
    {X, X, C, Y, C, X},
    {X, X, Y, Y, Y, X},
    {O, O, O, O, O, R},
    {W, O, O, O, O, R},

    // right
    {X, C, C, B, B, B},
    {G, G, G, G, B, B},
    {X, Y, Y, Y, X, B},
    {R, X, X, X, X, W},
};
const uint8_t* led_layout_lower[][6] = {
    // left
    {B, B, B, B, B, B},
    {X, X, P, P, X, X},
    {X, X, P, P, X, X},
    {W, X, X, X, X, X},

    // right
    {B, B, B, B, B, B},
    {B, B, P, P, B, B},
    {X, B, P, P, B, B},
    {X, W, G, G, G, G},
};

const uint8_t* led_layout_raise[][6] = {
    // left
    {B, G, G, G, G, G},
    {X, R, R, R, R, X},
    {X, R, R, R, R, X},
    {W, R, R, R, R, W},

    // right
    {G, G, G, G, G, P},
    {B, G, G, G, B, B},
    {B, G, G, G, B, B},
    {P, W, G, B, B, W},
};

static uint8_t saved_rgb_mode = 0;
static uint8_t saved_hsv[3] = {0}; // [hue, sat, val]

static bool layer_override_active = false;
static bool bootloader_queued = false;
static uint32_t bootloader_jump_timer = 0;

__attribute__((unused))
static void save_rgb_state(void) {
  if (!layer_override_active) {
    layer_override_active = true;
    saved_rgb_mode = rgb_matrix_get_mode();
    saved_hsv[0] = rgb_matrix_get_hue();
    saved_hsv[1] = rgb_matrix_get_sat();
    saved_hsv[2] = rgb_matrix_get_val();
  }
}

__attribute__((unused))
static void restore_rgb_state(void) {
  if (layer_override_active) {
    layer_override_active = false;
    rgb_matrix_sethsv_noeeprom(saved_hsv[0], saved_hsv[1], saved_hsv[2]);
    rgb_matrix_mode_noeeprom(saved_rgb_mode);
  }
}
static bool rgb_just_changed = false;
static uint32_t rgb_change_timer = 0;

// Runs continuously
void matrix_scan_user(void) {
  // Check if bootloader jump is queued and timer expired
  // Its done this way to be able to change the color before it runs
  if (bootloader_queued && timer_elapsed32(bootloader_jump_timer) > 300) {
    bootloader_jump();
  }

  if (rgb_just_changed && timer_elapsed32(rgb_change_timer) > 2000) {
    rgb_just_changed = false;
  }
}

// Instant one-shot mods: the host sees the mod immediately on press (so
// mod + mouse click/scroll works without waiting for TAPPING_TERM). A quick
// lone tap is turned into a one-shot mod on release, like OSM().
typedef struct {
  uint16_t timer;
  bool interrupted;
} instant_oneshot_t;

static instant_oneshot_t os_gui_state = {0};
static instant_oneshot_t os_ctl_state = {0};

static bool instant_oneshot(instant_oneshot_t *state, uint8_t mods, keyrecord_t *record) {
  if (record->event.pressed) {
    register_mods(mods);
    state->timer = timer_read();
    state->interrupted = false;
  } else {
    unregister_mods(mods);
    if (!state->interrupted && timer_elapsed(state->timer) < TAPPING_TERM) {
      add_oneshot_mods(mods);
    }
  }
  return false;
}

// sticky mod-taps: tap is the key, hold + key is the mod. Holding one alone
// past STICKY_TAPPING_TERM but releasing before STICKY_HOLD_MAX makes the mod
// sticky. tap-then-hold still auto-repeats the key (tap.count > 0).
#define STICKY_HOLD_MAX 500

typedef struct {
  uint16_t keycode;
  instant_oneshot_t state;
} sticky_mt_t;

static sticky_mt_t sticky_mts[] = {
  {LCTL_T(KC_ESC)},
  {LGUI_T(KC_LEFT)},
  {LALT_T(KC_DOWN)},
  {LCTL_T(KC_UP)},
  {HYPR_T(KC_RGHT)},
};

// shorter tap/hold cutoff for these, so the hold that makes the mod sticky
// is quicker. a tap slower than this sends the mod instead of the key.
#define STICKY_TAPPING_TERM 160

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
  for (uint8_t i = 0; i < ARRAY_SIZE(sticky_mts); i++) {
    if (keycode == sticky_mts[i].keycode) return STICKY_TAPPING_TERM;
  }
  return TAPPING_TERM;
}

static bool process_sticky_mts(uint16_t keycode, keyrecord_t *record) {
  for (uint8_t i = 0; i < ARRAY_SIZE(sticky_mts); i++) {
    sticky_mt_t *k = &sticky_mts[i];
    if (keycode != k->keycode) {
      if (record->event.pressed) k->state.interrupted = true;
      continue;
    }
    // mod-tap presses reach us only once resolved, so use event times
    if (record->event.pressed) {
      k->state.timer = record->event.time;
      k->state.interrupted = false;
    } else if (record->tap.count == 0 && !k->state.interrupted &&
               TIMER_DIFF_16(record->event.time, k->state.timer) < STICKY_HOLD_MAX) {
      add_oneshot_mods(QK_MOD_TAP_GET_MODS(keycode) & 0xF); // left-hand mod bits
    }
  }
  return true; // let mod-tap do key / mod as usual
}

// LOWER/RAISE: hold for the layer as usual. Released before STICKY_HOLD_MAX
// with no other key pressed, the layer becomes one-shot: the next key comes
// from it, then it turns off (or after ONESHOT_TIMEOUT). Tap again to cancel.
static instant_oneshot_t lower_state = {0};
static instant_oneshot_t raise_state = {0};

static bool sticky_layer(instant_oneshot_t *state, uint8_t layer, keyrecord_t *record) {
  if (record->event.pressed) {
    // a pending one-shot layer is cleared by any custom keycode press
    // (process_record), which would drop this layer while it is held, so
    // drop the one-shot state ourselves. tapping the same layer cancels it.
    // (reset doesn't turn the layer off, so leave another sticky layer to
    // process_record, which clears it properly)
    bool was_sticky = is_oneshot_layer_active() && get_oneshot_layer() == layer;
    if (was_sticky) reset_oneshot_layer();
    layer_on(layer);
    state->timer = record->event.time;
    state->interrupted = was_sticky;
  } else {
    layer_off(layer);
    if (!state->interrupted &&
        TIMER_DIFF_16(record->event.time, state->timer) < STICKY_HOLD_MAX) {
      set_oneshot_layer(layer, ONESHOT_START);
      clear_oneshot_layer_state(ONESHOT_PRESSED);
    }
  }
  return false;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  // Any other key press means the instant one-shot keys were used as held mods
  if (record->event.pressed) {
    if (keycode != OS_GUI) os_gui_state.interrupted = true;
    if (keycode != OS_CTL) os_ctl_state.interrupted = true;
    if (keycode != LOWER) lower_state.interrupted = true;
    if (keycode != RAISE) raise_state.interrupted = true;
  }

  process_sticky_mts(keycode, record);

  switch (keycode) {
    case OS_GUI:
      return instant_oneshot(&os_gui_state, MOD_BIT(KC_LGUI), record);

    case OS_CTL:
      return instant_oneshot(&os_ctl_state, MOD_BIT(KC_LCTL), record);

    case QK_BOOT:
      if (record->event.pressed) {
        // drop lower/raise/adjust so neither half paints a layer layout over
        // the effect (layer state and rgb config are synced to the slave)
        layer_clear();

        // solid, not breathing: breathing's phase follows the global timer,
        // so within the 300ms window it is sometimes near dark
        rgb_matrix_sethsv_noeeprom(HSV_WHITE);
        rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);

        bootloader_queued = true;
        bootloader_jump_timer = timer_read32();
      }
      return false;
      break;

    case RGB_MOD:
    case RGB_RMOD:
    case RGB_HUI:
    case RGB_HUD:
    case RGB_SAI:
    case RGB_SAD:
    case RGB_VAI:
    case RGB_VAD:
    case RGB_SPI:
    case RGB_SPD:
      if (record->event.pressed) {
        rgb_just_changed = true;
        rgb_change_timer = timer_read32();
      }
      return true;
      break;

    case LOWER:
      return sticky_layer(&lower_state, _LOWER, record);

    case RAISE:
      return sticky_layer(&raise_state, _RAISE, record);
  }

  return true;
}

void keyboard_post_init_user(void) {
  rgb_matrix_mode_noeeprom(RGB_MATRIX_RAINDROPS);
  rgb_matrix_sethsv_noeeprom(HSV_CYAN);
}

// Add this to see if the slave is getting layer updates
layer_state_t layer_state_set_user(layer_state_t state) {
    if (is_keyboard_master()) {
        uprintf("Master received layer: %d\n", get_highest_layer(state));
    }
    if (!is_keyboard_master()) {
        uprintf("Slave received layer: %d\n", get_highest_layer(state));
    }
    return update_tri_layer_state(state, _LOWER, _RAISE, _ADJUST);
}

// led positions of nyquist rev5, left side
//
// ledsX[row * 6 + col] is the rgb matrix led index (what rgb_matrix_set_color
// takes) under the key at [row][col] of the 4x12 keymap, cols left to right
// as seen from above. the indices follow the led chain in the board's
// keyboard.json (rgb_matrix.layout): it snakes, so rows 0 and 2 count up left
// to right and rows 1 and 3 count up right to left, and the underglow leds
// (ledslu/ledsru) are wired into the same chain, hence the gaps (3, 8, 13..).
const uint8_t ledsl[] = {
    0,   1,  2,  4,  5,  6, // Row 0
    14, 12, 11, 10,  9,  7, // Row 1
    15, 16, 17, 18, 19, 20, // Row 2
    29, 27, 26, 24, 23, 21  // Row 3
};

// underglow led positions of nyquist rev5, left side
const uint8_t ledslu[] = {
    3,         // row 0
    13, 8,     // row 1
    // none    // row 2
    28, 25, 22 // row 3
};

// led positions of nyquist rev5, right side, laid out like ledsl.
// the right half's chain starts at 36, not 30: split_count is {36, 36}, as
// the rev5 pcb has a 5th key row (leds 30-35 on the left, 66-71 on the
// right) that the 4x12 layout doesn't use. on the right half qmk subtracts
// 36 to get the local led (rgb_matrix_led_index)
const uint8_t ledsr[] = {
    36, 37, 38, 40, 41, 42, // Row 0
    50, 48, 47, 46, 45, 43, // Row 1
    51, 52, 53, 54, 55, 56, // Row 2
    65, 63, 62, 60, 59, 57  // Row 3
};
// underglow led positions of nyquist rev5, right side
const uint8_t ledsru[] = {
    39,        // row 0
    49, 44,    // row 1
    // none    // row 2
    64, 61, 58 // row 3
};


// !!! remember to flash both halves when mucking around with led colors

void apply_led_layout(const uint8_t* layout[][6]) {
    // left
    for (uint8_t row = 0; row < 4; row++) {
        for (uint8_t col = 0; col < 6; col++) {
            uint8_t led_index = ledsl[row * 6 + col];
            const uint8_t* color = layout[row][col];
            if (color == X) {
                rgb_matrix_set_color(led_index, 0, 0, 0);
            } else {
                rgb_matrix_set_color(led_index, color[0], color[1], color[2]);
            }
        }
    }

    // right
    for (uint8_t row = 0; row < 4; row++) {
        for (uint8_t col = 0; col < 6; col++) {
            uint8_t led_index = ledsr[row * 6 + col];
            const uint8_t* color = layout[row + 4][col];
            if (color == X) {
                rgb_matrix_set_color(led_index, 0, 0, 0);
            } else {
                rgb_matrix_set_color(led_index, color[0], color[1], color[2]);
            }
        }
    }
}

// sticky mod key positions on the left half: {row, col, mod mask}
// one entry per sticky key: {right, row, col, mods}
//   right     which half the key is on (false = left, true = right)
//   row, col  the key's position within that half of the 4x12 keymap: row 0
//             is the top row, col 0 the leftmost key of that half as seen from
//             above. looked up in ledsl/ledsr to get the led index
//   mods      the one-shot mods that light it (red when all are pending)
// e.g. {true, 3, 5, SM_HYPR} is the bottom right key, HYPR_T(KC_RGHT)
typedef struct {
    bool right;
    uint8_t row, col, mods;
} sticky_led_t;

// a key lights when all of its mods are sticky (all sticky mods are left-hand)
#define SM_CTL MOD_BIT(KC_LCTL)
#define SM_SFT MOD_BIT(KC_LSFT)
#define SM_ALT MOD_BIT(KC_LALT)
#define SM_GUI MOD_BIT(KC_LGUI)
#define SM_HYPR (SM_CTL | SM_SFT | SM_ALT | SM_GUI)

static const sticky_led_t sticky_leds[] = {
    {false, 1, 0, SM_CTL},
    {false, 2, 0, SM_SFT},
    {false, 3, 0, SM_HYPR},
    {false, 3, 1, SM_CTL},
    {false, 3, 2, SM_ALT},
    {false, 3, 3, SM_GUI},
    {true,  3, 2, SM_GUI},  // left arrow
    {true,  3, 3, SM_ALT},  // down arrow
    {true,  3, 4, SM_CTL},  // up arrow
    {true,  3, 5, SM_HYPR}, // right arrow
};

// paint sticky mod keys red while their one-shot mod is pending (mods are
// synced to the slave half by SPLIT_MODS_ENABLE)
static bool sticky_need_clear = false;
static void apply_sticky_leds(void) {
    // each half paints only its own keys: on the right half, qmk passes
    // left-half indices (< split count) through unchanged, so they would
    // light the mirrored key there, and vice versa on the left
    bool right = !is_keyboard_left();

    uint8_t os = get_oneshot_mods() | get_oneshot_locked_mods();
    bool any = false;
    for (uint8_t i = 0; i < ARRAY_SIZE(sticky_leds); i++) {
        const sticky_led_t *k = &sticky_leds[i];
        if (k->right != right) continue;
        uint8_t led_index = (right ? ledsr : ledsl)[k->row * 6 + k->col];
        if ((os & k->mods) == k->mods) {
            rgb_matrix_set_color(led_index, RGB_RED);
            any = true;
        } else if (sticky_need_clear) {
            // effects like raindrops don't redraw every led each frame
            rgb_matrix_set_color(led_index, 0, 0, 0);
        }
    }
    sticky_need_clear = any;
}

static bool need_clear = false;
static bool apply_layer_leds(void) {
    uint8_t layer = get_highest_layer(layer_state);

    switch(layer) {
        case _NAV:
            /* rgb_matrix_set_color(39, 255, 255, 255); // Right underglow white */
            apply_led_layout(led_layout_nav);
            need_clear = true;
            return false;
            break;

        case _FUN:
            apply_led_layout(led_layout_fun);
            need_clear = true;
            return false;
            break;

        case _FUN_NUM:
            apply_led_layout(led_layout_fun_num);
            need_clear = true;
            return false;
            break;

        case _ADJUST:
            if (rgb_just_changed) {
                if (need_clear) {
                    rgb_matrix_set_color_all(0, 0, 0);
                    need_clear = false;
                }
                return true; // Let normal RGB modes work
            }
            apply_led_layout(led_layout_adjust);
            need_clear = true;
            return false;
            break;

        case _LOWER:
            apply_led_layout(led_layout_lower);
            need_clear = true;
            return false;
            break;

        case _RAISE:
            apply_led_layout(led_layout_raise);
            need_clear = true;
            return false;
            break;

        default:
            // turn off all custom colors
            if (need_clear) {
                rgb_matrix_set_color_all(0, 0, 0);
                need_clear = false;
            }
            break;
    }

    return true;
}

bool rgb_matrix_indicators_user(void) {
    bool ret = apply_layer_leds();
    apply_sticky_leds();
    return ret;
}
