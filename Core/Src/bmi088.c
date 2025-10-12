#include "bmi088.h"
void bmi088_write_byte(uint8_t tx_data) {
  HAL_SPI_Transmit(&hspi1, &tx_data, 1, 1000);
  while (HAL_SPI_GetState(&hspi1) == HAL_SPI_STATE_BUSY_TX);
}

void bmi088_read_byte(uint8_t *rx_data, uint8_t length) {
  HAL_SPI_Receive(&hspi1, rx_data, length, 1000);
  while (HAL_SPI_GetState(&hspi1) == HAL_SPI_STATE_BUSY_RX);
}
void bmi088_write_reg(uint8_t reg, uint8_t data) {

  bmi088_write_byte(reg & 0x7F);
  bmi088_write_byte(data);
}

void BMI088_ACCEL_NS_L(void) {
  HAL_GPIO_WritePin(CS1_ACCEL_GPIO_Port, CS1_ACCEL_Pin, GPIO_PIN_RESET);
}
void BMI088_ACCEL_NS_H(void) {
  HAL_GPIO_WritePin(CS1_ACCEL_GPIO_Port, CS1_ACCEL_Pin, GPIO_PIN_SET);
}
void BMI088_GYRO_NS_L(void) {
  HAL_GPIO_WritePin(CS1_GYRO_GPIO_Port, CS1_GYRO_Pin, GPIO_PIN_RESET);
}
void BMI088_GYRO_NS_H(void) {
  HAL_GPIO_WritePin(CS1_GYRO_GPIO_Port, CS1_GYRO_Pin, GPIO_PIN_SET);
}

void bmi088_accel_write_single_reg(uint8_t reg, uint8_t data) {
  BMI088_GYRO_NS_H();
  BMI088_ACCEL_NS_L();

  bmi088_write_byte(reg & 0x7F);
  bmi088_write_byte(data);

  BMI088_ACCEL_NS_H();
}

void bmi088_accel_read_reg(uint8_t reg, uint8_t *rx_data, uint8_t length) {
  uint8_t temp;
  BMI088_GYRO_NS_H();
  BMI088_ACCEL_NS_L();

  bmi088_write_byte(reg | 0x80);
  bmi088_read_byte(&temp,1);
  bmi088_read_byte(rx_data,length);


  BMI088_ACCEL_NS_H();
}
// 加速度计读取，注意需要忽略第一位数据dummy byte
void bmi088_gyro_read_reg(uint8_t reg, uint8_t *rx_data, uint8_t length) {
  BMI088_GYRO_NS_L();
  BMI088_ACCEL_NS_H();

  bmi088_write_byte(reg | 0x80);
  bmi088_read_byte(rx_data,length);


  BMI088_GYRO_NS_H();
}// 陀螺仪读取
void bmi088_gyro_write_single_reg(uint8_t reg, uint8_t data) {

  BMI088_GYRO_NS_L();
  BMI088_ACCEL_NS_H();

  bmi088_write_byte(reg & 0x7F);
  bmi088_write_byte(data);

  BMI088_GYRO_NS_H();
} // gyro写入
