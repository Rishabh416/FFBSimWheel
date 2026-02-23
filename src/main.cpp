/*
 * RP2040 FFB Racing Wheel - Working Version
 * Uses Adafruit TinyUSB with proper device initialization
 */

#include <Arduino.h>
#include <Adafruit_TinyUSB.h>  // Use <> not "" for system library

// USB IDs - These MUST match your build_flags
#define USB_VID  0x046D  // Logitech
#define USB_PID  0xC262  // G923

// Report IDs
#define RID_JOYSTICK    1
#define RID_PID_INPUT   2
#define RID_PID_OUTPUT  3
#define RID_EFFECT_OP   4
#define RID_SET_EFFECT  5
#define RID_CONSTANT_F  6
#define RID_CONDITION   7
#define RID_PID_POOL    8

// HID Report Descriptor - COMPLETE (your existing descriptor is fine)
uint8_t const desc_hid_report[] = {
    // === MAIN JOYSTICK APPLICATION COLLECTION ===
    // This MUST be a single Application Collection containing both input and FFB
    0x05, 0x01,        // Usage Page (Generic Desktop)
    0x09, 0x04,        // Usage (Joystick)
    0xA1, 0x01,        // Collection (Application)
    0x85, RID_JOYSTICK, // Report ID (1)
    
    // X Axis (Steering) - 16 bits
    0x09, 0x30,        // Usage (X)
    0x16, 0x00, 0x80,  // Logical Minimum (-32768)
    0x26, 0xFF, 0x7F,  // Logical Maximum (32767)
    0x75, 0x10,        // Report Size (16)
    0x95, 0x01,        // Report Count (1)
    0x81, 0x02,        // Input (Data,Var,Abs)
    
    // Y Axis (Throttle) - 16 bits
    0x09, 0x31,        // Usage (Y)
    0x15, 0x00,        // Logical Minimum (0)
    0x26, 0xFF, 0x7F,  // Logical Maximum (32767)
    0x81, 0x02,        // Input (Data,Var,Abs)
    
    // Z Axis (Brake) - 16 bits
    0x09, 0x32,        // Usage (Z)
    0x81, 0x02,        // Input (Data,Var,Abs)
    
    // 16 Buttons - 16 bits (2 bytes)
    0x05, 0x09,        // Usage Page (Button)
    0x19, 0x01,        // Usage Minimum (1)
    0x29, 0x10,        // Usage Maximum (16)
    0x15, 0x00,        // Logical Minimum (0)
    0x25, 0x01,        // Logical Maximum (1)
    0x75, 0x01,        // Report Size (1)
    0x95, 0x10,        // Report Count (16)
    0x81, 0x02,        // Input (Data,Var,Abs)
    
    // === PID STATE INPUT (Report ID 2) - SUB-COLLECTION ===
    0x05, 0x0F,        // Usage Page (Physical Interface Device)
    0x09, 0x92,        // Usage (PID State Report)
    0xA1, 0x02,        // Collection (Logical) - NOT Application!
    0x85, RID_PID_INPUT, // Report ID (2)
    
    // Status bits: Device Paused, Actuators Enabled, Safety Switch - 3 bits
    0x09, 0x9F,        // Device Paused
    0x09, 0xA0,        // Actuators Enabled
    0x09, 0xA4,        // Safety Switch
    0x15, 0x00,        // Logical Minimum (0)
    0x25, 0x01,        // Logical Maximum (1)
    0x75, 0x01,        // Report Size (1)
    0x95, 0x03,        // Report Count (3)
    0x81, 0x02,        // Input (Data,Var,Abs)
    
    // Padding to byte boundary - 5 bits
    0x75, 0x05,        // Report Size (5)
    0x95, 0x01,        // Report Count (1)
    0x81, 0x03,        // Input (Const,Var,Abs)
    
    // Effect Playing - 1 bit
    0x09, 0x94,        // Effect Playing
    0x75, 0x01,        // Report Size (1)
    0x95, 0x01,        // Report Count (1)
    0x81, 0x02,        // Input (Data,Var,Abs)
    
    // Padding to byte boundary - 7 bits
    0x75, 0x07,        // Report Size (7)
    0x95, 0x01,        // Report Count (1)
    0x81, 0x03,        // Input (Const,Var,Abs)
    
    // Effect Block Index - 8 bits (1 byte)
    0x09, 0x22,        // Effect Block Index
    0x15, 0x01,        // Logical Minimum (1)
    0x25, 0x28,        // Logical Maximum (40)
    0x75, 0x08,        // Report Size (8)
    0x95, 0x01,        // Report Count (1)
    0x81, 0x02,        // Input (Data,Var,Abs)
    0xC0,              // End Collection (Logical)

    // === PID DEVICE CONTROL OUTPUT (Report ID 3) - SUB-COLLECTION ===
    0x09, 0x96,        // Usage (PID Device Control)
    0xA1, 0x02,        // Collection (Logical)
    0x85, RID_PID_OUTPUT, // Report ID (3)
    
    // Effect Block Index - 8 bits
    0x09, 0x22,        // Effect Block Index
    0x15, 0x01,        // Logical Minimum (1)
    0x25, 0x28,        // Logical Maximum (40)
    0x75, 0x08,        // Report Size (8)
    0x95, 0x01,        // Report Count (1)
    0x91, 0x02,        // Output (Data,Var,Abs)
    
    // PID Device Control - 8 bits
    0x09, 0x97,        // PID Device Control
    0x15, 0x01,        // Logical Minimum (1)
    0x25, 0x08,        // Logical Maximum (8)
    0x91, 0x02,        // Output (Data,Var,Abs)
    0xC0,              // End Collection (Logical)

    // === EFFECT OPERATION OUTPUT (Report ID 4) - SUB-COLLECTION ===
    0x09, 0x77,        // Usage (Effect Operation Report)
    0xA1, 0x02,        // Collection (Logical)
    0x85, RID_EFFECT_OP, // Report ID (4)
    
    // Effect Block Index - 8 bits
    0x09, 0x22,        // Effect Block Index
    0x15, 0x01,        // Logical Minimum (1)
    0x25, 0x28,        // Logical Maximum (40)
    0x75, 0x08,        // Report Size (8)
    0x95, 0x01,        // Report Count (1)
    0x91, 0x02,        // Output (Data,Var,Abs)
    
    // Effect Operation - 8 bits
    0x09, 0x78,        // Effect Operation
    0x15, 0x01,        // Logical Minimum (1)
    0x25, 0x03,        // Logical Maximum (3)
    0x91, 0x02,        // Output (Data,Var,Abs)
    
    // Loop Count - 8 bits
    0x09, 0x7F,        // Loop Count
    0x15, 0x00,        // Logical Minimum (0)
    0x26, 0xFF, 0x00,  // Logical Maximum (255)
    0x91, 0x02,        // Output (Data,Var,Abs)
    0xC0,              // End Collection (Logical)

    // === SET EFFECT FEATURE (Report ID 5) - SUB-COLLECTION ===
    0x09, 0x21,        // Usage (Set Effect Report)
    0xA1, 0x02,        // Collection (Logical)
    0x85, RID_SET_EFFECT, // Report ID (5)
    
    // Effect Block Index - 8 bits
    0x09, 0x22,        // Effect Block Index
    0x15, 0x01,        // Logical Minimum (1)
    0x25, 0x28,        // Logical Maximum (40)
    0x75, 0x08,        // Report Size (8)
    0x95, 0x01,        // Report Count (1)
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    // Effect Type - 8 bits (single value)
    0x09, 0x25,        // Effect Type
    0x15, 0x01,        // Logical Minimum (1)
    0x25, 0x0C,        // Logical Maximum (12)
    0x75, 0x08,        // Report Size (8)
    0x95, 0x01,        // Report Count (1)
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    // Duration - 16 bits
    0x09, 0x50,        // Duration
    0x15, 0x00,        // Logical Minimum (0)
    0x26, 0xFF, 0x7F,  // Logical Maximum (32767)
    0x75, 0x10,        // Report Size (16)
    0x95, 0x01,        // Report Count (1)
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    // Gain - 16 bits
    0x09, 0x52,        // Gain
    0x15, 0x00,        // Logical Minimum (0)
    0x26, 0xFF, 0x7F,  // Logical Maximum (32767)
    0x75, 0x10,        // Report Size (16)
    0x95, 0x01,        // Report Count (1)
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    0xC0,              // End Collection (Logical)

    // === SET CONSTANT FORCE FEATURE (Report ID 6) - SUB-COLLECTION ===
    0x09, 0x73,        // Usage (Set Constant Force Report)
    0xA1, 0x02,        // Collection (Logical)
    0x85, RID_CONSTANT_F, // Report ID (6)
    
    // Effect Block Index - 8 bits
    0x09, 0x22,        // Effect Block Index
    0x15, 0x01,        // Logical Minimum (1)
    0x25, 0x28,        // Logical Maximum (40)
    0x75, 0x08,        // Report Size (8)
    0x95, 0x01,        // Report Count (1)
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    // Magnitude - 16 bits
    0x09, 0x70,        // Magnitude
    0x16, 0x00, 0x80,  // Logical Minimum (-32768)
    0x26, 0xFF, 0x7F,  // Logical Maximum (32767)
    0x75, 0x10,        // Report Size (16)
    0x95, 0x01,        // Report Count (1)
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    0xC0,              // End Collection (Logical)

    // === SET CONDITION FEATURE (Report ID 7) - SUB-COLLECTION ===
    0x09, 0x75,        // Usage (Set Condition Report)
    0xA1, 0x02,        // Collection (Logical)
    0x85, RID_CONDITION, // Report ID (7)
    
    // Effect Block Index - 8 bits
    0x09, 0x22,        // Effect Block Index
    0x15, 0x01,        // Logical Minimum (1)
    0x25, 0x28,        // Logical Maximum (40)
    0x75, 0x08,        // Report Size (8)
    0x95, 0x01,        // Report Count (1)
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    // CP Offset - 16 bits
    0x09, 0x60,        // CP Offset
    0x16, 0x00, 0x80,  // Logical Minimum (-32768)
    0x26, 0xFF, 0x7F,  // Logical Maximum (32767)
    0x75, 0x10,        // Report Size (16)
    0x95, 0x01,        // Report Count (1)
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    // Positive Coefficient - 16 bits
    0x09, 0x61,        // Positive Coefficient
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    // Negative Coefficient - 16 bits
    0x09, 0x62,        // Negative Coefficient
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    // Positive Saturation - 16 bits
    0x09, 0x63,        // Positive Saturation
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    // Negative Saturation - 16 bits
    0x09, 0x64,        // Negative Saturation
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    // Dead Band - 16 bits
    0x09, 0x65,        // Dead Band
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    0xC0,              // End Collection (Logical)

    // === PID POOL FEATURE (Report ID 8) - SUB-COLLECTION ===
    0x09, 0x7D,        // Usage (PID Pool Report)
    0xA1, 0x02,        // Collection (Logical)
    0x85, RID_PID_POOL, // Report ID (8)
    
    // RAM Pool Size - 16 bits
    0x09, 0x83,        // RAM Pool Size
    0x15, 0x00,        // Logical Minimum (0)
    0x26, 0xFF, 0xFF,  // Logical Maximum (65535)
    0x75, 0x10,        // Report Size (16)
    0x95, 0x01,        // Report Count (1)
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    // Simultaneous Effects Max - 8 bits
    0x09, 0xA9,        // Simultaneous Effects Max
    0x15, 0x00,        // Logical Minimum (0)
    0x25, 0x28,        // Logical Maximum (40)
    0x75, 0x08,        // Report Size (8)
    0x95, 0x01,        // Report Count (1)
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    // Device Managed Pool - 1 bit
    0x09, 0xAB,        // Device Managed Pool
    0x15, 0x00,        // Logical Minimum (0)
    0x25, 0x01,        // Logical Maximum (1)
    0x75, 0x01,        // Report Size (1)
    0x95, 0x01,        // Report Count (1)
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    // Shared Parameter Blocks - 1 bit
    0x09, 0xAC,        // Shared Parameter Blocks
    0xB1, 0x02,        // Feature (Data,Var,Abs)
    
    // Padding to byte boundary - 6 bits
    0x75, 0x06,        // Report Size (6)
    0x95, 0x01,        // Report Count (1)
    0xB1, 0x03,        // Feature (Const,Var,Abs)
    0xC0,              // End Collection (Logical)
    
    0xC0               // End Main Application Collection
};

