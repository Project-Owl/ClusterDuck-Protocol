/**
 * @file cdpcfg.h
 * @brief CDP central compile-time configuration file.
 *
 * @version
 * @date 2020-09-16
 *
 * @copyright
 *
 */

#ifndef CDPCFG_H
#define CDPCFG_H

#ifdef CDP_EXTERNAL_BOARD
#include "cdp_external_board.h"
#else
#include "boards/heltec_wifi_lora_32_V3.h"
#include "boards/heltec_wifi_lora_32_V2.h"
#include "boards/lilygo_t_beam_sx1262.h"
#include "boards/ttgo_t_beam_v1_sx1276.h"
#include "boards/lilygo_t_beam_supreme_sx1262.h"
#include "boards/lilygo_sim7000g_lora.h"
#endif

// version definitions
#define CDP_VERSION_MAJOR  5
#define CDP_VERSION_MINOR  0
#define CDP_VERSION_PATCH  1
#ifndef CDPCFG_BUILD_REVISION
#define CDPCFG_BUILD_REVISION "unversioned"
#endif

#define CDP_VERSION ((((CDP_VERSION_MAJOR) << 16) | ((CDP_VERSION_MINOR) << 8) | (CDP_VERSION_PATCH)))

#ifdef CDPCFG_RADIO_SX1262
  #define CDPCFG_LORA_CLASS SX1262
#else
  #define CDPCFG_LORA_CLASS SX1276
#endif

/**
 * @brief Non board specific configuration
 */

//Default Username and Password
#define CDPCFG_UPDATE_USERNAME "user"
#define CDPCFG_UPDATE_PASSWORD "pass"

/// Serial Console Baud Rate
#define CDPCFG_SERIAL_BAUD 115200

// An explicit legacy limit still applies to every queue unless data TX
// is overridden. Otherwise RX/control keep 10 slots and data TX gets 16.
#ifndef CDPCFG_DATA_TX_QUEUE_SIZE
#ifdef CDPCFG_MAX_QUEUE_SIZE
#define CDPCFG_DATA_TX_QUEUE_SIZE CDPCFG_MAX_QUEUE_SIZE
#else
#define CDPCFG_DATA_TX_QUEUE_SIZE 16
#endif
#endif
#ifndef CDPCFG_MAX_QUEUE_SIZE
#define CDPCFG_MAX_QUEUE_SIZE 10
#endif
#ifndef CDPCFG_MAX_PACKET_SEND_RATE
#define CDPCFG_MAX_PACKET_SEND_RATE 3000
#endif

// Reserve this many data TX slots for Phoenix acoustic, Teensy health, and
// sleep status packets. Set to 2 in a Phoenix profile to enable priority.
#ifndef CDPCFG_PRIORITY_TX_RESERVE
#define CDPCFG_PRIORITY_TX_RESERVE 0
#endif
#if CDPCFG_MAX_QUEUE_SIZE < 1 || CDPCFG_DATA_TX_QUEUE_SIZE < 1
#error "CDP queues need positive capacity"
#endif
#if CDPCFG_PRIORITY_TX_RESERVE < 0 || CDPCFG_PRIORITY_TX_RESERVE >= CDPCFG_DATA_TX_QUEUE_SIZE
#error "CDP priority reserve must be smaller than the positive queue capacity"
#endif

// Bounded RAM for directly observed peers and destination alternatives.
#define CDPCFG_MAX_DIRECT_NEIGHBORS 32
#define CDPCFG_MAX_ROUTE_DESTINATIONS 64
#ifndef CDPCFG_DIAGNOSTIC_INTERVAL_MS
#define CDPCFG_DIAGNOSTIC_INTERVAL_MS (30UL * 60UL * 1000UL)
#endif

// Opt in across the whole build. Flood application data without route discovery.
// Keep signal observations for one 75-minute report interval plus 15 min slack.
#ifndef CDPCFG_PASSIVE_MESH
#define CDPCFG_PASSIVE_MESH 0
#endif
#ifndef CDPCFG_PASSIVE_SIGNAL_WINDOW_MS
#define CDPCFG_PASSIVE_SIGNAL_WINDOW_MS (90UL * 60UL * 1000UL)
#endif

