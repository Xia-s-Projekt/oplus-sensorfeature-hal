// hand-reconstructed
//
// ISensorFeature.aidl for vendor.oplus.hardware.oplusSensor
//
// The shipped donor binary (oos15_old/erofs/odm/bin/hw/vendor-oplus-hardware-oplusSensor-V1-service,
// sha256 9ddd871e1397750740762be389f78b555fc02262cbe281c7759aa0447980d2c9) implements the AIDL
// interface vendor.oplus.hardware.oplusSensor.ISensorFeature/default.
//
// Method set and signatures are taken from the generated NDK proxy
// (vendor.oplus.hardware.oplusSensor-V1-ndk.so) and the generated HIDL stub
// (vendor.oplus.hardware.oplusSensor-V1.0-java.jar, jadx decompiled:
// Lvendor/oplus/hardware/oplusSensor/V1_0/ISensorFeature;).
//
// The HIDL stub types are: boolean calibrateSensor(int,int); String getSensorCalibrationData(int);
// String getSensorConfig(); float getSensorRawData(int); int saveCalibrationData(int,int,ArrayList<Byte>);
// boolean sensorRawDataEnableDisable(int,int); String sensorReadNodeFile(String,int);
// int sensorWriteNodeFile(String,String); int setPhoneMode(byte,byte).
//
// The AIDL form in the donor differs from the HIDL form in the trailing out-parameters:
// the C++ mangled names in the donor's own BpSensorFeature are
//   calibrateSensorEiiPb                 -> (int,int,bool*)
//   getSensorCalibrationDataEiPNSt3__112basic_string...  -> (int, std::string*)
//   getSensorConfigEPNSt3__112basic_string...            -> (std::string*)
//   getSensorRawDataEiPf                 -> (int, float*)
//   saveCalibrationDataEiiRKNSt3__16vectorIh...Pi -> (int,int,const std::vector<int>&,int*)
//   sensorRawDataEnableDisableEiiPb      -> (int,int,bool*)
//   sensorReadNodeFileERKNSt3__112basic_string...iPSB_ -> (const std::string&, const std::string&, int, bool*, std::string*)
//   sensorWriteNodeFileERKNSt3__112basic_string...SD_Pi -> (const std::string&, const std::string&, const std::string&, int*)
//   setPhoneModeEaaPi                    -> (byte,byte,int*)
//
// The AIDL declaration below therefore follows the C++ mangled names, which are the
// authoritative statement of the interface the donor service implements.

package vendor.oplus.hardware.oplusSensor;

/** @VintfStability added for OS16: the interface is declared in the device VINTF manifest. */
@VintfStability
interface ISensorFeature {
    // Dumps sensor state via the kernel sysrq/dmesg node.
    int setPhoneMode(byte type, byte on);

    // Runs the factory calibration of one sensor.
    boolean calibrateSensor(int sensorType, int mode);

    // Returns the parsed /odm/etc/sensor/sensor_config.json content.
    String getSensorConfig();

    // Returns one raw sample of a sensor.
    float getSensorRawData(int sensorType);

    // Persists calibration data of one sensor.
    int saveCalibrationData(int sensorType, int mode, in byte[] data);

    // Reads a sensor node file.
    String sensorReadNodeFile(String path, int index);

    // Writes a sensor node file.
    int sensorWriteNodeFile(String path, String name);

    // Returns the calibration data of one sensor as JSON.
    String getSensorCalibrationData(int sensorType);

    // Enables or disables the raw data stream of one sensor.
    boolean sensorRawDataEnableDisable(int sensorType, int enable);
}
