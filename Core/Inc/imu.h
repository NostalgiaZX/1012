//
// Created by MSI on 2025/10/12.
//

#ifndef SPITEST_IMU_H
#define SPITEST_IMU_H
#include "main.h"
#include "spi.h"
#include "tim.h"
#include "gpio.h"
#include "bmi088.h"
class imu {
private:

  float acc_x=0, acc_y=0, acc_z=0;
  uint8_t accrange_raw=0;
  float accrange=0;
  float gyro_x=0, gyro_y=0, gyro_z=0;
  uint8_t gyrorange_raw=0;
  float gyrorange=0;
  uint8_t accdata[8]={0};
  uint8_t gyrodata[8]={0};
  public:
  void acc_calculate();
  void gyro_calculate();
};


#endif // SPITEST_IMU_H
