// hand-reconstructed
#ifndef OPLUS_SENSORFEATURE_SENSORFEATURE_H
#define OPLUS_SENSORFEATURE_SENSORFEATURE_H

#include <cstdint>
#include <string>
#include <vector>

#include <aidl/vendor/oplus/hardware/oplusSensor/BnSensorFeature.h>
#include <aidl/vendor/oplus/hardware/oplusSensor/ISensorFeature.h>

namespace aidl {
namespace vendor {
namespace oplus {
namespace hardware {
namespace oplusSensor {

// Sensor type identifiers the donor service dispatches on.
//
// The donor's getSensorCalibrationData() switches on the sensor type value and calls a
// per-sensor getter. The values recovered from the decompilation are the AOSP sensor
// type numbers (1 accelerometer, 2 magnetic field, 4 gyroscope, 5 light, 6 pressure,
// 8 proximity) plus the OnePlus vendor range 0x1fa26xx and the 0x1004x range used
// by the donor's own sensor_config.json.
//
// include/oplusSensor/SensorTypes.h holds the enumerated values.
enum SensorType : int32_t {
    SENSOR_TYPE_ACCELEROMETER = 1,
    SENSOR_TYPE_MAGNETIC_FIELD = 2,
    SENSOR_TYPE_GYROSCOPE = 4,
    SENSOR_TYPE_LIGHT = 5,
    SENSOR_TYPE_PRESSURE = 6,
    SENSOR_TYPE_PROXIMITY = 8,
};

// The calibration record the donor's per-sensor getters fill in.
//
// getProximitySensorCalibrationData() writes the ps0_*/ps1_* keys and
// getFakeProximitySensorCaliData() writes offset_1/offset_2/threshold_1/threshold_2.
struct ProximityCalibration {
    int32_t ps0_offset = 0;
    int32_t ps0_value = 0;
    int32_t ps0_distance_value = 0;
    int32_t ps0_distance_delta = 0;
    int32_t ps0_offset_lp = 0;
    int32_t ps0_distance_1cm_delta = 0;
    int32_t ps1_offset = 0;
    int32_t ps1_value = 0;
    int32_t ps1_distance_value = 0;
    int32_t ps1_distance_delta = 0;
    int32_t offset_1 = 0;
    int32_t offset_2 = 0;
    int32_t threshold_1 = 0;
    int32_t threshold_2 = 0;
};

// The donor reads the factory calibration of the two proximity sensors from
// libhwm-oplus.so through ps_get_factory_cali_data().
struct PsFactoryCaliData {
    int32_t offset = 0;
    int32_t value = 0;
    int32_t distance_value = 0;
    int32_t distance_delta = 0;
    int32_t offset_lp = 0;
    int32_t distance_1cm_delta = 0;
    int32_t ps1_offset = 0;
    int32_t ps1_value = 0;
    int32_t ps1_distance_value = 0;
    int32_t ps1_distance_delta = 0;
};

class SensorFeature : public BnSensorFeature {
public:
    SensorFeature() = default;
    ~SensorFeature() override = default;

    ndk::ScopedAStatus setPhoneMode(int8_t type, int8_t on, int32_t* _out) override;
    ndk::ScopedAStatus calibrateSensor(int32_t sensorType, int32_t mode, bool* _out) override;
    ndk::ScopedAStatus getSensorConfig(std::string* _out) override;
    ndk::ScopedAStatus getSensorRawData(int32_t sensorType, float* _out) override;
    ndk::ScopedAStatus saveCalibrationData(int32_t sensorType, int32_t mode,
                                         const std::vector<uint8_t>& data, int32_t* _out) override;
    ndk::ScopedAStatus sensorReadNodeFile(const std::string& path, int32_t index,
                                          std::string* _out) override;
    ndk::ScopedAStatus sensorWriteNodeFile(const std::string& path, const std::string& name,
                                          int32_t* _out) override;
    ndk::ScopedAStatus getSensorCalibrationData(int32_t sensorType, std::string* _out) override;
    ndk::ScopedAStatus sensorRawDataEnableDisable(int32_t sensorType, int32_t enable,
                                                 bool* _out) override;

private:
    // The per-sensor calibration getters the donor calls. Each fills the JSON buffer
    // that getSensorCalibrationData() returns.
    void getProximitySensorCalibrationData(std::string* out);
    void getFakeProximitySensorCaliData(std::string* out);
    void getGsensorCalibrationData(std::string* out);
    void getGyroscopeCalibrationData(std::string* out);
    void getSubGsensorCalibrationData(std::string* out);
    void getSubGyroscopeCalibrationData(std::string* out);
    void getRearProximitySensorCalibrationData(std::string* out);
    void getLightSensorCalibrationData(std::string* out);
    void getScreenLightSensorCaliData(std::string* out);
    void getBackLightSensorCaliData(std::string* out);
    void getPadLightSensorCaliData(std::string* out);
    void getVicePadLightSensorCaliData(std::string* out);
    void getSoftMagneticCalibrationData(std::string* out);
    void getPressureCalibrationData(std::string* out);
    void getHallEffectSensorCaliData(std::string* out);
    void getFoldHallSensorData(std::string* out);
    void getSarSensorData(std::string* out);
    void getSarsSensorData(std::string* out);
    void getRGBSensorCaliData(std::string* out, int32_t type);
    void getSpectralSensorCaliData(std::string* out, int32_t type);
    void getSpectralSensorCali6000kData(std::string* out);
    void getMtkSpectrumCaliData(std::string* out);
    void getScreenSnNum(std::string* out);
    void getConsumerIrData(std::string* out);
};

}  // namespace oplusSensor
}  // namespace hardware
}  // namespace oplus
}  // namespace vendor
}  // namespace aidl

#endif  // OPLUS_SENSORFEATURE_SENSORFEATURE_H
