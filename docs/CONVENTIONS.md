# Reconstruction conventions

This tree is a **source reconstruction** of the OnePlus sensor feature HAL, recovered
from the shipped donor binary
`oos15_old/erofs/odm/bin/hw/vendor-oplus-hardware-oplusSensor-V1-service`
(sha256 `9ddd871e1397750740762be389f78b555fc02262cbe281c7759aa0447980d2c9`).

Nothing here is the original source. Every declaration is backed by a mangled
symbol in the shipped ELF; every body is a translation of Ghidra
decompilation. Where the binary does not establish a fact, the reconstruction
says so instead of inventing one.

## What this service is

The donor binary registers the AIDL interface
`vendor.oplus.hardware.oplusSensor.ISensorFeature/default`. The framework
consumer is `system_ext/lib64/libsensorserviceextimpl.so` in the port, which
holds the strings

    get ISensorFeature service successfully.
    linkToDeath ISensorFeature service successfully.
    %s both ISensorFeature server can't access
    phone_prox
    qti.sensor.phone_prox

and the property `persist.sys.sensor.disable.fusion_phone_prox`. That library
also carries `OplusTpProximitySensor`, `OplusPhoneProximitySensor` and
`OplusFusionProximitySensor` with the strings

    tp_proximity, send far event for gesture
    tp_proximity, device is pickup = %d
    tp_proximity, isLying = %d, distance = %f

So the framework asks this service for the proximity calibration and then
publishes a fused `phone_prox` sensor. That fused sensor is the piece the
framework's screen-off gesture path consumes.

## Layout

```
aidl/vendor/oplus/hardware/oplusSensor/   AIDL interface definition (exact)
include/oplusSensor/                        class declarations
src/                                        implementations
docs/pseudocode/                            raw Ghidra decompilation, one file per function
docs/class_inventory.json                   machine readable class/method inventory
```

## Rules for a reconstructed source file

1. **Signatures come from the symbol table.** `docs/class_inventory.json` holds
   the exact demangled signature and the address of every method. Do not change
   a signature. If a signature is wrong, fix the inventory, not the source.
2. **Bodies come from `docs/pseudocode/`.** The file name encodes the address:
   `<address>_<demangled name>.c`. A body may be reconstructed from a
   different file when the compiler folded several symbols onto one address
   (identical code folding). In that case say so in a comment.
3. **Preserve the recovered behaviour, including the quirks.** The donor's
   `main()` logs `service oplus sensor feature started!` *after* joining the
   thread pool. The donor's `getSensorCalibrationData()` returns an empty
   string for every sensor type it does not dispatch on. These are facts about
   the binary; a "cleaned up" version would be a different program.
4. **Do not invent behaviour.** If a body is not recoverable, write the
   signature and a body that does nothing, with a comment naming the gap.
   `docs/class_inventory.json` lists every such gap under `not_recovered`.
5. **Log strings are literal.** The binary logs with the tag `SensorFeature`
   and specific formats. Reproduce them exactly; they are the best available
   documentation of the original intent.
6. **Comments explain why, not what.** One short line at most. No paragraphs.
7. **Never add an agent, model or collaborator attribution** to a file header.

## Header marking

A hand written header must contain the marker line

```
 * hand-reconstructed
```

on its own line inside the leading comment block.

## The port-side gap this tree exists to close

The donor's binary cannot be copied into the port as-is:

* it needs `vendor.oplus.hardware.oplusSensor-V1-ndk_platform.so` (the AIDL
  backend), which the port does not have;
* it needs `libhfmanagerwrapper.so` to define `HfManagerRemoveGyroBias`. The
  port's `vendor/lib64/libhfmanagerwrapper.so` does not define that symbol, so
  the donor binary fails to link on the device (verified by running the pushed
  donor binary: `cannot locate symbol "HfManagerRemoveGyroBias"`);
* it reads `/odm/etc/sensor/sensor_config.json` and drives
  `/proc/oplusSensorFeature/*`, neither of which exists on the X6739 kernel
  (verified: no `/proc/oplusSensorFeature`, no `/proc/oplusCustom`).

The port's own `vendor/lib64/libhwm-oplus.so` *does* define all the
`ps_get_factory_cali_data` / `ps_start_factory_calibration` /
`sensor_control_*` entry points the service needs, so the calibration backend
for the X6739 exists; only the service front end and its AIDL backend are
missing.

## What is *not* covered

* The AIDL generated backend (`BnSensorFeature`, `ISensorFeatureDefault`) is
  produced by the `aidl` compiler from `aidl/`. It is not reproduced here.
* The per-sensor calibration getter bodies other than the two proximity ones
  are not decompiled.
* `libhwm-oplus.so` and `libjsoncpp` are not part of this tree.
* No part of this tree was flashed to a device or executed.