// USB HID Device
Adafruit_USBD_HID usb_hid;

// FFB State
struct EffectState {
    uint8_t  type;
    int16_t  magnitude;
    int16_t  offset;
    int16_t  gain;
    int16_t  pos_coeff;
    int16_t  neg_coeff;
    int16_t  pos_sat;
    int16_t  neg_sat;
    int16_t  dead_band;
    uint16_t duration;
    uint32_t start_time;
    bool     playing;
};

#define MAX_EFFECTS 40
EffectState effects[MAX_EFFECTS];
int16_t wheel_position = 0;
int16_t target_torque = 0;
uint8_t active_effect_count = 0;
bool actuators_enabled = true;

unsigned long last_report = 0;
unsigned long last_debug = 0;

// Callbacks
uint16_t get_report_callback(uint8_t report_id, hid_report_type_t report_type, 
                             uint8_t* buffer, uint16_t reqlen) {
    (void)reqlen;
    if (report_type == HID_REPORT_TYPE_FEATURE && report_id == RID_PID_POOL) {
        // DirectInput expects specific values here
        buffer[0] = 0xFF; buffer[1] = 0xFF;  // RAM Pool Size (65535 bytes)
        buffer[2] = 40;                      // Simultaneous Effects Max
        buffer[3] = 0x01;                    // Device Managed Pool = true
        buffer[4] = 0x00;                    // Shared Parameter Blocks = false
        return 5;
    }
    return 0;
}

