#include "stm32f10x.h"
#include "FreeRTOS.h"
#include "task.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_rcc.h"
#include "stdio.h"

// ------------------------------------------------------------------
// Cau hình LED
// ------------------------------------------------------------------
#define LED_PORT    GPIOA
#define LED1_PIN    GPIO_Pin_1
#define LED2_PIN    GPIO_Pin_2
#define LED3_PIN    GPIO_Pin_3

// ------------------------------------------------------------------
// Cau trúc du lieu chua thông tin tung LED
// ------------------------------------------------------------------
typedef struct {
    uint16_t pin;      // Chân LED
    int frequency;   // Tan so nháy (Hz)
} LedConfig_t;

// ------------------------------------------------------------------
// Nguyên mau hàm
// ------------------------------------------------------------------
void GPIO_Config(void);
void vTaskBlink(void *pvParameters);

// ------------------------------------------------------------------
// Cau hình GPIO
// ------------------------------------------------------------------
void GPIO_Config(void) {
    GPIO_InitTypeDef GPIO_InitStructure;


    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);


    GPIO_InitStructure.GPIO_Pin = LED1_PIN | LED2_PIN | LED3_PIN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_Init(LED_PORT, &GPIO_InitStructure);
}

// ------------------------------------------------------------------
// Task LED dùng chung
// - Tham so dau vào: con tro toi cau trúc LedConfig_t
// - Tính chu ky dua theo tan so: T = 1/f
// - Moi lan XOR -> delay T/2 
// ------------------------------------------------------------------
void vTaskBlink(void *pvParameters) {
    LedConfig_t *led = (LedConfig_t *)pvParameters;
    TickType_t delayTicks = pdMS_TO_TICKS((1000 / led->frequency) / 2);

    while (1) {
        LED_PORT->ODR ^= led->pin;
        vTaskDelay(delayTicks);
    }
}

// ------------------------------------------------------------------
// Hàm main
// ------------------------------------------------------------------
int main(void) {

    // Cau hình cho tung LED
    static LedConfig_t led1 = {LED1_PIN, 3};   // 3 Hz
    static LedConfig_t led2 = {LED2_PIN, 10};  // 10 Hz
    static LedConfig_t led3 = {LED3_PIN, 25};  // 25 Hz
		
		GPIO_Config();
    // Tao 3 task cùng dùng 1 hàm, khác tham so
    xTaskCreate(vTaskBlink, "LED3Hz", 128, &led1, 1, NULL);
    xTaskCreate(vTaskBlink, "LED10Hz", 128, &led2, 1, NULL);
    xTaskCreate(vTaskBlink, "LED25Hz", 128, &led3, 1, NULL);

    // Khoi dong Scheduler
    vTaskStartScheduler();

    while (1);
}
