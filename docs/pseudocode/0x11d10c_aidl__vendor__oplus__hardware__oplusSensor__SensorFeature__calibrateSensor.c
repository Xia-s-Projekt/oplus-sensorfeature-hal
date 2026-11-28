/* Ghidra decompilation of aidl::vendor::oplus::hardware::oplusSensor::SensorFeature::calibrateSensor at 0x11d10c */
/* source: oos15_old/erofs/odm/bin/hw/vendor-oplus-hardware-oplusSensor-V1-service */


/* aidl::vendor::oplus::hardware::oplusSensor::SensorFeature::calibrateSensor(int, int, bool*) */

void aidl::vendor::oplus::hardware::oplusSensor::SensorFeature::calibrateSensor
               (int param_1,int param_2,bool *param_3)

{
  long lVar1;
  bool bVar2;
  byte bVar3;
  int iVar4;
  undefined8 uVar5;
  byte *in_x3;
  char *pcVar6;
  undefined8 *in_x8;
  ulong uVar7;
  undefined8 local_1c0;
  undefined8 uStack_1b8;
  undefined8 uStack_1b0;
  undefined8 uStack_1a8;
  undefined8 local_1a0;
  undefined8 uStack_198;
  undefined8 uStack_190;
  undefined8 uStack_188;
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
  ulong local_100;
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
  
  uVar7 = (ulong)param_3 & 0xffffffff;
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  __android_log_print(3,"SensorFeature","%s calibrateSensor sensor_type=%d, para=%d\n",
                      "calibrateSensor",param_2,uVar7);
  if (0x1fa2638 < param_2) {
    if (param_2 < 0x1fa266c) {
      if (param_2 == 0x1fa2639) {
        iVar4 = cct_start_factory_calibration(uVar7);
      }
      else {
        if (param_2 != 0x1fa263a) goto switchD_0011d1a0_caseD_10049;
        iVar4 = holster_hall_start_factory_calibration(uVar7);
      }
      goto LAB_0011d474;
    }
    switch(param_2) {
    case 0x1fa266c:
      iVar4 = rear_cct_start_factory_calibration(uVar7);
      break;
    case 0x1fa266d:
    case 0x1fa266e:
    case 0x1fa2670:
    case 0x1fa2671:
    case 0x1fa2672:
    case 0x1fa2674:
    case 0x1fa2675:
    case 0x1fa2676:
    case 0x1fa2677:
    case 0x1fa2678:
    case 0x1fa2679:
    case 0x1fa267a:
    case 0x1fa267b:
    case 0x1fa267c:
    case 0x1fa267d:
      goto switchD_0011d1a0_caseD_10049;
    case 0x1fa266f:
      goto switchD_0011d1a0_caseD_10062;
    case 0x1fa2673:
      iVar4 = rear_spectrum_start_factory_calibration(uVar7);
      break;
    case 0x1fa267e:
      iVar4 = pwm_rgb_start_factory_calibration(uVar7);
      break;
    default:
      if (param_2 == 0x1fa269f) goto switchD_0011d1a0_caseD_1005b;
      if (param_2 == 0x1fa2a1f) {
        bVar3 = caliConsumerIr((uint)param_3);
        bVar2 = (bool)(bVar3 & 1);
        goto LAB_0011d478;
      }
      goto switchD_0011d1a0_caseD_10049;
    }
    goto LAB_0011d474;
  }
  switch(param_2) {
  case 0x10048:
    iVar4 = sar_do_calibration();
    break;
  case 0x10049:
  case 0x1004a:
  case 0x1004b:
  case 0x1004c:
  case 0x1004d:
  case 0x1004e:
  case 0x1004f:
  case 0x10050:
  case 0x10051:
  case 0x10052:
  case 0x10053:
  case 0x10054:
  case 0x10055:
  case 0x10056:
  case 0x10057:
  case 0x10058:
  case 0x10059:
  case 0x1005c:
  case 0x1005d:
  case 0x1005e:
  case 0x1005f:
  case 0x10060:
  case 0x10061:
  case 0x10063:
  case 0x10064:
  case 0x10066:
    goto switchD_0011d1a0_caseD_10049;
  case 0x1005a:
    iVar4 = ps_start_factory_calibration((uint)param_3 | 0x5a0000);
    break;
  case 0x1005b:
switchD_0011d1a0_caseD_1005b:
    iVar4 = als_start_factory_calibration(uVar7);
    break;
  case 0x10062:
switchD_0011d1a0_caseD_10062:
    rear_als_start_factory_calibration(uVar7);
    bVar2 = true;
    goto LAB_0011d478;
  case 0x10065:
    iVar4 = sars_do_calibration();
    break;
  case 0x10067:
    iVar4 = sub_gsensor_start_factory_calibration(uVar7);
    pcVar6 = "caliSubGsensor";
    goto LAB_0011d464;
  case 0x10068:
    iVar4 = sub_gyro_start_factory_calibration(uVar7);
    pcVar6 = "caliSubGyroscope";
    goto LAB_0011d464;
  case 0x10069:
    writeInterface("/sys/bus/platform/drivers/als_ps/cali",0,"1",1);
    iVar4 = rear_ps_start_factory_calibration(uVar7);
    break;
  case 0x1006a:
    iVar4 = fold_hall_start_factory_calibration(uVar7);
    break;
  default:
    switch(param_2) {
    case 1:
      iVar4 = gsensor_start_factory_calibration(uVar7);
      pcVar6 = "caliGsensor";
      break;
    case 2:
      iVar4 = msensor_start_factory_calibration(4);
      pcVar6 = "caliMagneticField";
      break;
    default:
      goto switchD_0011d1a0_caseD_10049;
    case 4:
      iVar4 = gyro_start_factory_calibration(uVar7);
      pcVar6 = "caliGyroscope";
      break;
    case 5:
      goto switchD_0011d1a0_caseD_1005b;
    case 6:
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
      uStack_188 = 0;
      uStack_190 = 0;
      uStack_1b8 = 0;
      local_1c0 = 0;
      uStack_1a8 = 0;
      uStack_1b0 = 0;
      local_100 = (ulong)param_3 & 0xffffffff;
      iVar4 = set_baro_factory_data(&local_1c0);
      pcVar6 = "caliPressureSensor";
      break;
    case 8:
      writeInterface("/sys/bus/platform/drivers/als_ps/cali",0,"1",1);
      iVar4 = ps_start_factory_calibration(uVar7);
      goto LAB_0011d474;
    case 0x13:
      iVar4 = step_counter_start_factory_calibration(4);
      goto LAB_0011d474;
    }
LAB_0011d464:
    __android_log_print(3,"SensorFeature","%s result is %d\n",pcVar6,iVar4);
  }
LAB_0011d474:
  bVar2 = iVar4 == 0;
LAB_0011d478:
  *in_x3 = bVar2;
  uVar5 = AStatus_newOk();
LAB_0011d480:
  *in_x8 = uVar5;
  if (*(long *)(lVar1 + 0x28) == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  __stack_chk_fail();
switchD_0011d1a0_caseD_10049:
  *in_x3 = 0;
  uVar5 = AStatus_fromExceptionCode(0xfffffff9);
  goto LAB_0011d480;
}


