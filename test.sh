#!/bin/bash

set -e

CC="${CC:-clang}"
CFLAGS="-std=c11 -Wall -Wextra -pedantic"

for file in tests/*.c; do
  [ -f "$file" ] || continue

  executable="${file%.c}.o"

  echo "=== Compiling $file ==="
  "$CC" $CFLAGS "$file" -o "$executable"

  echo "=== Running $executable ==="
  "./$executable"

  echo
done
