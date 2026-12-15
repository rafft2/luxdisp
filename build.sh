#!/bin/bash
set -euxo pipefail

g++ -std=c++11 src/main.cpp -o bin/luxdisp -Iexternal/stb -DASSERT_ENABLED -Wall -Wextra