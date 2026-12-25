#!/usr/bin/env bash
# Builds and runs the unit tests on native_sim.
set -e

source ~/zephyr-venv/bin/activate
export ZEPHYR_BASE=~/zephyrproject/zephyr

cd "$(dirname "${BASH_SOURCE[0]}")/../tests/unit"
west build -p auto -b native_sim -t run
