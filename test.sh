#!/bin/sh
set -eu
mkdir -p .build/Tank
rm -f .build/node.gcda .build/level.gcda
cp Tank/Tank.ino Tank/Level.h .build/Tank/
sed 's/appKey\[16\] PROGMEM = {}/appKey[16] PROGMEM = {1}/' Tank/Keys.example > .build/Tank/Keys.h
echo '1/2 ADC conversion'
g++ -Wall -Werror --coverage tests/level.cpp -o .build/level
.build/level
echo '2/2 LoRaWAN scheduling and payload'
g++ -std=c++20 -Wall -Werror --coverage -Itests/mock -I.build tests/node.cpp -o .build/node
.build/node
gcov -n .build/level*.gcno .build/node*.gcno
