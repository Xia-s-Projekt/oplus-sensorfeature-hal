#!/usr/bin/env bash
# Build the reconstructed oplusSensor AIDL HAL for aarch64-linux-android.
set -euo pipefail
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "$HERE/.." && pwd)"
NDK="${NDK:-/mnt/project/android-ndk-r27c}"
TC="$NDK/toolchains/llvm/prebuilt/linux-x86_64"
SYS="$TC/sysroot"
AIDL="${AIDL:-/opt/android-sdk/build-tools/34.0.0/aidl}"
BH="${BINDER_HEADERS:-/mnt/project/Misc/aosp_headers/api36/frameworks/native/libs/binder/ndk/include_platform}"
LIBBINDER="${LIBBINDER_NDK:-/mnt/project/RomTools/ROM_WORKDIR/cos16/erofs/system/system/lib64/libbinder_ndk.so}"
BUILD="$HERE/build"; DIST="$HERE/dist"
rm -rf "$BUILD"; mkdir -p "$BUILD/gen" "$BUILD/inc" "$BUILD/obj" "$DIST"
"$AIDL" --lang=ndk --structured --stability=vintf --version=1 \
    -I"$ROOT/aidl" -o"$BUILD/gen" -h"$BUILD/inc" \
    "$ROOT/aidl/vendor/oplus/hardware/oplusSensor/ISensorFeature.aidl"
CFLAGS=(--target=aarch64-linux-android34 -std=c++17 -fno-exceptions -fno-rtti
    -fvisibility=hidden -fPIC -O2 -I"$BUILD/inc" -I"$ROOT/include"
    -I"$SYS/usr/include" -I"$BH")
SRCS=("$ROOT/src/service.cpp" "$ROOT/src/SensorFeature.cpp" "$ROOT/src/Json.cpp"
      "$HERE/hwm_local.cpp" "$BUILD/gen/vendor/oplus/hardware/oplusSensor/ISensorFeature.cpp")
OBJS=()
for s in "${SRCS[@]}"; do
    o="$BUILD/obj/$(echo "$s" | tr '/' '_' | sed 's/\.cpp$/.o/')"
    "$TC/bin/clang++" "${CFLAGS[@]}" -c "$s" -o "$o"; OBJS+=("$o")
done
"$TC/bin/clang++" --target=aarch64-linux-android34 -stdlib=libc++ -fPIC -pie \
    "${OBJS[@]}" "$SYS/usr/lib/aarch64-linux-android/libc++_static.a" \
    "$SYS/usr/lib/aarch64-linux-android/libc++abi.a" \
    -L"$(dirname "$LIBBINDER")" -lbinder_ndk -llog -lm -ldl -lc \
    -Wl,--no-as-needed -o "$DIST/vendor-oplus-hardware-oplusSensor-V1-service"
"$TC/bin/llvm-strip" --strip-unneeded "$DIST/vendor-oplus-hardware-oplusSensor-V1-service"
ls -l "$DIST/vendor-oplus-hardware-oplusSensor-V1-service"