void set_report_callback(uint8_t report_id, hid_report_type_t report_type, uint8_t const* buffer, uint16_t bufsize) {
    if (report_type == HID_REPORT_TYPE_OUTPUT) {
        if (report_id == RID_PID_OUTPUT && bufsize >= 2) {
            uint8_t control = buffer[1];
            switch (control) {
                case 1: actuators_enabled = true; break;
                case 2: actuators_enabled = false; break;
                case 3:
                    for (int i = 0; i < MAX_EFFECTS; i++) effects[i].playing = false;
                    break;
                case 4:
                    memset(effects, 0, sizeof(effects));
                    break;
            }
        }
        else if (report_id == RID_EFFECT_OP && bufsize >= 3) {
            uint8_t block = buffer[0];
            uint8_t op = buffer[1];
            if (block == 0 || block > MAX_EFFECTS) return;
            
            if (op == 1 || op == 2) {
                if (op == 2) {
                    for (int i = 0; i < MAX_EFFECTS; i++) effects[i].playing = false;
                }
                effects[block - 1].playing = true;
                effects[block - 1].start_time = millis();
            } else if (op == 3) {
                effects[block - 1].playing = false;
            }
        }
    }
    else if (report_type == HID_REPORT_TYPE_FEATURE) {
        // === THIS IS THE UPDATED SECTION ===
        if (report_id == RID_SET_EFFECT && bufsize >= 6) {  // Changed from 5 to 6
            uint8_t block = buffer[0];
            if (block == 0 || block > MAX_EFFECTS) return;
            effects[block - 1].type = buffer[1];
            effects[block - 1].duration = buffer[2] | (buffer[3] << 8);
            effects[block - 1].gain = buffer[4] | (buffer[5] << 8);  // Now 16-bit
        }
        // ===================================
        else if (report_id == RID_CONSTANT_F && bufsize >= 3) {
            uint8_t block = buffer[0];
            if (block == 0 || block > MAX_EFFECTS) return;
            effects[block - 1].magnitude = (int16_t)((buffer[1] << 8) | buffer[2]);
        }
        else if (report_id == RID_CONDITION && bufsize >= 11) {
            uint8_t block = buffer[0];
            if (block == 0 || block > MAX_EFFECTS) return;
            effects[block - 1].offset = (int16_t)((buffer[1] << 8) | buffer[2]);
            effects[block - 1].pos_coeff = (int16_t)((buffer[3] << 8) | buffer[4]);
            effects[block - 1].neg_coeff = (int16_t)((buffer[5] << 8) | buffer[6]);
            effects[block - 1].pos_sat = (int16_t)((buffer[7] << 8) | buffer[8]);
            effects[block - 1].neg_sat = (int16_t)((buffer[9] << 8) | buffer[10]);
        }
    }
}

