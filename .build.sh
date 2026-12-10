#!/bin/bash

buildArg=$1

mapfile -d '' srcfiles < <(find src -type f -name '*.c' -print0)

if [[ $buildArg == "clear" ]]; then
    rm -rf bin

elif [[ $buildArg == "compile" ]]; then
    mkdir -p bin
    gcc -lcurl -larchive -Os -std=gnu11 -Wall -Wextra -pedantic -fwrapv ${srcfiles[@]} -o ./bin/npkg

elif [[ $buildArg == "startServer" ]]; then
    python3 -m http.server 8000 1>/dev/null 2>/dev/null

else
    bash .build.sh "clear"
    bash .build.sh "compile"
fi
