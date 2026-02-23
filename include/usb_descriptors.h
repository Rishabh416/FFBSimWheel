/*
 * USB Descriptors for FFB Racing Wheel
 */

#ifndef USB_DESCRIPTORS_H
#define USB_DESCRIPTORS_H

#include <tusb.h>

// USB Device IDs
#define USB_VID  0x046D  // Logitech
#define USB_PID  0xC262  // G923 Racing Wheel
#define USB_BCD  0x0200  // USB 2.0

// Interface numbers
#define ITF_NUM_JOYSTICK  0
#define ITF_NUM_PID       1
#define ITF_NUM_TOTAL     2

// Endpoint addresses
#define EPNUM_JOYSTICK_IN   0x81
#define EPNUM_PID_IN        0x82
#define EPNUM_PID_OUT       0x02  // OUT endpoint for FFB data

// Report IDs
#define RID_JOYSTICK    1
#define RID_PID_INPUT   2
#define RID_PID_OUTPUT  3
#define RID_EFFECT_OP   4
#define RID_SET_EFFECT  5
#define RID_CONSTANT_F  6
#define RID_CONDITION   7
#define RID_PID_POOL    8

// HID Report Descriptor
extern const uint8_t desc_hid_report[];
extern const uint16_t desc_hid_report_len;

// Device descriptor
extern const tusb_desc_device_t desc_device;

// Configuration descriptor
extern const uint8_t desc_configuration[];
extern const uint16_t desc_configuration_len;

// String descriptors
extern const char* string_desc_arr[];
extern const uint8_t string_desc_count;

#endif // USB_DESCRIPTORS_H