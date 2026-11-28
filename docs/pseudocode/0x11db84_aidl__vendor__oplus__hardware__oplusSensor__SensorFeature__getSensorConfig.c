/* Ghidra decompilation of aidl::vendor::oplus::hardware::oplusSensor::SensorFeature::getSensorConfig at 0x11db84 */
/* source: oos15_old/erofs/odm/bin/hw/vendor-oplus-hardware-oplusSensor-V1-service */


/* aidl::vendor::oplus::hardware::oplusSensor::SensorFeature::getSensorConfig(std::string*) */

void aidl::vendor::oplus::hardware::oplusSensor::SensorFeature::getSensorConfig(string *param_1)

{
  void *pvVar1;
  long lVar2;
  undefined8 *puVar3;
  uint uVar4;
  ulong uVar5;
  undefined8 uVar6;
  char *in_x1;
  undefined8 *in_x8;
  long lVar7;
  undefined8 *puVar8;
  undefined8 *puVar9;
  byte local_2a8 [16];
  void *local_298;
  void *local_290;
  undefined8 *puStack_288;
  undefined8 *local_280;
  undefined8 uStack_278;
  undefined8 local_270;
  undefined8 local_268;
  void *local_260;
  undefined8 *puStack_258;
  undefined8 *local_250;
  undefined8 uStack_248;
  undefined8 local_240;
  undefined8 uStack_238;
  ulong local_230;
  undefined8 uStack_228;
  void *local_220;
  undefined8 uStack_218;
  undefined8 local_210;
  undefined8 uStack_208;
  undefined8 uStack_200;
  undefined8 uStack_1f8;
  ulong local_1f0;
  undefined8 uStack_1e8;
  void *local_1e0;
  undefined8 uStack_1d8;
  undefined8 local_1d0;
  undefined8 uStack_1c8;
  undefined8 uStack_1c0;
  undefined8 uStack_1b8;
  undefined8 local_1b0;
  undefined **local_1a8;
  undefined8 uStack_1a0;
  undefined8 local_198;
  undefined8 uStack_190;
  undefined8 local_188;
  undefined8 uStack_180;
  undefined8 local_178;
  undefined8 uStack_170;
  undefined8 local_168;
  undefined8 uStack_160;
  undefined8 local_158;
  undefined8 uStack_150;
  undefined8 local_148;
  undefined8 uStack_140;
  undefined8 local_138;
  undefined8 uStack_130;
  undefined8 local_128;
  FILE *pFStack_120;
  undefined8 local_118;
  undefined8 uStack_110;
  undefined8 local_108;
  undefined8 uStack_100;
  undefined8 local_f8;
  undefined **ppuStack_f0;
  undefined8 local_e8;
  undefined8 uStack_e0;
  undefined8 local_d8;
  undefined8 uStack_d0;
  undefined8 local_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  undefined8 uStack_b0;
  undefined8 local_a8;
  undefined8 uStack_a0;
  undefined8 local_98;
  undefined8 uStack_90;
  undefined8 local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  undefined8 uStack_70;
  undefined8 local_68;
  undefined8 uStack_60;
  long local_58;
  
  lVar2 = tpidr_el0;
  local_58 = *(long *)(lVar2 + 0x28);
  local_1b0 = 0;
  uStack_1c8 = 0;
  local_1d0 = 0;
  uStack_1b8 = 0;
  uStack_1c0 = 0;
  Json::Value::Value((Value *)&local_1d0,0);
  uStack_1e8 = 0;
  local_1f0 = 0;
  uStack_1d8 = 0;
  local_1e0 = (void *)0x0;
  uStack_208 = 0;
  local_210 = 0;
  uStack_1f8 = 0;
  uStack_200 = 0;
  uStack_218 = 0;
  local_220 = (void *)0x0;
  uStack_238 = 0;
  local_240 = 0;
  uStack_228 = 0;
  local_230 = 0;
  puStack_258 = (undefined8 *)0x0;
  local_260 = (void *)0x0;
  uStack_248 = 0;
  local_250 = (undefined8 *)0x0;
  uStack_278 = 0;
  local_280 = (undefined8 *)0x0;
  local_268 = 0;
  local_270 = 0;
  puStack_288 = (undefined8 *)0x0;
  local_290 = (void *)0x0;
  Json::Reader::Reader((Reader *)&local_290);
  uStack_60 = 0;
  local_68 = 0;
  uStack_70 = 0;
  local_78 = 0;
  uStack_80 = 0;
  local_88 = 0;
  uStack_90 = 0;
  local_98 = 0;
  uStack_a0 = 0;
  local_a8 = 0;
  uStack_b0 = 0;
  local_b8 = 0;
  uStack_c0 = 0;
  local_c8 = 0;
  uStack_d0 = 0;
  local_d8 = 0;
  uStack_e0 = 0;
  local_e8 = 0;
  local_f8 = 0;
  uStack_100 = 0;
  local_108 = 0;
  uStack_110 = 0;
  local_118 = 0;
  pFStack_120 = (FILE *)0x0;
  local_128 = 0;
  uStack_130 = 0;
  local_138 = 0;
  uStack_140 = 0;
  local_148 = 0;
  uStack_150 = 0;
  local_158 = 0;
  uStack_160 = 0;
  local_168 = 0;
  uStack_170 = 0;
  local_178 = 0;
  uStack_180 = 0;
  local_188 = 0;
  uStack_190 = 0;
  local_198 = 0;
  ppuStack_f0 = &PTR__istream_0012c190;
  local_1a8 = &PTR__istream_0012c168;
  uStack_1a0 = 0;
  std::ios_base::init(&ppuStack_f0);
  local_68 = 0;
  uStack_60 = CONCAT44(uStack_60._4_4_,0xffffffff);
  local_1a8 = &PTR__ifstream_0012c0f8;
  ppuStack_f0 = &PTR__ifstream_0012c120;
  std::filebuf::filebuf((filebuf *)&local_198);
  if ((pFStack_120 == (FILE *)0x0) &&
     (pFStack_120 = fopen("/odm/etc/sensor/sensor_config.json","r"), pFStack_120 != (FILE *)0x0)) {
    uStack_100 = CONCAT44(uStack_100._4_4_,8);
    uVar4 = (int)&local_1a8 + (int)local_1a8[-3];
  }
  else {
    uVar4 = (int)&local_1a8 + (int)local_1a8[-3];
  }
  std::ios_base::clear(uVar4);
  if ((*(byte *)((long)&local_188 + (long)local_1a8[-3]) & 5) == 0) {
    uVar5 = Json::Reader::parse((Reader *)&local_290,(istream *)&local_1a8,(Value *)&local_1d0,false
                               );
    if ((uVar5 & 1) == 0) {
      __android_log_print(3,"SensorFeature","%s Failed to read configuration file %s\n",
                          "getSensorConfig","/odm/etc/sensor/sensor_config.json");
      Json::Reader::getFormatedErrorMessages();
      pvVar1 = (void *)((ulong)local_2a8 | 1);
      if ((local_2a8[0] & 1) != 0) {
        pvVar1 = local_298;
      }
      __android_log_print(3,"SensorFeature",&DAT_001086d9,pvVar1);
      if ((local_2a8[0] & 1) != 0) {
        operator_delete(local_298);
      }
    }
    else {
      uVar5 = Json::Value::isObject((Value *)&local_1d0);
      if ((uVar5 & 1) != 0) {
        Json::Value::toStyledString();
        pvVar1 = (void *)((ulong)local_2a8 | 1);
        if ((local_2a8[0] & 1) != 0) {
          pvVar1 = local_298;
        }
        __android_log_print(3,"SensorFeature","%s sensorConfig = \n%s","getSensorConfig",pvVar1);
        if ((local_2a8[0] & 1) != 0) {
          operator_delete(local_298);
        }
        Json::Value::toStyledString();
        std::string::assign(in_x1);
        if ((local_2a8[0] & 1) != 0) {
          operator_delete(local_298);
        }
        goto LAB_0011df10;
      }
      __android_log_print(3,"SensorFeature","%s rootNode is invalid","getSensorConfig");
    }
    std::string::assign(in_x1,0);
  }
  else {
    __android_log_print(3,"SensorFeature","%s try to open %s\n","getSensorConfig",
                        "/odm/etc/sensor/sensor_config.json");
    std::string::assign(in_x1,0);
  }
LAB_0011df10:
  uVar6 = AStatus_newOk();
  *in_x8 = uVar6;
  local_1a8 = &PTR__ifstream_0012c0f8;
  ppuStack_f0 = &PTR__ifstream_0012c120;
  std::filebuf::~filebuf((filebuf *)&local_198);
  std::istream::~istream((istream *)&local_1a8);
  std::ios::~ios((ios *)&ppuStack_f0);
  if ((local_1f0 & 1) != 0) {
    operator_delete(local_1e0);
  }
  if ((local_230 & 1) != 0) {
    operator_delete(local_220);
  }
  std::__deque_base<Json::Reader::ErrorInfo,std::allocator<Json::Reader::ErrorInfo>>::clear
            ((__deque_base<Json::Reader::ErrorInfo,std::allocator<Json::Reader::ErrorInfo>> *)
             &local_260);
  puVar3 = local_250;
  puVar9 = puStack_258;
  if (puStack_258 != local_250) {
    do {
      puVar8 = puVar9 + 1;
      operator_delete((void *)*puVar9);
      puVar9 = puVar8;
    } while (puVar3 != puVar8);
    if ((long)local_250 - (long)puStack_258 != 0) {
      local_250 = local_250 + (((long)local_250 - (long)puStack_258) - 8U >> 3 ^ 0xffffffffffffffff)
      ;
    }
  }
  if (local_260 != (void *)0x0) {
    operator_delete(local_260);
  }
  local_268 = 0;
  lVar7 = (long)local_280 - (long)puStack_288;
  puVar3 = local_280;
  while (uVar5 = lVar7 >> 3, local_280 = puVar3, 2 < uVar5) {
    operator_delete((void *)*puStack_288);
    puStack_288 = puStack_288 + 1;
    puVar3 = local_280;
    lVar7 = (long)local_280 - (long)puStack_288;
  }
  if (uVar5 == 1) {
    local_270 = 0x100;
  }
  else if (uVar5 == 2) {
    local_270 = 0x200;
  }
  puVar9 = puStack_288;
  if (puStack_288 != puVar3) {
    do {
      puVar8 = puVar9 + 1;
      operator_delete((void *)*puVar9);
      puVar9 = puVar8;
    } while (puVar3 != puVar8);
    if ((long)local_280 - (long)puStack_288 != 0) {
      local_280 = local_280 + (((long)local_280 - (long)puStack_288) - 8U >> 3 ^ 0xffffffffffffffff)
      ;
    }
  }
  if (local_290 != (void *)0x0) {
    operator_delete(local_290);
  }
  Json::Value::~Value((Value *)&local_1d0);
  if (*(long *)(lVar2 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


