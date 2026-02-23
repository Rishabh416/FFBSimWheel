/*
 * TinyUSB Configuration - REQUIRED before any tusb.h include
 * This file must be in the include path before the library tusb_config.h
 */

#ifndef _TUSB_CONFIG_H_
#define _TUSB_CONFIG_H_

#ifdef __cplusplus
 extern "C" {
#endif

//--------------------------------------------------------------------
// COMMON CONFIGURATION
//--------------------------------------------------------------------

// Define which RHPort to use (0 for RP2040)
#ifndef CFG_TUSB_RHPORT0_MODE
#define CFG_TUSB_RHPORT0_MODE     OPT_MODE_DEVICE
#endif

// RHPort max operational speed
#ifndef BOARD_TUD_MAX_SPEED
#define BOARD_TUD_MAX_SPEED   OPT_MODE_DEFAULT_SPEED
#endif

//--------------------------------------------------------------------
// DEVICE CONFIGURATION
//--------------------------------------------------------------------

// Device mode with max speed
#ifndef CFG_TUD_MAX_SPEED
#define CFG_TUD_MAX_SPEED     BOARD_TUD_MAX_SPEED
#endif

// Enable HID
#ifndef CFG_TUD_HID
#define CFG_TUD_HID               2
#endif

// HID buffer size
#ifndef CFG_TUD_HID_EP_BUFSIZE
#define CFG_TUD_HID_EP_BUFSIZE    64
#endif

// Enable HID OUT callback
#ifndef CFG_TUD_HID_OUT_CB
#define CFG_TUD_HID_OUT_CB        1
#endif

// Disable other USB classes
#ifndef CFG_TUD_CDC
#define CFG_TUD_CDC               0
#endif

#ifndef CFG_TUD_MSC
#define CFG_TUD_MSC               0
#endif

#ifndef CFG_TUD_MIDI
#define CFG_TUD_MIDI              0
#endif

#ifndef CFG_TUD_VENDOR
#define CFG_TUD_VENDOR            0
#endif

// OS selection
#ifndef CFG_TUSB_OS
#define CFG_TUSB_OS               OPT_OS_PICO
#endif

// Debug level
#ifndef CFG_TUSB_DEBUG
#define CFG_TUSB_DEBUG            0
#endif

#ifdef __cplusplus
 }
#endif

#endif /* _TUSB_CONFIG_H_ */