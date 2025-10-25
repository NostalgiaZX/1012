
#include "gpio.h"
#include "main.h"
#include "tim.h"
#include "usart.h"
extern uint8_t rxbuffer[8];
extern uint8_t rxdata[25];
extern uint16_t len;
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if (htim->Instance==htim7.Instance){
	}
}
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
   if (huart==&huart3) {
     if (Size>0) {
       for (int i=0;i<Size;i++) {
         if (len+i<25) {
           rxdata[len+i]=rxbuffer[i];
         }
       }
       HAL_UARTEx_ReceiveToIdle_DMA(&huart3,rxbuffer,8);
     }
   }
}