void setup() {
    // CRITICAL: Set USB ID BEFORE any USB initialization
    // This ensures Windows sees the correct VID/PID
    TinyUSBDevice.setID(USB_VID, USB_PID);
    
    // Initialize HID with our descriptor
    usb_hid.setReportDescriptor(desc_hid_report, sizeof(desc_hid_report));
    usb_hid.setReportCallback(get_report_callback, set_report_callback);
    usb_hid.setPollInterval(1);
    usb_hid.begin();
    
    // Start Serial for debugging
    Serial.begin(115200);
    
    // Wait for USB enumeration with timeout
    unsigned long start = millis();
    while (!TinyUSBDevice.mounted()) {
        if (millis() - start > 5000) {
            Serial.println("USB mount timeout!");
            break;
        }
        delay(10);
    }
    
    Serial.println("RP2040 FFB Wheel Ready!");
    Serial.print("VID: 0x");
    Serial.print(USB_VID, HEX);
    Serial.print(" PID: 0x");
    Serial.println(USB_PID, HEX);
    
    memset(effects, 0, sizeof(effects));
    pinMode(LED_BUILTIN, OUTPUT);
}

void update_ffb() {
    if (!actuators_enabled) {
        target_torque = 0;
        // Serial.println("Actuators disabled");
        return;
    }
    
    int32_t total_force = 0;
    active_effect_count = 0;
    uint32_t current_time = millis();
    
    for (int i = 0; i < MAX_EFFECTS; i++) {
        if (!effects[i].playing) continue;
        
        if (effects[i].duration > 0 && 
            (current_time - effects[i].start_time) > effects[i].duration) {
            effects[i].playing = false;
            continue;
        }
        
        active_effect_count++;
        
        if (effects[i].type == 0x01) {
            total_force += (effects[i].magnitude * effects[i].gain) / 255;
        }
        else if (effects[i].type == 0x08) {
            int32_t displacement = wheel_position - effects[i].offset;
            if (abs(displacement) > effects[i].dead_band) {
                int32_t force;
                if (displacement > 0) {
                    force = (displacement * effects[i].pos_coeff) / 32767;
                    if (force > effects[i].pos_sat) force = effects[i].pos_sat;
                } else {
                    force = (displacement * effects[i].neg_coeff) / 32767;
                    if (force < -effects[i].neg_sat) force = -effects[i].neg_sat;
                }
                total_force += (force * effects[i].gain) / 255;
            }
        }
    }
    
    if (active_effect_count == 0) {
        total_force -= (wheel_position / 150);
    }
    
    if (total_force > 255) total_force = 255;
    if (total_force < -255) total_force = -255;
    target_torque = (int16_t)total_force;
    // Serial.println("Target Torque: " + String(target_torque) + " Active Effects: " + String(active_effect_count));
}