// How long a routing table entry stays valid without being refreshed.
// Entries are refreshed when a packet is heard directly from that node
// (hop count 0) and by the periodic route keepalive below, so this must stay
// comfortably above CDPCFG_ROUTE_KEEPALIVE_MS or routes age out between
// keepalives and every send falls back to an RREQ.
#ifndef CDPCFG_ROUTE_TTL_MS
#define CDPCFG_ROUTE_TTL_MS (1000UL * 60UL * 30UL)   // 30 minutes
#endif

// Most neighbours reported in one signal-health payload. The data section is
// MAX_DATA_LENGTH (228) bytes and each entry costs roughly 26, so 6 leaves margin.
// Entries are sorted best-signal-first and any truncation is logged.
#ifndef CDPCFG_SIGNAL_MAX_NEIGHBORS
#define CDPCFG_SIGNAL_MAX_NEIGHBORS 6
#endif

// How often a duck broadcasts a one-hop neighbour keepalive. Missing gateway
// routes are separately discovered by a bounded, targeted RREQ.
// Neighbours that hear it refresh our entry in their table and answer with an
// RREP, which refreshes theirs in ours. Keep it well under CDPCFG_ROUTE_TTL_MS.
#ifndef CDPCFG_ROUTE_KEEPALIVE_MS
#define CDPCFG_ROUTE_KEEPALIVE_MS (1000UL * 60UL * 10UL)   // 10 minutes
#endif

// Access point IP adress

#define CDPCFG_AP_IP1 192
#define CDPCFG_AP_IP2 168
#define CDPCFG_AP_IP3 1
#define CDPCFG_AP_IP4 1

/** @brief Asyncwebserver Port */
#define CDPCFG_WEB_PORT 80

#define BAT_TEENSY_POWER_OFF_V 3.45f
#define BAT_TEENSY_POWER_ON_V 3.63f
#define BAT_V_EMPTY 3.2f
#define BAT_V_FULL 4.2f

/// Frequency Range. Set for US Region 915.0Mhz
#define CDPCFG_RF_LORA_FREQ 915.0f
#define CDPCFG_RF_LORA_FREQ_HZ 915000000
/// Bandwidth. Default is 125Mhz
#define CDPCFG_RF_LORA_BW 125.0f
/// Spread Factor
#define CDPCFG_RF_LORA_SF 7
/// Transmit Power
#define CDPCFG_RF_LORA_TXPOW 22
/// Antenna Gain correction
#define CDPCFG_RF_LORA_GAIN 0

/// CDP message buffer max length
#define CDPCFG_CDP_BUFSIZE 256
/// CDP UUID generator max length
#define CDPCFG_UUID_LEN 8

/// CDP chat circular buffer size
#define CDPCFG_CDP_CHATBUF_SIZE 15

/// CDP ALIVE timer duration in milliseconds
#define CDPCFG_MILLIS_ALIVE 1800000
/// CDP REBOOT timer duration in milliseconds
#define CDPCFG_MILLIS_REBOOT 43200000

/// CDP RGB Led RED Pin default value
#define CDPCFG_PIN_RGBLED_R 25
/// CDP RGB Led GREEN Pin default value
#define CDPCFG_PIN_RGBLED_G 4
/// CDP RGB Led BLUE Pin default value
#define CDPCFG_PIN_RGBLED_B 2

/// CDP Channel Frequencies
#define CDPCFG_RADIO_CHANNEL_1 CDPCFG_RF_LORA_FREQ
#define CDPCFG_RADIO_CHANNEL_2 914.0
#define CDPCFG_RADIO_CHANNEL_3 913.0
#define CDPCFG_RADIO_CHANNEL_4 912.0
#define CDPCFG_RADIO_CHANNEL_5 911.0
#define CDPCFG_RADIO_CHANNEL_6 910.0

// CDP Acceptable Signal Ranges
#define RSSI_MAX (-20.0f)
#define RSSI_MIN (-131.0f)
#define SNR_MAX 30.0f
#define SNR_MIN (-30.0f)

#ifndef CDPCFG_OLED_CLASS
#if defined(CDPCFG_OLED_NONE)
// do nothing
#elif defined(CDPCFG_OLED_64x32)
// smaller displays
#define CDPCFG_OLED_CLASS U8G2_SSD1306_64X32_NONAME_F_SW_I2C
#else
// classic default
#define CDPCFG_OLED_CLASS U8G2_SSD1306_128X64_NONAME_F_SW_I2C
#endif // CDPCFG_OLED_NONE
#endif // CDPCFG_OLED_CLASS

#endif // CDPCFG_H
