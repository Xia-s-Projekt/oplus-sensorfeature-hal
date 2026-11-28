/* Ghidra decompilation of aidl::vendor::oplus::hardware::oplusSensor::SensorFeature::getSensorCalibrationData at 0x11d4c0 */
/* source: oos15_old/erofs/odm/bin/hw/vendor-oplus-hardware-oplusSensor-V1-service */


/* WARNING: Type propagation algorithm not settling */
/* aidl::vendor::oplus::hardware::oplusSensor::SensorFeature::getSensorCalibrationData(int,
   std::string*) */

void aidl::vendor::oplus::hardware::oplusSensor::SensorFeature::getSensorCalibrationData
               (int param_1,string *param_2)

{
  char *__s;
  ulong uVar1;
  undefined8 uVar2;
  char *in_x2;
  undefined8 *in_x8;
  int iVar3;
  
  __s = operator_new__(0x800);
  memset(__s,0,0x800);
  __android_log_print(3,"SensorFeature","%s getSensorCalibrationData sensor_type=%d\n",
                      "getSensorCalibrationData",(ulong)param_2 & 0xffffffff);
  iVar3 = (int)param_2;
  if (iVar3 < 0x1fa2639) {
    switch(iVar3) {
    case 0x10048:
      uVar1 = getSarSensorData(__s);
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
      goto switchD_0011d560_caseD_1fa263b;
    case 0x1005a:
switchD_0011d560_caseD_1fa263d:
      uVar1 = getFakeProximitySensorCaliData(__s);
      break;
    case 0x1005b:
switchD_0011d560_caseD_1fa2653:
      getScreenLightSensorCaliData(__s);
      goto switchD_0011d560_caseD_1fa263e;
    case 0x10062:
switchD_0011d560_caseD_1fa266f:
      uVar1 = getBackLightSensorCaliData(__s);
      break;
    case 0x10065:
      uVar1 = getSarsSensorData(__s);
      break;
    case 0x10067:
      uVar1 = getSubGsensorCalibrationData(__s);
      break;
    case 0x10068:
      uVar1 = getSubGyroscopeCalibrationData(__s);
      break;
    case 0x10069:
      uVar1 = getRearProximitySensorCalibrationData(__s);
      break;
    case 0x1006a:
      uVar1 = getFoldHallSensorData(__s);
      break;
    default:
      switch(iVar3) {
      case 1:
        uVar1 = getGsensorCalibrationData(__s);
        break;
      case 2:
        uVar1 = getSoftMagneticCalibrationData(__s);
        break;
      case 3:
      case 7:
        goto switchD_0011d560_caseD_1fa263b;
      case 4:
        uVar1 = getGyroscopeCalibrationData(__s);
        break;
      case 5:
        uVar1 = getLightSensorCalibrationData(__s);
        break;
      case 6:
        uVar1 = getPressureCalibrationData(__s);
        break;
      case 8:
        uVar1 = getProximitySensorCalibrationData(__s);
        break;
      default:
        if (iVar3 == 999999) {
          uVar1 = getSpectralSensorCali6000kData(__s);
          break;
        }
        goto switchD_0011d560_caseD_1fa263b;
      }
    }
    goto joined_r0x0011d778;
  }
  if (0x1fa2a1b < iVar3) {
    if (iVar3 < 0xfff0001) {
      if (iVar3 == 0x1fa2a1c) {
        uVar1 = getScreenSnNum(__s);
        goto joined_r0x0011d778;
      }
      if (iVar3 == 0x1fa2a1f) {
        getConsumerIrData(__s);
        goto switchD_0011d560_caseD_1fa263e;
      }
    }
    else if ((iVar3 == 0xfff0001) || (iVar3 == 0xfff0004)) goto switchD_0011d560_caseD_1fa263e;
    goto switchD_0011d560_caseD_1fa263b;
  }
  switch(iVar3) {
  case 0x1fa2639:
  case 0x1fa2654:
  case 0x1fa2662:
  case 0x1fa2663:
    goto LAB_0011d6f4;
  case 0x1fa263a:
    uVar1 = getHallEffectSensorCaliData(__s);
    goto joined_r0x0011d778;
  default:
    goto switchD_0011d560_caseD_1fa263b;
  case 0x1fa263d:
  case 0x1fa2676:
    goto switchD_0011d560_caseD_1fa263d;
  case 0x1fa263e:
  case 0x1fa265e:
  case 0x1fa2677:
    break;
  case 0x1fa2653:
  case 0x1fa269f:
    goto switchD_0011d560_caseD_1fa2653;
  case 0x1fa266c:
    iVar3 = 0x1fa266c;
LAB_0011d6f4:
    uVar1 = getRGBSensorCaliData(__s,iVar3);
    goto joined_r0x0011d778;
  case 0x1fa266f:
    goto switchD_0011d560_caseD_1fa266f;
  case 0x1fa2673:
    uVar1 = getSpectralSensorCaliData(__s,0x1fa2673);
joined_r0x0011d778:
    if ((uVar1 & 1) == 0) {
switchD_0011d560_caseD_1fa263b:
      std::string::assign(in_x2,0);
      goto LAB_0011d7c8;
    }
    break;
  case 0x1fa267e:
    getRGBSensorLeakCaliData(0x1fa267e,__s);
    break;
  case 0x1fa269d:
    getPadLightSensorCaliData(__s);
    break;
  case 0x1fa269e:
    getVicePadLightSensorCaliData(__s);
  }
switchD_0011d560_caseD_1fa263e:
  std::string::assign(in_x2);
LAB_0011d7c8:
  operator_delete__(__s);
  uVar2 = AStatus_newOk();
  *in_x8 = uVar2;
  return;
}