void send_reports() {
    if (!usb_hid.ready()) return;
    
    static uint8_t counter = 0;
    
    // Joystick report - 7 bytes (unchanged)
    uint8_t joy_report[7];
    joy_report[0] = wheel_position & 0xFF;
    joy_report[1] = (wheel_position >> 8) & 0xFF;
    joy_report[2] = 0;
    joy_report[3] = 0;
    joy_report[4] = 0;
    joy_report[5] = 0;
    joy_report[6] = 0;
    
    usb_hid.sendReport(RID_JOYSTICK, joy_report, sizeof(joy_report));
    
    if (++counter >= 10) {
        counter = 0;
        
        // PID State report - NOW 4 bytes (fixed alignment)
        uint8_t pid_report[4];
        pid_report[0] = (actuators_enabled ? 0x02 : 0x00) | 0x04; // Actuators + Safety
        pid_report[1] = (active_effect_count > 0) ? 0x01 : 0x00;  // Effect Playing in byte 1
        pid_report[2] = 0;  // Effect Block Index low (always 0 for now)
        pid_report[3] = 0;  // Effect Block Index high
        
        usb_hid.sendReport(RID_PID_INPUT, pid_report, sizeof(pid_report));
    }
}

void loop() {
    unsigned long now = millis();
    
    if (now - last_report >= 1) {
        last_report = now;
        update_ffb();
        send_reports();
    }
    
    if (millis() - last_debug > 500) {
        last_debug = millis();
        digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
        // Debug: print USB status
        Serial.print("USB Mounted: ");
        Serial.print(TinyUSBDevice.mounted());
        Serial.print(" HID Ready: ");
        Serial.println(usb_hid.ready());
    }
}