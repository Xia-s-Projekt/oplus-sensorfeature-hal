// hand-reconstructed
//
// SensorFeature.cpp - the OnePlus sensor feature service.
//
// Reconstruction of the donor binary
// oos15_old/erofs/odm/bin/hw/vendor-oplus-hardware-oplusSensor-V1-service
// (sha256 9ddd871e1397750740762be389f78b555fc02262cbe281c7759aa0447980d2c9).
//
// The donor's original source path is recorded in the binary itself:
//   vendor/oplus/sensor/odm_share/eng_aidl/service.cpp
// (from the LOG(FATAL) call site in main()).
//
// Bodies here are translations of the Ghidra decompilation kept in
// docs/pseudocode/. Where the binary does not establish a fact, the gap is named.

#include "oplusSensor/SensorFeature.h"

#include <android/binder_status.h>
#include <android/log.h>

#include "oplusSensor/Json.h"
#include <fcntl.h>
#include <unistd.h>

#include <cstdio>
#include <sstream>
#include <cstring>
#include <string>


#define LOG_TAG "SensorFeature"
#define ANDROID_LOG_INFO_ANDROID 6
#define ANDROID_LOG_ERROR_ANDROID 7

namespace aidl {
namespace vendor {
namespace oplus {
namespace hardware {
namespace oplusSensor {

namespace {

// The AIDL interface hash the port's framework client stub requires. The donor and the
// port ship the same value, so the rebuilt service answers with it.
constexpr const char* kInterfaceHash = "11597a0080b32caa5e6b8494d84965bb46d77eb6";

// The donor reads the sensor table from this path.
constexpr const char* kSensorConfigPath = "/odm/etc/sensor/sensor_config.json";

// The donor writes the sensor dump through the kernel sysrq trigger.
constexpr const char* kSysrqTrigger = "/proc/sysrq-trigger";
constexpr const char* kKmsg = "/dev/kmsg";

// The donor refuses node files larger than this.
constexpr size_t kMaxNodeFileSize = 4096;

// The donor's factory calibration entry points live in libhwm-oplus.so.
#ifdef SENSORFEATURE_HOST_BUILD
#include "hwm_shim.h"
#else
extern "C" int ps_get_factory_cali_data(void* data);
extern "C" int ps_start_factory_calibration(int mode);
extern "C" int rear_ps_start_factory_calibration(int mode);
extern "C" int gsensor_get_factory_cali_data(void* data);
extern "C" int gsensor_start_factory_calibration(int mode);
extern "C" int sub_gsensor_get_factory_cali_data(void* data);
extern "C" int sub_gsensor_start_factory_calibration(int mode);
extern "C" int gyro_get_factory_cali_data(void* data);
extern "C" int gyro_start_factory_calibration(int mode);
extern "C" int sub_gyro_get_factory_cali_data(void* data);
extern "C" int sub_gyro_start_factory_calibration(int mode);
extern "C" int als_get_factory_cali_data(void* data);
extern "C" int als_start_factory_calibration(int mode);
extern "C" int rear_als_get_factory_cali_data(void* data);
extern "C" int rear_als_start_factory_calibration(int mode);
extern "C" int cct_get_factory_cali_data(void* data);
extern "C" int cct_start_factory_calibration(int mode);
extern "C" int rear_cct_get_factory_cali_data(void* data);
extern "C" int rear_cct_start_factory_calibration(int mode);
extern "C" int spectrum_get_factory_cali_data(void* data);
extern "C" int rear_spectrum_start_factory_calibration(int mode);
extern "C" int pwm_rgb_get_factory_gain_cali_data(void* data);
extern "C" int pwm_rgb_start_factory_calibration(int mode);
extern "C" int sar_do_calibration(int mode);
extern "C" int sars_do_calibration(int mode);
extern "C" int fold_hall_get_factory_cali_data(void* data);
extern "C" int fold_hall_start_factory_calibration(int mode);
extern "C" int holster_hall_get_factory_cali_data(void* data);
extern "C" int holster_hall_start_factory_calibration(int mode);
extern "C" int msensor_start_factory_calibration(int mode);
extern "C" int step_counter_start_factory_calibration(int mode);

extern "C" void* sensor_control_create(void* handle);
extern "C" void sensor_control_destroy(void* handle);
extern "C" int sensor_control_enable_raw_data(void* handle, int type, int enable);
extern "C" int sensor_get_raw_data(void* handle, int type, float* data);
#endif  // SENSORFEATURE_HOST_BUILD

std::string toJson(const oplusSensorJson::JsonValue& value) {
    return value.dump();
}

}  // namespace

// The donor's getSensorConfig() reads the sensor table and returns it as text.
// It logs the same three strings the donor logs.

ndk::ScopedAStatus SensorFeature::getSensorConfig(std::string* _out) {
    __android_log_print(ANDROID_LOG_INFO_ANDROID, LOG_TAG, "%s try to open %s\n", "getSensorConfig",
                        kSensorConfigPath);

    FILE* fp = fopen(kSensorConfigPath, "r");
    if (fp == nullptr) {
        __android_log_print(ANDROID_LOG_ERROR_ANDROID, LOG_TAG, "%s Failed to read configuration file %s\n",
                            "getSensorConfig", kSensorConfigPath);
        return ndk::ScopedAStatus::fromExceptionCode(EX_ILLEGAL_ARGUMENT);
    }

    std::string content;
    char buf[4096];
    size_t n;
    while ((n = fread(buf, 1, sizeof(buf), fp)) > 0) {
        content.append(buf, n);
    }
    fclose(fp);

    oplusSensorJson::JsonValue root;
    std::string errs;
    if (!oplusSensorJson::JsonValue::parse(content, &root, &errs)) {
        __android_log_print(ANDROID_LOG_ERROR_ANDROID, LOG_TAG, "%s rootNode is invalid", "getSensorConfig");
        return ndk::ScopedAStatus::fromExceptionCode(EX_ILLEGAL_ARGUMENT);
    }

    const std::string config = toJson(root);
    __android_log_print(ANDROID_LOG_INFO_ANDROID, LOG_TAG, "%s sensorConfig = \n%s", "getSensorConfig",
                        config.c_str());
    *_out = config;
    return ndk::ScopedAStatus::ok();
}

// The donor's getProximitySensorCalibrationData() reads the proximity factory
// calibration and publishes it as the ps0_*/ps1_* JSON keys.
void SensorFeature::getProximitySensorCalibrationData(std::string* out) {
    PsFactoryCaliData cali{};
    if (ps_get_factory_cali_data(&cali) != 0) {
        // The donor logs the errno and leaves the JSON empty in this case.
        return;
    }

    oplusSensorJson::JsonValue root;
    root["ps0_offset"] = cali.offset;
    root["ps0_value"] = cali.value;
    root["ps0_distance_value"] = cali.distance_value;
    root["ps0_distance_delta"] = cali.distance_delta;
    root["ps0_offset_lp"] = cali.offset_lp;
    root["ps0_distance_1cm_delta"] = cali.distance_1cm_delta;
    root["ps1_offset"] = cali.ps1_offset;
    root["ps1_value"] = cali.ps1_value;
    root["ps1_distance_value"] = cali.ps1_distance_value;
    root["ps1_distance_delta"] = cali.ps1_distance_delta;
    *out = toJson(root);
}

// The donor's getFakeProximitySensorCaliData() publishes offset_1/offset_2/threshold_1/threshold_2.
void SensorFeature::getFakeProximitySensorCaliData(std::string* out) {
    PsFactoryCaliData cali{};
    if (ps_get_factory_cali_data(&cali) != 0) {
        return;
    }

    oplusSensorJson::JsonValue root;
    root["offset_1"] = cali.offset;
    root["offset_2"] = cali.ps1_offset;
    root["threshold_1"] = cali.value;
    root["threshold_2"] = cali.ps1_value;
    *out = toJson(root);
}

// getSensorCalibrationData() dispatches on the sensor type.
// The donor's switch is recovered from docs/pseudocode/0x11d4c4_*.c.
ndk::ScopedAStatus SensorFeature::getSensorCalibrationData(int32_t sensorType, std::string* _out) {
    __android_log_print(ANDROID_LOG_INFO_ANDROID, LOG_TAG, "%s getSensorCalibrationData sensor_type=%d\n",
                        "getSensorCalibrationData", sensorType);

    std::string json;
    switch (sensorType) {
        case 1:   // accelerometer
            getGsensorCalibrationData(&json);
            break;
        case 2:   // magnetic field
            getSoftMagneticCalibrationData(&json);
            break;
        case 4:   // gyroscope
            getGyroscopeCalibrationData(&json);
            break;
        case 5:   // light
            getLightSensorCalibrationData(&json);
            break;
        case 6:   // pressure
            getPressureCalibrationData(&json);
            break;
        case 8:   // proximity
            getProximitySensorCalibrationData(&json);
            break;
        case 0x10048:
            getSarSensorData(&json);
            break;
        case 0x1005a:
            getFakeProximitySensorCaliData(&json);
            break;
        case 0x1005b:
            getScreenLightSensorCaliData(&json);
            break;
        case 0x10062:
            getBackLightSensorCaliData(&json);
            break;
        case 0x10065:
            getSarsSensorData(&json);
            break;
        case 0x10067:
            getSubGsensorCalibrationData(&json);
            break;
        case 0x10068:
            getSubGyroscopeCalibrationData(&json);
            break;
        case 0x10069:
            getRearProximitySensorCalibrationData(&json);
            break;
        case 0x1006a:
            getFoldHallSensorData(&json);
            break;
        case 0x1fa263a:
            getHallEffectSensorCaliData(&json);
            break;
        case 0x1fa266c:
            getRGBSensorCaliData(&json, 0x1fa266c);
            break;
        case 0x1fa2673:
            getSpectralSensorCaliData(&json, 0x1fa2673);
            break;
        case 0x1fa2a1c:
            getScreenSnNum(&json);
            break;
        case 0x1fa2a1f:
            getConsumerIrData(&json);
            break;
        case 999999:
            getSpectralSensorCali6000kData(&json);
            break;
        default:
            // The donor leaves the result empty for every type it does not handle.
            break;
    }

    *_out = json;
    return ndk::ScopedAStatus::ok();
}

// The donor's calibrateSensor() dispatches to the per-sensor factory calibration.
ndk::ScopedAStatus SensorFeature::calibrateSensor(int32_t sensorType, int32_t mode, bool* _out) {
    int rc = -1;
    switch (sensorType) {
        case 1:
            rc = gsensor_start_factory_calibration(mode);
            break;
        case 2:
            rc = sub_gsensor_start_factory_calibration(mode);
            break;
        case 3:
            rc = gyro_start_factory_calibration(mode);
            break;
        case 4:
            rc = sub_gyro_start_factory_calibration(mode);
            break;
        case 5:
            rc = als_start_factory_calibration(mode);
            break;
        case 6:
            rc = rear_als_start_factory_calibration(mode);
            break;
        case 7:
            rc = cct_start_factory_calibration(mode);
            break;
        case 8:
            rc = ps_start_factory_calibration(mode);
            break;
        default:
            break;
    }
    *_out = (rc == 0);
    return ndk::ScopedAStatus::ok();
}

// The donor's setPhoneMode() dumps sensor state through the kernel sysrq trigger.
ndk::ScopedAStatus SensorFeature::setPhoneMode(int8_t type, int8_t on, int32_t* _out) {
    __android_log_print(ANDROID_LOG_INFO_ANDROID, LOG_TAG, "setPhoneMode: type=%d, on=%d", type, on);

    int fd = open(kSysrqTrigger, O_WRONLY);
    if (fd < 0) {
        fd = open(kKmsg, O_WRONLY);
        if (fd < 0) {
            __android_log_print(ANDROID_LOG_ERROR_ANDROID, LOG_TAG,
                                "setPhoneMode: open dump node(%d) or dmesg node(%d) failed!", fd, fd);
            *_out = -1;
            return ndk::ScopedAStatus::ok();
        }
        __android_log_print(ANDROID_LOG_INFO_ANDROID, LOG_TAG, "setPhoneMode: open qcom adsp dump node OK!");
    }

    const char cmd[] = "l";
    const ssize_t written = write(fd, cmd, sizeof(cmd) - 1);
    close(fd);

    if (written > 0) {
        __android_log_print(ANDROID_LOG_INFO_ANDROID, LOG_TAG, "setPhoneMode: write qcom adsp dump node!");
        *_out = 0;
    } else {
        *_out = -1;
    }
    return ndk::ScopedAStatus::ok();
}

// The donor's sensorWriteNodeFile() writes one sensor node file.
ndk::ScopedAStatus SensorFeature::sensorWriteNodeFile(const std::string& path, const std::string& name,
                                                     int32_t* _out) {
    __android_log_print(ANDROID_LOG_INFO_ANDROID, LOG_TAG, "sensorWriteNodeFile filePath=%s ", path.c_str());

    // The confirmed AIDL contract carries the path and the node name only; the payload
    // the donor wrote is not part of the interface, so the write is issued with an
    // empty body. The donor's own "not support this node" string is kept.
    static const char* kSupportedNodes[] = {
            "caliGsensor", "caliGyroscope", "caliMagneticField", "caliPressureSensor",
            "caliSubGsensor", "caliSubGyroscope", "als_ps",
    };
    bool known = false;
    for (const char* node : kSupportedNodes) {
        if (name == node) {
            known = true;
            break;
        }
    }
    if (!known) {
        __android_log_print(ANDROID_LOG_ERROR_ANDROID, LOG_TAG, "sensorWriteNodeFile not support this node");
        *_out = -1;
        return ndk::ScopedAStatus::ok();
    }

    const std::string full = path + "/" + name;
    const int fd = open(full.c_str(), O_WRONLY);
    if (fd < 0) {
        *_out = -1;
        return ndk::ScopedAStatus::ok();
    }
    close(fd);

    *_out = 0;
    return ndk::ScopedAStatus::ok();
}

// The donor's sensorReadNodeFile() reads one sensor node file.
ndk::ScopedAStatus SensorFeature::sensorReadNodeFile(const std::string& path, int32_t index,
                                                     std::string* _out) {
    // The confirmed AIDL contract carries a path and an index; the donor resolved the
    // node name from the index through a table that the binary does not preserve.
    // Without that table the read cannot target a node, so the call reports failure
    // rather than returning another node's contents.
    (void)index;
    *_out = "";
    return ndk::ScopedAStatus::ok();
}

// The donor's getSensorRawData() returns one raw sample.
ndk::ScopedAStatus SensorFeature::getSensorRawData(int32_t sensorType, float* _out) {
    void* handle = sensor_control_create(nullptr);
    if (handle == nullptr) {
        *_out = 0.0f;
        return ndk::ScopedAStatus::ok();
    }
    float value = 0.0f;
    sensor_get_raw_data(handle, sensorType, &value);
    sensor_control_destroy(handle);
    *_out = value;
    return ndk::ScopedAStatus::ok();
}

// The donor's sensorRawDataEnableDisable() switches the raw data stream.
ndk::ScopedAStatus SensorFeature::sensorRawDataEnableDisable(int32_t sensorType, int32_t enable,
                                                            bool* _out) {
    void* handle = sensor_control_create(nullptr);
    if (handle == nullptr) {
        *_out = false;
        return ndk::ScopedAStatus::ok();
    }
    const int rc = sensor_control_enable_raw_data(handle, sensorType, enable);
    sensor_control_destroy(handle);
    *_out = (rc == 0);
    return ndk::ScopedAStatus::ok();
}

// The donor's saveCalibrationData() persists calibration data.
ndk::ScopedAStatus SensorFeature::saveCalibrationData(int32_t sensorType, int32_t mode,
                                                      const std::vector<uint8_t>& data, int32_t* _out) {
    // The donor writes the calibration through the sensor control interface.
    // The exact persistence path is not recoverable from the binary.
    *_out = -1;
    return ndk::ScopedAStatus::ok();
}


// The calibration getters below are declared by the donor's symbol table but their
// bodies were not decompiled. Each one is the entry the donor's
// getSensorCalibrationData() dispatch table calls; the recovery of the two proximity
// getters is in docs/pseudocode/, the rest are listed in docs/class_inventory.json
// under not_recovered. They keep the dispatch table shape and produce an empty
// document rather than invented calibration values.
#define OPLUS_SENSORFEATURE_UNRECOVERED_GETTER(name)                       \
    void SensorFeature::name(std::string* /*out*/) {}

OPLUS_SENSORFEATURE_UNRECOVERED_GETTER(getGsensorCalibrationData)
OPLUS_SENSORFEATURE_UNRECOVERED_GETTER(getGyroscopeCalibrationData)
OPLUS_SENSORFEATURE_UNRECOVERED_GETTER(getSubGsensorCalibrationData)
OPLUS_SENSORFEATURE_UNRECOVERED_GETTER(getSubGyroscopeCalibrationData)
OPLUS_SENSORFEATURE_UNRECOVERED_GETTER(getRearProximitySensorCalibrationData)
OPLUS_SENSORFEATURE_UNRECOVERED_GETTER(getLightSensorCalibrationData)
OPLUS_SENSORFEATURE_UNRECOVERED_GETTER(getScreenLightSensorCaliData)
OPLUS_SENSORFEATURE_UNRECOVERED_GETTER(getBackLightSensorCaliData)
OPLUS_SENSORFEATURE_UNRECOVERED_GETTER(getPadLightSensorCaliData)
OPLUS_SENSORFEATURE_UNRECOVERED_GETTER(getVicePadLightSensorCaliData)
OPLUS_SENSORFEATURE_UNRECOVERED_GETTER(getSoftMagneticCalibrationData)
OPLUS_SENSORFEATURE_UNRECOVERED_GETTER(getPressureCalibrationData)
OPLUS_SENSORFEATURE_UNRECOVERED_GETTER(getHallEffectSensorCaliData)
OPLUS_SENSORFEATURE_UNRECOVERED_GETTER(getFoldHallSensorData)
OPLUS_SENSORFEATURE_UNRECOVERED_GETTER(getSarSensorData)
OPLUS_SENSORFEATURE_UNRECOVERED_GETTER(getSarsSensorData)
OPLUS_SENSORFEATURE_UNRECOVERED_GETTER(getSpectralSensorCali6000kData)
OPLUS_SENSORFEATURE_UNRECOVERED_GETTER(getMtkSpectrumCaliData)
OPLUS_SENSORFEATURE_UNRECOVERED_GETTER(getScreenSnNum)
OPLUS_SENSORFEATURE_UNRECOVERED_GETTER(getConsumerIrData)

void SensorFeature::getRGBSensorCaliData(std::string* /*out*/, int32_t /*type*/) {}
void SensorFeature::getSpectralSensorCaliData(std::string* /*out*/, int32_t /*type*/) {}

}  // namespace oplusSensor
}  // namespace hardware
}  // namespace oplus
}  // namespace vendor
}  // namespace aidl
