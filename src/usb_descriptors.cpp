/*
 * USB Descriptor Implementation
 */

#include "usb_descriptors.h"

// Device descriptor
const tusb_desc_device_t desc_device = {
    .bLength = sizeof(tusb_desc_device_t),
    .bDescriptorType = TUSB_DESC_DEVICE,
    .bcdUSB = USB_BCD,
    .bDeviceClass = 0x00,
    .bDeviceSubClass = 0x00,
    .bDeviceProtocol = 0x00,
    .bMaxPacketSize0 = CFG_TUD_ENDPOINT0_SIZE,
    .idVendor = USB_VID,
    .idProduct = USB_PID,
    .bcdDevice = 0x0100,
    .iManufacturer = 0x01,
    .iProduct = 0x02,
    .iSerialNumber = 0x03,
    .bNumConfigurations = 0x01
};

// HID Report Descriptor - Complete FFB Wheel
const uint8_t desc_hid_report[] = {
    // === JOYSTICK INPUT REPORT (Report ID 1) ===
    0x05, 0x01,        // Usage Page (Generic Desktop)
    0x09, 0x04,        // Usage (Joystick)
    0xA1, 0x01,        // Collection (Application)
    0x85, RID_JOYSTICK, // Report ID (1)
    
    // X Axis (Steering)
    0x09, 0x30,        // Usage (X)
    0x16, 0x00, 0x80,  // Logical Minimum (-32768)
    0x26, 0xFF, 0x7F,  // Logical Maximum (32767)
    0x75, 0x10,        // Report Size (16)
    0x95, 0x01,        // Report Count (1)
    0x81, 0x02,        // Input (Data,Var,Abs)
    
    // Y Axis (Throttle)
    0x09, 0x31,        // Usage (Y)
    0x15, 0x00,        // Logical Minimum (0)
    0x26, 0xFF, 0x7F,  // Logical Maximum (32767)
    0x81, 0x02,        // Input (Data,Var,Abs)
    
    // Z Axis (Brake)
    0x09, 0x32,        // Usage (Z)
    0x81, 0x02,        // Input (Data,Var,Abs)
    
    // 16 Buttons
    0x05, 0x09,        // Usage Page (Button)
    0x19, 0x01,        // Usage Minimum (1)
    0x29, 0x10,        // Usage Maximum (16)
    0x15, 0x00,        // Logical Minimum (0)
    0x25, 0x01,        // Logical Maximum (1)
    0x75, 0x01,        // Report Size (1)
    0x95, 0x10,        // Report Count (16)
    0x81, 0x02,        // Input (Data,Var,Abs)
    
    0xC0,              // End Collection

    // === PID STATE INPUT (Report ID 2) ===
    0x05, 0x0F,        // Usage Page (Physical Interface Device)
    0x09, 0x92,        // Usage (PID State Report)
    0xA1, 0x01,        // Collection (Application)
    0x85, RID_PID_INPUT, // Report ID (2)
    
    0x09, 0x9F,        // Device Paused
    0x09, 0xA0,        // Actuators Enabled
    0x09, 0xA4,        // Safety Switch
    0x15, 0x00,        // Logical Minimum (0)
    0x25, 0x01,        // Logical Maximum (1)
    0x75, 0x01,        // Report Size (1)
    0x95, 0x03,        // Report Count (3)
    0x81, 0x02,        // Input (Data,Var,Abs)
    
    0x75, 0x05,        // Padding
    0x95, 0x01,        // Report Count (1)
    0x81, 0x03,        // Input (Const,Var,Abs)
    
    0x09, 0x94,        // Effect Playing
    0x81, 0x02,        // Input (Data,Var,Abs)
    
    0x75, 0x07,        // Padding
    0x95, 0x01,        // Report Count (1)
    0x81, 0x03,        // Input (Const,Var,Abs)
    
    0x09, 0x22,        // Effect Block Index
    0x15, 0x01,        // Logical Minimum (1)
    0x25, 0x28,        // Logical Maximum (40)
    0x75, 0x08,        // Report Size (8)
    0x95, 0x01,        // Report Count (1)
    0x81, 0x02,        // Input (Data,Var,Abs)
    
    0xC0,              // End Collection

    // === PID DEVICE CONTROL OUTPUT (Report ID 3) ===
    0x09, 0x96,        // Usage (PID Device Control)
    0xA1, 0x01,        // Collection (Application)
    0x85, RID_PID_OUTPUT, // Report ID (3)
    
    0x09, 0x22,        // Effect Block Index
    0x15, 0x01,        // Logical Minimum (1)
    0x25, 0x28,        // Logical Maximum (40)
    0x75, 0x08,        // Report Size (8)
    0x95, 0x01,        // Report Count (1)
    0x91, 0x02,        // Output (Data,Var,Abs)
    
    0x09, 0x97,        // PID Device Control
    0x15, 0x01,        // Logical Minimum (1)
    0x25, 0x08,        // Logical Maximum (8)
    0x91, 0x02,        // Output (Data,Var,Abs)
    
    0xC0,              // End Collection

    // === EFFECT OPERATION OUTPUT (Report ID 4) ===
    0x09, 0x77,        // Usage (Effect Operation Report)
    0xA1, 0x01,        // Collection (Application)
    0x85, RID_EFFECT_OP, // Report ID (4)
    
    0x09, 0x22,        // Effect Block Index
    0x91, 0x02,        // Output (Data,Var,Abs)
    
    0x09, 0x78,        // Effect Operation
    0x15, 0x01,        // Logical Minimum (1)
    0x25, 0x03,        // Logical Maximum (3)
    0x91, 0x02,        // Output (Data,Var,Abs)
    
    0x09, 0x7F,        // Loop Count
    0x15, 0x00,        // Logical Minimum (0)
    0x26, 0xFF, 0x00,  // Logical Maximum (255)
    0x91, 0x02,        // Output (Data,Var,Abs)
    
    0xC0,              // End Collection

    // === SET EFFECT FEATURE (Report ID 5) ===
    0x09, 0x21,        // Usage (Set Effect Report)
    0xA1, 0x01,        // Collection (Application)
    0x85, RID_SET_EFFECT, // Report ID (5)
    
    0x09, 0x22,        // Effect Block Index
    0x15, 0x01,        // Logical Minimum (1)
    0x25, 0x28,        // Logical Maximum (40)
    0x75, 0x08,        // Report Size (8)
    0x95, 0x01,        // Report Count (1)
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    0x09, 0x25,        // Effect Type
    0xA1, 0x02,        // Collection (Logical)
    0x09, 0x26,        // ET Constant Force
    0x09, 0x27,        // ET Ramp
    0x09, 0x30,        // ET Square
    0x09, 0x31,        // ET Sine
    0x09, 0x32,        // ET Triangle
    0x09, 0x33,        // ET Sawtooth Up
    0x09, 0x34,        // ET Sawtooth Down
    0x09, 0x40,        // ET Spring
    0x09, 0x41,        // ET Damper
    0x09, 0x42,        // ET Inertia
    0x09, 0x43,        // ET Friction
    0x15, 0x01,        // Logical Minimum (1)
    0x25, 0x0C,        // Logical Maximum (12)
    0xB1, 0x00,        // Feature (Data,Ary,Abs)
    0xC0,              // End Collection
    
    0x09, 0x50,        // Duration
    0x15, 0x00,        // Logical Minimum (0)
    0x26, 0xFF, 0x7F,  // Logical Maximum (32767)
    0x75, 0x10,        // Report Size (16)
    0x95, 0x01,        // Report Count (1)
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    0x09, 0x52,        // Gain
    0x15, 0x00,        // Logical Minimum (0)
    0x26, 0xFF, 0x00,  // Logical Maximum (255)
    0x75, 0x08,        // Report Size (8)
    0x95, 0x01,        // Report Count (1)
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    0xC0,              // End Collection

    // === SET CONSTANT FORCE FEATURE (Report ID 6) ===
    0x09, 0x73,        // Usage (Set Constant Force Report)
    0xA1, 0x01,        // Collection (Application)
    0x85, RID_CONSTANT_F, // Report ID (6)
    
    0x09, 0x22,        // Effect Block Index
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    0x09, 0x70,        // Magnitude
    0x16, 0x00, 0x80,  // Logical Minimum (-32768)
    0x26, 0xFF, 0x7F,  // Logical Maximum (32767)
    0x75, 0x10,        // Report Size (16)
    0x95, 0x01,        // Report Count (1)
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    0xC0,              // End Collection

    // === SET CONDITION FEATURE (Report ID 7) ===
    0x09, 0x75,        // Usage (Set Condition Report)
    0xA1, 0x01,        // Collection (Application)
    0x85, RID_CONDITION, // Report ID (7)
    
    0x09, 0x22,        // Effect Block Index
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    0x09, 0x60,        // CP Offset
    0x16, 0x00, 0x80,  // Logical Minimum (-32768)
    0x26, 0xFF, 0x7F,  // Logical Maximum (32767)
    0x75, 0x10,        // Report Size (16)
    0x95, 0x01,        // Report Count (1)
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    0x09, 0x61,        // Positive Coefficient
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    0x09, 0x62,        // Negative Coefficient
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    0x09, 0x63,        // Positive Saturation
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    0x09, 0x64,        // Negative Saturation
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    0x09, 0x65,        // Dead Band
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    0xC0,              // End Collection

    // === PID POOL FEATURE (Report ID 8) ===
    0x09, 0x7D,        // Usage (PID Pool Report)
    0xA1, 0x01,        // Collection (Application)
    0x85, RID_PID_POOL, // Report ID (8)
    
    0x09, 0x83,        // RAM Pool Size
    0x15, 0x00,        // Logical Minimum (0)
    0x26, 0xFF, 0xFF,  // Logical Maximum (65535)
    0x75, 0x10,        // Report Size (16)
    0x95, 0x01,        // Report Count (1)
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    0x09, 0xA9,        // Simultaneous Effects Max
    0x15, 0x00,        // Logical Minimum (0)
    0x25, 0x28,        // Logical Maximum (40)
    0x75, 0x08,        // Report Size (8)
    0x95, 0x01,        // Report Count (1)
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    0x09, 0xAB,        // Device Managed Pool
    0x15, 0x00,        // Logical Minimum (0)
    0x25, 0x01,        // Logical Maximum (1)
    0x75, 0x01,        // Report Size (1)
    0x95, 0x01,        // Report Count (1)
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    0x09, 0xAC,        // Shared Parameter Blocks
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    0xC0               // End Collection
};

