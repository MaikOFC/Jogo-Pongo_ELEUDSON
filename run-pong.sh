#!/usr/bin/env bash

export PATH=/mingw64/bin:/usr/bin:$PATH
export TERM=xterm-256color

cd "$(dirname "$0")"
exec ./pong.exe
