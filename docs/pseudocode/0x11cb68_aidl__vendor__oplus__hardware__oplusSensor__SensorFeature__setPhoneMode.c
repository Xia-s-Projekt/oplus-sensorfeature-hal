/* Ghidra decompilation of aidl::vendor::oplus::hardware::oplusSensor::SensorFeature::setPhoneMode at 0x11cb68 */
/* source: oos15_old/erofs/odm/bin/hw/vendor-oplus-hardware-oplusSensor-V1-service */


/* aidl::vendor::oplus::hardware::oplusSensor::SensorFeature::setPhoneMode(signed char, signed char,
   int*) */

void aidl::vendor::oplus::hardware::oplusSensor::SensorFeature::setPhoneMode
               (undefined8 *param_1,undefined8 param_2,char param_3,char param_4,undefined4 *param_5
               )

{
  long lVar1;
  uint __fd;
  uint __fd_00;
  undefined8 uVar2;
  undefined1 local_94 [4];
  char local_90 [48];
  undefined2 local_60;
  long local_58;
  
  lVar1 = tpidr_el0;
  local_58 = *(long *)(lVar1 + 0x28);
  builtin_strncpy(local_90,"oplus_sensor triggered dump by setPhoneMode aidl",0x30);
  local_94[0] = 99;
  local_60 = 0x2e;
  __fd = __open_2("/proc/sysrq-trigger",1);
  __fd_00 = __open_2("/dev/kmsg",1);
  if ((int)(__fd_00 | __fd) < 0) {
    __android_log_print(3,"SensorFeature",
                        "setPhoneMode: open dump node(%d) or dmesg node(%d) failed!",__fd,__fd_00);
  }
  else {
    __android_log_print(3,"SensorFeature","setPhoneMode: open qcom adsp dump node OK!");
    if ((param_3 == '\x01') && (param_4 == '\x01')) {
      __android_log_print(3,"SensorFeature","setPhoneMode: write qcom adsp dump node!");
      write(__fd_00,local_90,0x32);
      write(__fd,local_94,1);
    }
  }
  if (-1 < (int)__fd) {
    close(__fd);
  }
  if (-1 < (int)__fd_00) {
    close(__fd_00);
  }
  __android_log_print(3,"SensorFeature","setPhoneMode: type=%d, on=%d",(int)param_3,(int)param_4);
  *param_5 = 0;
  uVar2 = AStatus_newOk();
  *param_1 = uVar2;
  if (*(long *)(lVar1 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