const uint16_t desc_hid_report_len = sizeof(desc_hid_report);

// Configuration descriptor
#define CONFIG_TOTAL_LEN  (TUD_CONFIG_DESC_LEN + TUD_HID_INOUT_DESC_LEN + TUD_HID_INOUT_DESC_LEN)

const uint8_t desc_configuration[] = {
    TUD_CONFIG_DESCRIPTOR(1, ITF_NUM_TOTAL, 0, CONFIG_TOTAL_LEN, 
        TUSB_DESC_CONFIG_ATT_REMOTE_WAKEUP, 250),
    
    // Interface 0: Joystick (IN only)
    TUD_HID_DESCRIPTOR(ITF_NUM_JOYSTICK, 0, HID_ITF_PROTOCOL_NONE, 
        desc_hid_report_len, EPNUM_JOYSTICK_IN, CFG_TUD_HID_EP_BUFSIZE, 1),
    
    // Interface 1: PID Force Feedback (IN + OUT)
    TUD_HID_INOUT_DESCRIPTOR(ITF_NUM_PID, 0, HID_ITF_PROTOCOL_NONE, 
        desc_hid_report_len, EPNUM_PID_OUT, EPNUM_PID_IN, CFG_TUD_HID_EP_BUFSIZE, 1)
};

const uint16_t desc_configuration_len = sizeof(desc_configuration);

// String descriptors
const char* string_desc_arr[] = {
    (const char[]){0x09, 0x04},  // 0: Language (English US)
    "Logitech",                   // 1: Manufacturer
    "G923 Racing Wheel",          // 2: Product
    "1234567890"                  // 3: Serial
};

const uint8_t string_desc_count = sizeof(string_desc_arr) / sizeof(string_desc_arr[0]);