/* Ghidra decompilation of main at 0x12030c */
/* source: oos15_old/erofs/odm/bin/hw/vendor-oplus-hardware-oplusSensor-V1-service */


undefined8 main(void)

{
  void *pvVar1;
  long lVar2;
  ulong uVar3;
  long lVar4;
  int iVar5;
  SensorFeature *this;
  ulong *puVar6;
  ostream *poVar7;
  ulong local_98 [2];
  void *local_88;
  ulong local_80;
  ulong uStack_78;
  void *local_70;
  ulong local_60;
  ulong uStack_58;
  void *local_50;
  long *local_48;
  long *local_40;
  long local_38;
  
  lVar2 = tpidr_el0;
  local_38 = *(long *)(lVar2 + 0x28);
  ABinderProcess_setThreadPoolMaxThreadCount(0);
  local_48 = (long *)0x0;
  local_40 = (long *)0x0;
  this = malloc(0x58);
  aidl::vendor::oplus::hardware::oplusSensor::SensorFeature::SensorFeature(this);
  ndk::SharedRefBase::ref<aidl::vendor::oplus::hardware::oplusSensor::SensorFeature>();
  local_60 = 0;
  uStack_58 = 0;
  local_50 = (void *)0x0;
  local_98[0] = 0;
  local_98[1] = 0;
  local_88 = (void *)0x0;
  puVar6 = (ulong *)std::string::append((char *)local_98);
  uStack_78 = puVar6[1];
  local_80 = *puVar6;
  local_70 = (void *)puVar6[2];
  puVar6[1] = 0;
  puVar6[2] = 0;
  *puVar6 = 0;
  puVar6 = (ulong *)std::string::append((char *)&local_80);
  local_50 = (void *)puVar6[2];
  uStack_58 = puVar6[1];
  local_60 = *puVar6;
  puVar6[1] = 0;
  puVar6[2] = 0;
  *puVar6 = 0;
  if ((local_80 & 1) != 0) {
    operator_delete(local_70);
  }
  if ((local_98[0] & 1) != 0) {
    operator_delete(local_88);
  }
  (**(code **)(*local_48 + 0x10))(&local_80);
  pvVar1 = (void *)((ulong)&local_60 | 1);
  if ((local_60 & 1) != 0) {
    pvVar1 = local_50;
  }
  iVar5 = AServiceManager_addService(local_80,pvVar1);
  uVar3 = local_80;
  if (local_80 != 0) {
    AIBinder_decStrong(local_80);
  }
  if (uVar3 == local_80) {
    if (iVar5 != 0) {
      android::base::LogMessage::LogMessage
                ((LogMessage *)&local_80,"vendor/oplus/sensor/odm_share/eng_aidl/service.cpp",0x23,6
                 ,"vendor.oplus.hardware.oplusSensor-V1-service",0xffffffff);
      poVar7 = (ostream *)android::base::LogMessage::stream();
      poVar7 = std::__put_character_sequence<char,std::char_traits<char>>
                         (poVar7,"Check failed: status == STATUS_OK",0x21);
      std::__put_character_sequence<char,std::char_traits<char>>(poVar7," ",1);
      android::base::LogMessage::~LogMessage((LogMessage *)&local_80);
    }
    ABinderProcess_joinThreadPool();
    __android_log_print(6,"vendor.oplus.hardware.oplusSensor-V1-service",
                        "service oplus sensor feature started!");
    if ((local_60 & 1) != 0) {
      operator_delete(local_50);
    }
    if (local_40 != (long *)0x0) {
      LOAcquire();
      lVar4 = local_40[1];
      local_40[1] = lVar4 + -1;
      LORelease();
      if (lVar4 == 0) {
        (**(code **)(*local_40 + 0x10))(local_40);
        std::__shared_weak_count::__release_weak();
      }
    }
    if (*(long *)(lVar2 + 0x28) == local_38) {
      return 0;
    }
  }
  else {
    __assert("frameworks/native/libs/binder/ndk/include_cpp/android/binder_auto_utils.h",
             (char *)0x5d,0x1081ff);
  }
                    /* WARNING: Subroutine does not return */
  __stack_chk_fail();
}


