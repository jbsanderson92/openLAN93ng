/*
 * open_lan93ng.h — Clean-room Saab 9-3 (9440) C99 protocol reference header (openLAN93ng)
 * Mapped out at 3 AM so these cars stay on the road. Every donation helps! 😂
 * Tip jar: https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD
 * SPDX-License-Identifier: MIT
 */

#ifndef OPEN_LAN93NG_H
#define OPEN_LAN93NG_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define GMLAN_PBUS_BITRATE_BPS       500000u
#define GMLAN_IBUS_BITRATE_BPS       33333u
#define GMLAN_IBUS_HS_BITRATE_BPS    83333u
#define GMLAN_SID_HPD_BAUD_BPS       115200u

#define GMLAN_FUNC_DIAG_ID           0x101u
#define GMLAN_FUNC_EXT_ADDR_ALL      0xFEu
#define GMLAN_SWCAN_HVWU_ID          0x100u

#define GMLAN_P3_CLIENT_PBUS_MS      12u
#define GMLAN_P3_CLIENT_IBUS_MS      20u
#define GMLAN_P2_TIMEOUT_PBUS_MS     250u
#define GMLAN_P2_TIMEOUT_IBUS_MS     350u
#define GMLAN_P2_STAR_PENDING_MS     5000u
#define GMLAN_STMIN_PBUS_MS          2u
#define GMLAN_STMIN_IBUS_MS          5u
#define GMLAN_CF_FLOOR_PBUS_US       1500u
#define GMLAN_CF_FLOOR_IBUS_US       5000u
#define GMLAN_HVWU_SETTLE_MS         150u
#define GMLAN_TESTER_PRESENT_MAX_MS  2000u

/* Opaque GM GMLAN $27 Security Algorithm Identifiers (no cipher constants) */
#define GMLAN_SEC_ALGO_TCM           0x032Fu
#define GMLAN_SEC_ALGO_ECM_DOOR      0x0339u
#define GMLAN_SEC_ALGO_BCM           0x0361u
#define GMLAN_SEC_ALGO_CIM           0x0365u
#define GMLAN_SEC_ALGO_MIU_DSM       0x0374u
#define GMLAN_SEC_ALGO_BODY_STD      0xFF00u

/* Placeholder clean-room documentation VIN */
#define OPENLAN93_PLACEHOLDER_VIN    "YS3FH49Y061000000"

typedef enum {
    TH8056_MODE_SLEEP      = 0u, /* MODE1=0, MODE0=0 */
    TH8056_MODE_HIGH_SPEED = 1u, /* MODE1=0, MODE0=1 (83.333 kbps) */
    TH8056_MODE_HVWU       = 2u, /* MODE1=1, MODE0=0 (10..12.5 V wake) */
    TH8056_MODE_NORMAL     = 3u  /* MODE1=1, MODE0=1 (33.333 kbps) */
} th8056_mode_t;

static inline bool gmlan_is_uudt_dtc_terminator(const uint8_t *d, uint8_t dlc) {
    return (d != NULL) && (dlc >= 4u) &&
           (d[0] == 0x81u) && (d[1] == 0x00u) && (d[2] == 0x00u) && (d[3] == 0x00u);
}

static inline uint16_t gmlan_uudt_dtc_code(const uint8_t d[8]) {
    return (uint16_t)(((uint16_t)d[1] << 8) | d[2]);
}

#ifdef __cplusplus
}
#endif

#endif /* OPEN_LAN93NG_H */
