#pragma once
#include <stdbool.h>
#include <stdint.h>

#define INI_PATH    "/data/GoldHEN/plugins/PS4Overclocking.ini"
#define STATE_PATH  "/data/GoldHEN/plugins/PS4Overclocking.state"
#define FAN_DEFAULT 79
#define FAN_PANIC   40
#define TEMP_CLEAR  60
#define BTN_UP       0x0010u
#define BTN_DOWN     0x0040u
#define BTN_L1       0x0400u
#define BTN_R1       0x0800u
#define BTN_TRIANGLE 0x1000u

typedef struct { int enabled, target_mhz, fan_target_temp, trip_temp; } Config;

#define PUBLIC __attribute__((visibility("default")))
int32_t PUBLIC plugin_load(int32_t argc, const char *argv[]);
int32_t PUBLIC plugin_unload(int32_t argc, const char *argv[]);
