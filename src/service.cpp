// hand-reconstructed
//
// service.cpp - the binder entry point of the OnePlus sensor feature service.
//
// Reconstruction of oos15_old/erofs/odm/bin/hw/vendor-oplus-hardware-oplusSensor-V1-service.
// The donor's own source path is embedded in the binary:
//   vendor/oplus/sensor/odm_share/eng_aidl/service.cpp
//
// main() in the donor:
//   - sets the binder thread pool to 0 threads
//   - constructs SensorFeature
//   - registers it as "vendor.oplus.hardware.oplusSensor.ISensorFeature/default"
//   - checks the registration status and aborts on failure
//   - joins the thread pool
//   - logs "service oplus sensor feature started!"

#ifdef SENSORFEATURE_HOST_BUILD
#include "android/log.h"
#include "shim.h"
#else
#include <android/binder_ibinder.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>
#include <android/binder_status.h>
#include <android/log.h>
#endif

#include "oplusSensor/SensorFeature.h"
#include "debug_log.h"

using aidl::vendor::oplus::hardware::oplusSensor::SensorFeature;

int main(int argc, char** argv) {
    ABinderProcess_setThreadPoolMaxThreadCount(0);

    auto service = ndk::SharedRefBase::make<SensorFeature>();

    const std::string instance = std::string(SensorFeature::descriptor) + "/default";
    const binder_status_t status = AServiceManager_addService(service->asBinder().get(), instance.c_str());
    if (status != STATUS_OK) {
        __android_log_print(ANDROID_LOG_FATAL, "vendor.oplus.hardware.oplusSensor-V1-service",
                            "Check failed: status == STATUS_OK");
        return 1;
    }

    ABinderProcess_joinThreadPool();

    if (rianixia_debug::debug_enabled()) {
        __android_log_print(ANDROID_LOG_INFO, "vendor.oplus.hardware.oplusSensor-V1-service",
                            "service oplus sensor feature started!");
    }
    return 0;
}
