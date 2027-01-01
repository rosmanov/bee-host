#!/bin/bash -
# Builds and runs the unit tests on the build host.
# Usage: ./test.sh [-s] [ctest args...]
#   -s  disable AddressSanitizer/UBSan

project_dir="$(cd "$(dirname "$0")" && pwd)"
build_dir="$project_dir/build-test"
sanitize=ON

if [ "$1" = "-s" ]; then
  sanitize=OFF
  shift
fi

set -e
cmake -S "$project_dir" -B "$build_dir" -DCMAKE_BUILD_TYPE=Debug \
  -DBUILD_TESTING=ON -DSANITIZE="$sanitize" >/dev/null
cmake --build "$build_dir" -j "$(getconf _NPROCESSORS_ONLN)"
ctest --test-dir "$build_dir" --output-on-failure "$@"
