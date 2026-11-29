#pragma once

// split state
#define SPLIT_RGB_MATRIX_ENABLE
#define SPLIT_LAYER_STATE_ENABLE
#define SPLIT_LED_STATE_ENABLE
#define SPLIT_TRANSPORT_MIRROR
#define SPLIT_MODS_ENABLE

// sticky (one-shot) mods expire if no key follows within 2s
#define ONESHOT_TIMEOUT 2000

// shorter tapping term for the sticky mod-taps (see get_tapping_term)
#define TAPPING_TERM_PER_KEY
