# OPlus oplusSensor AIDL HAL

Standalone implementation of `vendor.oplus.hardware.oplusSensor.ISensorFeature` (v1) for AArch64 Android. Built from the reconstructed source with local implementations of the `libhwm` entry points, so no OPlus libraries are required; the binary links only to system libs.

Build:

```sh
./standalone/build.sh
```

The built service is staged at `standalone/dist/vendor-oplus-hardware-oplusSensor-V1-service`.
