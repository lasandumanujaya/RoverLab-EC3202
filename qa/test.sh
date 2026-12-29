#!/bin/sh
set -eu
cd "$(dirname "$0")"/..
g++ -std=c++17 -Wall -Wextra -pedantic -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -no-pie qa/core.cpp engine.cpp -o qa/core
ASAN_OPTIONS=detect_leaks=0 UBSAN_OPTIONS=halt_on_error=1 ./qa/core
g++ -std=c++17 -Wall -Wextra qa/reference.cpp engine.cpp -o qa/reference
