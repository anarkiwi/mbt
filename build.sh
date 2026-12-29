#!/bin/sh
set -eu
flags="-DARDUINO_LMIC_PROJECT_CONFIG_H_SUPPRESS -DCFG_au915=1 -DCFG_sx1276_radio=1 -DLMIC_ENABLE_long_messages=0 -DLMIC_ENABLE_DeviceTimeReq=0 -DLMIC_ENABLE_LinkCheckReq=0 -DDISABLE_LMIC_FAILURE_TO"
arduino-cli compile -b arduino:avr:uno --build-property "build.extra_flags=$flags" "$@" Tank
