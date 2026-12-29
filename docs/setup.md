# Installation

## Hardware

Disconnect power before wiring. Attach the 915 MHz antenna before powering the [XC4392](https://www.jaycar.co.nz/arduino-compatible-long-range-lora-shield/p/XC4392). Seat the shield on the Uno R3 including the ICSP header.

Verify the following assumed routes on your shield revision against the labels or with a continuity meter. Adjust `lmic_pins` in Tank/Tank.ino if needed.

| SX1276 | Uno |
|---|---|
| NSS | D10 |
| RESET | D9 |
| DIO0 | D2 |
| DIO1 | D6 |
| SPI | ICSP |

Keep J_DIO1 connected for LMIC receive timeouts. Check its Arduino-side pin before fitting the jumper. Leave J_DIO2 and J_DIO5 open.

Use the [KIT0139 wiring diagram](https://wiki.dfrobot.com/kit0139/) and supplied 120 Ω converter. Power the Uno via USB and use a separate regulated 12 V DC supply for the loop.

| Connection | Destination |
|---|---|
| Probe red | +12 V |
| Probe black | Converter I+ |
| Converter I− | 12 V supply negative |
| Converter VCC, GND, signal | Uno 5 V, GND, A0 respectively |

Keep 12 V away from the Uno signal and 5 V pins. Keep the electronics and cable vent dry, with the vent open to atmosphere. Mount the probe at the depth datum in a vented freshwater tank. The 0–5 m reading excludes any water below the diaphragm. Use continuous power.

## Local LoRaWAN

Follow [Dragino's built-in server guide](https://wiki.dragino.com/docs/LoRaWAN-Gateway/indoor-gateways/lps8v2/). Use LAN or Wi-Fi for administration. No SIM, cloud account or cellular backhaul is needed with local ChirpStack v4.

1. Confirm AU915 is suitable for your deployment and supported by the gateway. The [EC25-AUX option](https://shop.dragino.com/index.php?product_id=266&rt=product%2Fproduct) specifies the cellular modem. Verify the LoRa plan separately.
2. Set the gateway and local server to AU915 sub-band 2 (ChirpStack `au915_1`, channels 8–15 at 916.8–918.2 MHz and channel 65 at 917.5 MHz). Forward to the built-in server and check the gateway is online. For another AU915 sub-band change the zero-based argument of `LMIC_selectSubBand` to match both settings.
3. Create an AU915 Class A OTAA device profile for LoRaWAN 1.0.3. Paste [decoder.js](../decoder.js) into its JavaScript codec. Add the device to an application with a unique DevEUI and set a unique random 128-bit AppKey.
4. Copy the key template as described in the README. Enter the JoinEUI (AppEUI) and DevEUI in reverse byte order from their displayed hex strings. Keep the AppKey in display order. Use comma-separated C bytes such as `0x12, 0xab`. Keep Keys.h and compiled firmware private.

## Build and verify

With Arduino CLI installed, run from the repository root.

```sh
arduino-cli core update-index
arduino-cli core install arduino:avr@1.8.8
arduino-cli lib install "MCCI LoRaWAN LMIC library@6.1.0"
arduino-cli board list
./build.sh --upload --port /dev/ttyACM0
arduino-cli monitor --port /dev/ttyACM0 --config baudrate=9600
```

Substitute the detected port. Use the build script to apply AU915 and SX1276 flags to the whole library. Opening the monitor can reset the Uno and trigger a new join. Look for `Joined`, then compare the first reading with the ChirpStack device events. Unconfirmed TX completion alone cannot establish reception. If joining stalls, check gateway frames, channel plan, EUI order, key and DIO wiring.

FPort 1 carries two unsigned big-endian 16-bit values, depth in mm followed by ADC count. For example, `0A 05 01 2C` gives 2565 mm and ADC 300. Depth 65535 decodes as null with sensor_fault true. The firmware accepts 3.8–20.5 mA, clamping slight endpoint excursions. Test a disconnected probe with the converter still powered and check the fault flag.

The [DFRobot conversion](https://wiki.dfrobot.com/kit0139/docs/18950) uses 4–20 mA across 120 Ω. Set referenceMv to the measured Uno 5 V rail under load. Check the dry reading and a known immersion depth. Set zeroMv to the dry converter voltage in mV and fullMv to zeroMv + (wetMv − zeroMv) × 5000 / knownDepthMm. Reflash and verify at another depth. At 5 V the ADC resolves about 13 mm per count.
