# Water tank monitor

Arduino Uno R3, Jaycar XC4392 and DFRobot KIT0139. Reports water depth above the probe and raw ADC counts every 15 minutes over Class A LoRaWAN to a Dragino LPS8v2 running ChirpStack.

1. Follow the [wiring and gateway setup](docs/setup.md).
2. Copy `Tank/Keys.example` to `Tank/Keys.h` and enter the OTAA credentials.
3. Run `./build.sh --upload --port /dev/ttyACM0` with the Uno connected.

Run `./test.sh` for native tests with GCC 12+ and gcov. The Dockerfile builds the tests and Uno firmware together.
