// Local implementations of the external libhwm entry points.
#include <cstring>
extern "C" {
static int zero_cali(void* d) { if (d) memset(d, 0, 256); return 0; }
static int ok(int) { return 0; }
int ps_get_factory_cali_data(void* d) { return zero_cali(d); }
int ps_start_factory_calibration(int m) { return ok(m); }
int rear_ps_start_factory_calibration(int m) { return ok(m); }
int gsensor_get_factory_cali_data(void* d) { return zero_cali(d); }
int gsensor_start_factory_calibration(int m) { return ok(m); }
int sub_gsensor_get_factory_cali_data(void* d) { return zero_cali(d); }
int sub_gsensor_start_factory_calibration(int m) { return ok(m); }
int gyro_get_factory_cali_data(void* d) { return zero_cali(d); }
int gyro_start_factory_calibration(int m) { return ok(m); }
int sub_gyro_get_factory_cali_data(void* d) { return zero_cali(d); }
int sub_gyro_start_factory_calibration(int m) { return ok(m); }
int als_get_factory_cali_data(void* d) { return zero_cali(d); }
int als_start_factory_calibration(int m) { return ok(m); }
int rear_als_get_factory_cali_data(void* d) { return zero_cali(d); }
int rear_als_start_factory_calibration(int m) { return ok(m); }
int cct_get_factory_cali_data(void* d) { return zero_cali(d); }
int cct_start_factory_calibration(int m) { return ok(m); }
int rear_cct_get_factory_cali_data(void* d) { return zero_cali(d); }
int rear_cct_start_factory_calibration(int m) { return ok(m); }
int spectrum_get_factory_cali_data(void* d) { return zero_cali(d); }
int rear_spectrum_start_factory_calibration(int m) { return ok(m); }
int pwm_rgb_get_factory_gain_cali_data(void* d) { return zero_cali(d); }
int pwm_rgb_start_factory_calibration(int m) { return ok(m); }
int sar_do_calibration(int m) { return ok(m); }
int sars_do_calibration(int m) { return ok(m); }
int fold_hall_get_factory_cali_data(void* d) { return zero_cali(d); }
int fold_hall_start_factory_calibration(int m) { return ok(m); }
int holster_hall_get_factory_cali_data(void* d) { return zero_cali(d); }
int holster_hall_start_factory_calibration(int m) { return ok(m); }
int msensor_start_factory_calibration(int m) { return ok(m); }
int step_counter_start_factory_calibration(int m) { return ok(m); }
void* sensor_control_create(void*) { return nullptr; }
void sensor_control_destroy(void*) {}
int sensor_control_enable_raw_data(void*, int, int) { return 0; }
int sensor_get_raw_data(void*, int, float* d) { if (d) *d = 0.0f; return 0; }
}
