#include "../Inc/imu.h"
#include "bmi088.h"
#include "gpio.h"
#include "main.h"
#include "spi.h"
#include "tim.h"
imu imu1;

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if (htim->Instance==htim7.Instance){
  imu1.acc_calculate();
  imu1.gyro_calculate();
	    imu1.filter();
	}
}
