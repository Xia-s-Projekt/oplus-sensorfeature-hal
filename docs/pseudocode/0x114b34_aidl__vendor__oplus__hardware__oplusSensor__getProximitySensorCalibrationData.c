/* Ghidra decompilation of aidl::vendor::oplus::hardware::oplusSensor::getProximitySensorCalibrationData at 0x114b34 */
/* source: oos15_old/erofs/odm/bin/hw/vendor-oplus-hardware-oplusSensor-V1-service */


/* aidl::vendor::oplus::hardware::oplusSensor::getProximitySensorCalibrationData(char*) */

void aidl::vendor::oplus::hardware::oplusSensor::getProximitySensorCalibrationData(char *param_1)

{
  void *pvVar1;
  long lVar2;
  int iVar3;
  Value *pVVar4;
  string local_230 [16];
  void *local_220;
  Value local_218 [16];
  void *local_208;
  undefined8 local_1f0;
  undefined8 uStack_1e8;
  undefined8 uStack_1e0;
  undefined8 uStack_1d8;
  undefined8 local_1d0;
  undefined8 local_1c0;
  undefined8 uStack_1b8;
  undefined8 uStack_1b0;
  undefined8 uStack_1a8;
  undefined8 local_1a0;
  undefined8 uStack_198;
  undefined8 local_190;
  undefined8 local_188;
  undefined8 local_180;
  undefined8 uStack_178;
  undefined8 uStack_170;
  undefined8 uStack_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined8 uStack_150;
  undefined8 uStack_148;
  undefined8 local_140;
  undefined8 uStack_138;
  undefined8 uStack_130;
  undefined8 uStack_128;
  undefined8 local_120;
  undefined8 uStack_118;
  undefined8 uStack_110;
  undefined8 uStack_108;
  undefined8 local_100;
  undefined8 uStack_f8;
  undefined8 uStack_f0;
  undefined8 uStack_e8;
  undefined8 local_e0;
  undefined8 uStack_d8;
  undefined8 uStack_d0;
  undefined8 uStack_c8;
  undefined8 local_c0;
  undefined8 uStack_b8;
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  undefined8 local_a0;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  undefined8 local_80;
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined4 uStack_68;
  undefined4 local_64;
  undefined4 uStack_60;
  undefined8 uStack_5c;
  long local_48;
  
  lVar2 = tpidr_el0;
  local_48 = *(long *)(lVar2 + 0x28);
  uStack_5c = 0;
  uStack_60 = 0;
  uStack_78 = 0;
  local_80 = 0;
  uStack_68 = 0;
  local_64 = 0;
  uStack_70 = 0;
  uStack_98 = 0;
  local_a0 = 0;
  uStack_88 = 0;
  uStack_90 = 0;
  uStack_b8 = 0;
  local_c0 = 0;
  uStack_a8 = 0;
  uStack_b0 = 0;
  uStack_d8 = 0;
  local_e0 = 0;
  uStack_c8 = 0;
  uStack_d0 = 0;
  uStack_f8 = 0;
  local_100 = 0;
  uStack_e8 = 0;
  uStack_f0 = 0;
  uStack_118 = 0;
  local_120 = 0;
  uStack_108 = 0;
  uStack_110 = 0;
  uStack_138 = 0;
  local_140 = 0;
  uStack_128 = 0;
  uStack_130 = 0;
  uStack_158 = 0;
  local_160 = 0;
  uStack_148 = 0;
  uStack_150 = 0;
  uStack_178 = 0;
  local_180 = 0;
  uStack_168 = 0;
  uStack_170 = 0;
  uStack_198 = 0;
  local_1a0 = 0;
  local_188 = 0;
  local_190 = 0;
  uStack_1b8 = 0;
  local_1c0 = 0;
  uStack_1a8 = 0;
  uStack_1b0 = 0;
  iVar3 = ps_get_factory_cali_data(&local_1c0);
  if (iVar3 == 0) {
    local_1d0 = 0;
    uStack_1e8 = 0;
    local_1f0 = 0;
    uStack_1d8 = 0;
    uStack_1e0 = 0;
    Json::Value::Value((Value *)&local_1f0,0);
    std::to_string((int)local_190);
    Json::Value::Value(local_218,local_230);
    pVVar4 = (Value *)Json::Value::operator[]((Value *)&local_1f0,"ps0_offset");
    Json::Value::operator=(pVVar4,local_218);
    Json::Value::~Value(local_218);
    if (((byte)local_230[0] & 1) != 0) {
      operator_delete(local_220);
    }
    std::to_string(local_190._4_4_);
    Json::Value::Value(local_218,local_230);
    pVVar4 = (Value *)Json::Value::operator[]((Value *)&local_1f0,"ps0_value");
    Json::Value::operator=(pVVar4,local_218);
    Json::Value::~Value(local_218);
    if (((byte)local_230[0] & 1) != 0) {
      operator_delete(local_220);
    }
    std::to_string(local_188._4_4_);
    Json::Value::Value(local_218,local_230);
    pVVar4 = (Value *)Json::Value::operator[]((Value *)&local_1f0,"ps0_distance_value");
    Json::Value::operator=(pVVar4,local_218);
    Json::Value::~Value(local_218);
    if (((byte)local_230[0] & 1) != 0) {
      operator_delete(local_220);
    }
    std::to_string((int)local_188);
    Json::Value::Value(local_218,local_230);
    pVVar4 = (Value *)Json::Value::operator[]((Value *)&local_1f0,"ps0_distance_delta");
    Json::Value::operator=(pVVar4,local_218);
    Json::Value::~Value(local_218);
    if (((byte)local_230[0] & 1) != 0) {
      operator_delete(local_220);
    }
    std::to_string((int)local_180);
    Json::Value::Value(local_218,local_230);
    pVVar4 = (Value *)Json::Value::operator[]((Value *)&local_1f0,"ps0_offset_lp");
    Json::Value::operator=(pVVar4,local_218);
    Json::Value::~Value(local_218);
    if (((byte)local_230[0] & 1) != 0) {
      operator_delete(local_220);
    }
    std::to_string((int)uStack_178);
    Json::Value::Value(local_218,local_230);
    pVVar4 = (Value *)Json::Value::operator[]((Value *)&local_1f0,"ps0_distance_1cm_delta");
    Json::Value::operator=(pVVar4,local_218);
    Json::Value::~Value(local_218);
    if (((byte)local_230[0] & 1) != 0) {
      operator_delete(local_220);
    }
    std::to_string((int)local_180);
    Json::Value::Value(local_218,local_230);
    pVVar4 = (Value *)Json::Value::operator[]((Value *)&local_1f0,"ps1_offset");
    Json::Value::operator=(pVVar4,local_218);
    Json::Value::~Value(local_218);
    if (((byte)local_230[0] & 1) != 0) {
      operator_delete(local_220);
    }
    std::to_string(local_180._4_4_);
    Json::Value::Value(local_218,local_230);
    pVVar4 = (Value *)Json::Value::operator[]((Value *)&local_1f0,"ps1_value");
    Json::Value::operator=(pVVar4,local_218);
    Json::Value::~Value(local_218);
    if (((byte)local_230[0] & 1) != 0) {
      operator_delete(local_220);
    }
    std::to_string(uStack_178._4_4_);
    Json::Value::Value(local_218,local_230);
    pVVar4 = (Value *)Json::Value::operator[]((Value *)&local_1f0,"ps1_distance_value");
    Json::Value::operator=(pVVar4,local_218);
    Json::Value::~Value(local_218);
    if (((byte)local_230[0] & 1) != 0) {
      operator_delete(local_220);
    }
    std::to_string((int)uStack_178);
    Json::Value::Value(local_218,local_230);
    pVVar4 = (Value *)Json::Value::operator[]((Value *)&local_1f0,"ps1_distance_delta");
    Json::Value::operator=(pVVar4,local_218);
    Json::Value::~Value(local_218);
    if (((byte)local_230[0] & 1) != 0) {
      operator_delete(local_220);
    }
    Json::Value::toStyledString();
    pvVar1 = (void *)((ulong)local_218 | 1);
    if (((byte)local_218[0] & 1) != 0) {
      pvVar1 = local_208;
    }
    snprintf(param_1,0xffffffffffffffff,(char *)0x800,&DAT_0010631b,pvVar1);
    if (((byte)local_218[0] & 1) != 0) {
      operator_delete(local_208);
    }
    __android_log_print(3,"SensorFeature","%s return %s\n","getProximitySensorCalibrationData",
                        param_1);
    Json::Value::~Value((Value *)&local_1f0);
  }
  if (*(long *)(lVar2 + 0x28) == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  __stack_chk_fail(iVar3 == 0);
}


