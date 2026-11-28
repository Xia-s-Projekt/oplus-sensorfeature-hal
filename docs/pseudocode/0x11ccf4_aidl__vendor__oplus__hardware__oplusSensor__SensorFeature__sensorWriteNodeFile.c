/* Ghidra decompilation of aidl::vendor::oplus::hardware::oplusSensor::SensorFeature::sensorWriteNodeFile at 0x11ccf4 */
/* source: oos15_old/erofs/odm/bin/hw/vendor-oplus-hardware-oplusSensor-V1-service */


/* aidl::vendor::oplus::hardware::oplusSensor::SensorFeature::sensorWriteNodeFile(std::string
   const&, std::string const&, int*) */

void aidl::vendor::oplus::hardware::oplusSensor::SensorFeature::sensorWriteNodeFile
               (string *param_1,string *param_2,int *param_3)

{
  long lVar1;
  int iVar2;
  undefined4 uVar3;
  size_t sVar4;
  undefined8 uVar5;
  undefined4 *in_x3;
  undefined8 *in_x8;
  string *psVar6;
  char *pcVar7;
  long lVar8;
  ulong uVar9;
  char local_170 [264];
  long local_68;
  
  lVar1 = tpidr_el0;
  local_68 = *(long *)(lVar1 + 0x28);
  local_170[0xe8] = '\0';
  local_170[0xe9] = '\0';
  local_170[0xea] = '\0';
  local_170[0xeb] = '\0';
  local_170[0xec] = '\0';
  local_170[0xed] = '\0';
  local_170[0xee] = '\0';
  local_170[0xef] = '\0';
  local_170[0xe0] = '\0';
  local_170[0xe1] = '\0';
  local_170[0xe2] = '\0';
  local_170[0xe3] = '\0';
  local_170[0xe4] = '\0';
  local_170[0xe5] = '\0';
  local_170[0xe6] = '\0';
  local_170[0xe7] = '\0';
  local_170[0xf8] = '\0';
  local_170[0xf9] = '\0';
  local_170[0xfa] = '\0';
  local_170[0xfb] = '\0';
  local_170[0xfc] = '\0';
  local_170[0xfd] = '\0';
  local_170[0xfe] = '\0';
  local_170[0xff] = '\0';
  local_170[0xf0] = '\0';
  local_170[0xf1] = '\0';
  local_170[0xf2] = '\0';
  local_170[0xf3] = '\0';
  local_170[0xf4] = '\0';
  local_170[0xf5] = '\0';
  local_170[0xf6] = '\0';
  local_170[0xf7] = '\0';
  local_170[200] = '\0';
  local_170[0xc9] = '\0';
  local_170[0xca] = '\0';
  local_170[0xcb] = '\0';
  local_170[0xcc] = '\0';
  local_170[0xcd] = '\0';
  local_170[0xce] = '\0';
  local_170[0xcf] = '\0';
  local_170[0xc0] = '\0';
  local_170[0xc1] = '\0';
  local_170[0xc2] = '\0';
  local_170[0xc3] = '\0';
  local_170[0xc4] = '\0';
  local_170[0xc5] = '\0';
  local_170[0xc6] = '\0';
  local_170[199] = '\0';
  local_170[0xd8] = '\0';
  local_170[0xd9] = '\0';
  local_170[0xda] = '\0';
  local_170[0xdb] = '\0';
  local_170[0xdc] = '\0';
  local_170[0xdd] = '\0';
  local_170[0xde] = '\0';
  local_170[0xdf] = '\0';
  local_170[0xd0] = '\0';
  local_170[0xd1] = '\0';
  local_170[0xd2] = '\0';
  local_170[0xd3] = '\0';
  local_170[0xd4] = '\0';
  local_170[0xd5] = '\0';
  local_170[0xd6] = '\0';
  local_170[0xd7] = '\0';
  local_170[0xa8] = '\0';
  local_170[0xa9] = '\0';
  local_170[0xaa] = '\0';
  local_170[0xab] = '\0';
  local_170[0xac] = '\0';
  local_170[0xad] = '\0';
  local_170[0xae] = '\0';
  local_170[0xaf] = '\0';
  local_170[0xa0] = '\0';
  local_170[0xa1] = '\0';
  local_170[0xa2] = '\0';
  local_170[0xa3] = '\0';
  local_170[0xa4] = '\0';
  local_170[0xa5] = '\0';
  local_170[0xa6] = '\0';
  local_170[0xa7] = '\0';
  local_170[0xb8] = '\0';
  local_170[0xb9] = '\0';
  local_170[0xba] = '\0';
  local_170[0xbb] = '\0';
  local_170[0xbc] = '\0';
  local_170[0xbd] = '\0';
  local_170[0xbe] = '\0';
  local_170[0xbf] = '\0';
  local_170[0xb0] = '\0';
  local_170[0xb1] = '\0';
  local_170[0xb2] = '\0';
  local_170[0xb3] = '\0';
  local_170[0xb4] = '\0';
  local_170[0xb5] = '\0';
  local_170[0xb6] = '\0';
  local_170[0xb7] = '\0';
  local_170[0x88] = '\0';
  local_170[0x89] = '\0';
  local_170[0x8a] = '\0';
  local_170[0x8b] = '\0';
  local_170[0x8c] = '\0';
  local_170[0x8d] = '\0';
  local_170[0x8e] = '\0';
  local_170[0x8f] = '\0';
  local_170[0x80] = '\0';
  local_170[0x81] = '\0';
  local_170[0x82] = '\0';
  local_170[0x83] = '\0';
  local_170[0x84] = '\0';
  local_170[0x85] = '\0';
  local_170[0x86] = '\0';
  local_170[0x87] = '\0';
  local_170[0x98] = '\0';
  local_170[0x99] = '\0';
  local_170[0x9a] = '\0';
  local_170[0x9b] = '\0';
  local_170[0x9c] = '\0';
  local_170[0x9d] = '\0';
  local_170[0x9e] = '\0';
  local_170[0x9f] = '\0';
  local_170[0x90] = '\0';
  local_170[0x91] = '\0';
  local_170[0x92] = '\0';
  local_170[0x93] = '\0';
  local_170[0x94] = '\0';
  local_170[0x95] = '\0';
  local_170[0x96] = '\0';
  local_170[0x97] = '\0';
  local_170[0x68] = '\0';
  local_170[0x69] = '\0';
  local_170[0x6a] = '\0';
  local_170[0x6b] = '\0';
  local_170[0x6c] = '\0';
  local_170[0x6d] = '\0';
  local_170[0x6e] = '\0';
  local_170[0x6f] = '\0';
  local_170[0x60] = '\0';
  local_170[0x61] = '\0';
  local_170[0x62] = '\0';
  local_170[99] = '\0';
  local_170[100] = '\0';
  local_170[0x65] = '\0';
  local_170[0x66] = '\0';
  local_170[0x67] = '\0';
  local_170[0x78] = '\0';
  local_170[0x79] = '\0';
  local_170[0x7a] = '\0';
  local_170[0x7b] = '\0';
  local_170[0x7c] = '\0';
  local_170[0x7d] = '\0';
  local_170[0x7e] = '\0';
  local_170[0x7f] = '\0';
  local_170[0x70] = '\0';
  local_170[0x71] = '\0';
  local_170[0x72] = '\0';
  local_170[0x73] = '\0';
  local_170[0x74] = '\0';
  local_170[0x75] = '\0';
  local_170[0x76] = '\0';
  local_170[0x77] = '\0';
  local_170[0x48] = '\0';
  local_170[0x49] = '\0';
  local_170[0x4a] = '\0';
  local_170[0x4b] = '\0';
  local_170[0x4c] = '\0';
  local_170[0x4d] = '\0';
  local_170[0x4e] = '\0';
  local_170[0x4f] = '\0';
  local_170[0x40] = '\0';
  local_170[0x41] = '\0';
  local_170[0x42] = '\0';
  local_170[0x43] = '\0';
  local_170[0x44] = '\0';
  local_170[0x45] = '\0';
  local_170[0x46] = '\0';
  local_170[0x47] = '\0';
  local_170[0x58] = '\0';
  local_170[0x59] = '\0';
  local_170[0x5a] = '\0';
  local_170[0x5b] = '\0';
  local_170[0x5c] = '\0';
  local_170[0x5d] = '\0';
  local_170[0x5e] = '\0';
  local_170[0x5f] = '\0';
  local_170[0x50] = '\0';
  local_170[0x51] = '\0';
  local_170[0x52] = '\0';
  local_170[0x53] = '\0';
  local_170[0x54] = '\0';
  local_170[0x55] = '\0';
  local_170[0x56] = '\0';
  local_170[0x57] = '\0';
  local_170[0x28] = '\0';
  local_170[0x29] = '\0';
  local_170[0x2a] = '\0';
  local_170[0x2b] = '\0';
  local_170[0x2c] = '\0';
  local_170[0x2d] = '\0';
  local_170[0x2e] = '\0';
  local_170[0x2f] = '\0';
  local_170[0x20] = '\0';
  local_170[0x21] = '\0';
  local_170[0x22] = '\0';
  local_170[0x23] = '\0';
  local_170[0x24] = '\0';
  local_170[0x25] = '\0';
  local_170[0x26] = '\0';
  local_170[0x27] = '\0';
  local_170[0x38] = '\0';
  local_170[0x39] = '\0';
  local_170[0x3a] = '\0';
  local_170[0x3b] = '\0';
  local_170[0x3c] = '\0';
  local_170[0x3d] = '\0';
  local_170[0x3e] = '\0';
  local_170[0x3f] = '\0';
  local_170[0x30] = '\0';
  local_170[0x31] = '\0';
  local_170[0x32] = '\0';
  local_170[0x33] = '\0';
  local_170[0x34] = '\0';
  local_170[0x35] = '\0';
  local_170[0x36] = '\0';
  local_170[0x37] = '\0';
  local_170[8] = '\0';
  local_170[9] = '\0';
  local_170[10] = '\0';
  local_170[0xb] = '\0';
  local_170[0xc] = '\0';
  local_170[0xd] = '\0';
  local_170[0xe] = '\0';
  local_170[0xf] = '\0';
  local_170[0] = '\0';
  local_170[1] = '\0';
  local_170[2] = '\0';
  local_170[3] = '\0';
  local_170[4] = '\0';
  local_170[5] = '\0';
  local_170[6] = '\0';
  local_170[7] = '\0';
  local_170[0x18] = '\0';
  local_170[0x19] = '\0';
  local_170[0x1a] = '\0';
  local_170[0x1b] = '\0';
  local_170[0x1c] = '\0';
  local_170[0x1d] = '\0';
  local_170[0x1e] = '\0';
  local_170[0x1f] = '\0';
  local_170[0x10] = '\0';
  local_170[0x11] = '\0';
  local_170[0x12] = '\0';
  local_170[0x13] = '\0';
  local_170[0x14] = '\0';
  local_170[0x15] = '\0';
  local_170[0x16] = '\0';
  local_170[0x17] = '\0';
  psVar6 = *(string **)(param_2 + 0x10);
  lVar8 = *(long *)(param_3 + 4);
  if (((byte)*param_2 & 1) == 0) {
    psVar6 = param_2 + 1;
  }
  if ((*param_3 & 1) == 0) {
    lVar8 = (long)param_3 + 1;
  }
  __android_log_print(3,"SensorFeature","node_name=%s ,data = %s",psVar6,lVar8);
  pcVar7 = *(char **)(param_3 + 4);
  if ((*param_3 & 1) == 0) {
    pcVar7 = (char *)((long)param_3 + 1);
  }
  sVar4 = strlen(pcVar7);
  if ((int)sVar4 < 0x1001) {
    uVar9 = 0;
    psVar6 = param_2 + 1;
    if (((byte)*param_2 & 1) != 0) {
      psVar6 = *(string **)(param_2 + 0x10);
    }
    pcVar7 = s_red_max_lux_0012df7c;
    do {
      iVar2 = strcmp(pcVar7,(char *)psVar6);
      if (iVar2 == 0) {
        __android_log_print(3,"SensorFeature","name=%s ,index = %d",psVar6,uVar9 & 0xffffffff);
        if (-1 < (int)uVar9) {
          snprintf(local_170,0x100,(char *)0x100,"%s/%s",pcVar7 + 0x80,pcVar7);
          __android_log_print(3,"SensorFeature","sensorWriteNodeFile filePath=%s ",local_170);
          pcVar7 = (char *)((long)param_3 + 1);
          if ((*param_3 & 1) != 0) {
            pcVar7 = *(char **)(param_3 + 4);
          }
          uVar3 = writeInterface(local_170,0,pcVar7,(int)sVar4);
          *in_x3 = uVar3;
          uVar5 = AStatus_newOk();
          goto LAB_0011cec8;
        }
        break;
      }
      uVar9 = uVar9 + 1;
      pcVar7 = pcVar7 + 0x104;
    } while (uVar9 != 0x17);
    __android_log_print(3,"SensorFeature","sensorWriteNodeFile not support this node");
    uVar3 = 0xfffffffe;
  }
  else {
    __android_log_print(3,"SensorFeature","sensorWriteNodeFile not support more than 4k file");
    uVar3 = 0xffffffff;
  }
  *in_x3 = uVar3;
  uVar5 = AStatus_fromExceptionCode(0xfffffffd);
LAB_0011cec8:
  *in_x8 = uVar5;
  if (*(long *)(lVar1 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


