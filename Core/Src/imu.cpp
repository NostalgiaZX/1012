//
// Created by MSI on 2025/10/12.
//
#define g 9.81f
#include "../Inc/imu.h"
void imu::acc_calculate(){
  bmi088_accel_read_reg(0x41, &accrange_raw, 1);
  accrange=(float)(accrange_raw+1)*3.f*g;
  bmi088_accel_read_reg(0x12, accdata, 6);

  acc_x = (float)(int16_t)(accdata[0]+accdata[1]*256)/32768.f*(float)accrange;
  acc_y = (float)(int16_t)(accdata[2]+accdata[3]*256)/32768.f*(float)accrange;
  acc_z = (float)(int16_t)(accdata[4]+accdata[5]*256)/32768.f*(float)accrange;
}

void imu::gyro_calculate(){

  bmi088_gyro_read_reg(0x0F,&gyrorange_raw,1);
  gyrorange=2000.f/(float)(gyrorange_raw+1);
  bmi088_gyro_read_reg(0x02,gyrodata,6);
  gyro_x=(float)(int16_t)(gyrodata[0]+gyrodata[1]*256)/32768*gyrorange;
  gyro_y=(float)(int16_t)(gyrodata[2]+gyrodata[3]*256)/32768*gyrorange;
  gyro_z=(float)(int16_t)(gyrodata[4]+gyrodata[5]*256)/32768*gyrorange;
}