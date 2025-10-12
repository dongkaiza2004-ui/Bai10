# NHÓM 1 - HỆ THỐNG NHÚNG  
## BÁO CÁO BÀI TẬP 10

### Quản lí các task blink led

---

## 1. Mục tiêu
- Áp dụng FreeRTOS để quản lý nhiều task chạy song song.
- Viết 1 hàm tác vụ duy nhất và truyền vào tham số để thay đổi chân nháy LED, tần số nháy
---

## 2. Cấu hình phần cứng

| Chức năng | GPIO | Ghi chú |
|---|---:|---|
| LED1 | PA1 | Nhấp nháy 3Hz  |
| LED2 | PA2 | Nhấp nháy 10Hz |
| LED3 | PA3 | Nhấp nháy 25Hz |


Ba LED được điều khiển bởi một task duy nhất trong FreeRTOS.

```c
typedef struct {
    uint16_t pin;     
    int frequency;   
} LedConfig_t;

```
Tạo kiểu struct cho tham số truyền vào bao gồm chân pin và tần số
## 3. Cấu hình FreeRTOS (tóm tắt)

| Task Name | Chức năng | Ưu tiên | tham số|
|---|---|---:|---:|
| `vTaskBlink3Hz` | Nhấp nháy LED1 | 0 | &led1  |
| `vTaskBlink10Hz` | Nhấp nháy LED2 | 0 | &led2 |
| `vTaskBlink25Hz` | Nhấp nháy LED3 | 0 | &led3 |

Ghi chú: ưu tiên số lớn hơn = mức ưu tiên cao hơn.

---

## 4. Hình minh họa
![](img/anh.jpg)

---

## 5. Mã nguồn chính (tóm tắt)

1) Khai báo (ví dụ trong `Core/Inc/main.h`):

```c
#define LED1_PIN    GPIO_Pin_1
#define LED2_PIN    GPIO_Pin_2
#define LED3_PIN    GPIO_Pin_3
#define LED_PORT    GPIOA

```

Giải thích ngắn:
- `LED1_PIN`, `LED2_PIN`, `LED3_PIN`: chân LED PA1, PA2, PA3 tương ứng.

```c
static LedConfig_t led1 = {LED1_PIN, 3};   // 3 Hz
static LedConfig_t led2 = {LED2_PIN, 10};  // 10 Hz
static LedConfig_t led3 = {LED3_PIN, 25};  // 25 Hz

```
Tạo kiểu struct cho từng tham số đầu vào `led1` , `led2` , `led3`

2) Tạo task (ví dụ trong `main()`):

```c
xTaskCreate(vTaskBlink, "LED3Hz", 128, &led1, 1, NULL);
xTaskCreate(vTaskBlink, "LED10Hz", 128, &led2, 1, NULL);
xTaskCreate(vTaskBlink, "LED25Hz", 128, &led3, 1, NULL);
// tạo task kèm theo truyền tham số đầu vào
/* Sau khi tạo task xong gọi vTaskStartScheduler(); */
```
**Gọi hàm tạo task FreeRTOS: tham số theo thứ tự — hàm task, tên, kích thước stack, tham số truyền vào , độ ưu tiên (0), và con trỏ lưu handle (NULL = không lưu).**
Các task đều gọi chung 1 hàm xử lí task duy nhất

3) Task LED1 (3Hz), LED2 (10Hz) và LED3 (25Hz):

```c
void vTaskBlink(void *pvParameters) {
    LedConfig_t *led = (LedConfig_t *)pvParameters;
    TickType_t delayTicks = pdMS_TO_TICKS((1000 / led->frequency) / 2);

    while (1) {
        LED_PORT->ODR ^= led->pin;
        vTaskDelay(delayTicks);
    }
}
```
Lấy tham số đầu vào, tính delaytick và đảo pin

## 6. Source Code
#### Source code: [Mã nguồn chính](User/main.c)

- Video demo: https://drive.google.com/file/d/1TGZXjy8vQ2uARfhg47MrhXTECS0gZ88F/view?usp=sharing
---
- vieo test : https://drive.google.com/file/d/1Jk3x4ZHgunEwTGd3Nf3y2Wwb_NM6w1cB/view?usp=drive_link
---
## 7. Kết luận
- Chương trình cho thấy FreeRTOS giúp quản lý nhiều task song song hiệu quả.

Hướng phát triển: mở rộng điều khiển nhiều ngoại vi (motor, sensor), dùng Queue/Message để truyền dữ liệu giữa task, thêm giao thức lệnh phong phú hơn (ví dụ JSON hoặc lệnh có tham số).
