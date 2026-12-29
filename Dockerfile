FROM gcc:14-bookworm AS tools
ARG CLI_VERSION=1.6.1
RUN curl -fsSL https://downloads.arduino.cc/arduino-cli/arduino-cli_${CLI_VERSION}_Linux_64bit.tar.gz -o cli.tar.gz && tar xf cli.tar.gz -C /usr/local/bin arduino-cli && rm cli.tar.gz
RUN arduino-cli core update-index && arduino-cli core install arduino:avr@1.8.8 && arduino-cli lib install "MCCI LoRaWAN LMIC library@6.1.0"

FROM tools AS test
WORKDIR /src
COPY Tank/Tank.ino Tank/Level.h Tank/Keys.example Tank/
COPY tests tests
COPY build.sh test.sh ./
RUN ./test.sh && cp Tank/Keys.example Tank/Keys.h && ./build.sh
