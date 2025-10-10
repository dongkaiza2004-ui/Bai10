#include "stm32f10x.h"
#include "FreeRTOS.h"    // core FreeRTOS types/macros
#include "task.h"       // API de tao task, vTaskDelay, vTaskStartScheduler
#include "stm32f10x_gpio.h"
#include "stm32f10x_rcc.h"         
#include "string.h" 
#include "stdio.h"

// Prototype cac ham su dung trong file
void GPIO_Config(void);


// Prototype cho cac FreeRTOS task
void vTaskBlink3Hz(void *pvParameters);
void vTaskBlink10Hz(void *pvParameters);
void vTaskBlink25Hz(void *pvParameters);



#define LED1_PIN    GPIO_Pin_1
#define LED2_PIN    GPIO_Pin_2
#define LED3_PIN    GPIO_Pin_3
#define LED_PORT    GPIOA

// ------------------------------------------------------------------
// Task 1: Blink 3Hz
// - Thuc hien XOR tren ODR de dao trang thai den
// - Su dung vTaskDelay(pdMS_TO_TICKS()) de block task hien tai trong ms
//   (FreeRTOS su dung tick, pdMS_TO_TICKS chuyen ms sang tick count)
// - Priority va stack size la thong so don gian trong vi du
// ------------------------------------------------------------------
// Task 1: Blink 3Hz
// Tan so: F = 3 Hz
// Chu ky (Period): T = 1 / 3 s ~= 333.33 ms
// Thoi gian tre moi lan XOR (Delay): D = T / 2 ~= 166.67 ms
// ------------------------------------------------------------------
void vTaskBlink3Hz(void *pvParameters) {
	while (1) {
		// XOR bit trên Output Data Register de dao trang thái PIN
		LED_PORT->ODR ^= LED1_PIN; 
		
		// Delay 167ms -> Tong chu ky 334ms -> Tan so khoang 3 Hz
		vTaskDelay(pdMS_TO_TICKS(167)); 
	}
}

// ------------------------------------------------------------------
// Task 2: Blink 10Hz
// Tan so: F = 10 Hz
// Chu ky (Period): T = 1 / 10 s = 100 ms
// Thoi gian tre moi lan XOR (Delay): D = T / 2 = 50 ms.
// ------------------------------------------------------------------
void vTaskBlink10Hz(void *pvParameters) {
	while (1) {
		LED_PORT->ODR ^= LED2_PIN;
		
		vTaskDelay(pdMS_TO_TICKS(50));
	}
}

// ------------------------------------------------------------------
// Task 3: Blink 25Hz
// Tan so: F = 25 Hz
// Chu ky (Period): T = 1 / 25 s = 40 ms
// Thoi gian tre moi lan XOR (Delay): D = T / 2 = 20 ms.
// ------------------------------------------------------------------
void vTaskBlink25Hz(void *pvParameters) {
	while (1) {
		LED_PORT->ODR ^= LED3_PIN; 
		
		vTaskDelay(pdMS_TO_TICKS(20));
	}
}

// ------------------------------------------------------------------
// Cau hinh GPIO cho cac chan LED
// - Phai bat clock cho GPIOA truoc khi cau hinh
// - Cau hinh Output push-pull, 50MHz 
// ------------------------------------------------------------------
void GPIO_Config(void) {
	GPIO_InitTypeDef GPIO_InitStructure;

	// Bat clock cho PORT A
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

	// Cau hinh LED1
	GPIO_InitStructure.GPIO_Pin = LED1_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; // Push-pull output
	GPIO_Init(LED_PORT, &GPIO_InitStructure);

	// LED2 va LED3 dung cung cau truc
	GPIO_InitStructure.GPIO_Pin = LED2_PIN;
	GPIO_Init(LED_PORT, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = LED3_PIN;
	GPIO_Init(LED_PORT, &GPIO_InitStructure);
}

// ------------------------------------------------------------------
// main: cau hinh, tao task va start scheduler
// - Thu tu: cau hinh GPIO, UART, NVIC, sau do tao cac task va bat scheduler
// - Luu y: neu vTaskStartScheduler tra ve thi co the la vi khong du heap cho
//   FreeRTOS => trong thuc te can kiem tra config heap va thanh vien FreeRTOSConfig.h
// ------------------------------------------------------------------
int main(void) {

	GPIO_Config();

	// Tao 3 task. Tham so thu tu: function, name, stackDepth, parameters, priority, taskHandle
	// Stacksize 128 la mot gia tri mau; priority 0/1 o vi du nay la uu tien khong cao
	xTaskCreate(vTaskBlink3Hz, "LED3Hz", 128, NULL, 0, NULL);
	xTaskCreate(vTaskBlink10Hz, "LED10Hz", 128, NULL, 0, NULL);
    xTaskCreate(vTaskBlink25Hz, "LED25Hz", 128, NULL, 0, NULL);

	// Bat scheduler. Sau khi goi ham nay, control chuyen sang FreeRTOS
	vTaskStartScheduler();
	while (1) {
	}
}
