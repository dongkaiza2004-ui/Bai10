# NHÓM 1 - HỆ THỐNG NHÚNG  
## BÁO CÁO BÀI TẬP 10

### Quản lí các task blink led

---

## 1. Mục tiêu
- Áp dụng FreeRTOS để quản lý nhiều task chạy song song.
---

## 2. Cấu hình phần cứng

| Chức năng | GPIO | Ghi chú |
|---|---:|---|
| LED1 | PA1 | Nhấp nháy 3Hz  |
| LED2 | PA2 | Nhấp nháy 10Hz |
| LED3 | PA3 | Nhấp nháy 25Hz |


Ba LED được điều khiển bởi ba task riêng biệt trong FreeRTOS.


## 3. Cấu hình FreeRTOS (tóm tắt)

| Task Name | Chức năng | Ưu tiên | Tần số |
|---|---|---:|---:|
| `vTaskBlink3Hz` | Nhấp nháy LED1 | 0 | 3Hz  |
| `vTaskBlink10Hz` | Nhấp nháy LED2 | 0 | 10Hz |
| `vTaskBlink25Hz` | Nhấp nháy LED3 | 0 | 25Hz |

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


2) Tạo task (ví dụ trong `main()`):

```c
xTaskCreate(vTaskBlink3Hz, "LED3Hz", 128, NULL, 0, NULL);
xTaskCreate(vTaskBlink10Hz, "LED10Hz", 128, NULL, 0, NULL);
xTaskCreate(vTaskBlink25Hz, "LED25Hz", 128, NULL, 0, NULL);

/* Sau khi tạo task xong gọi vTaskStartScheduler(); */
```
**Gọi hàm tạo task FreeRTOS: tham số theo thứ tự — hàm task, tên, kích thước stack, tham số truyền vào (NULL), độ ưu tiên (0), và con trỏ lưu handle (NULL = không lưu).**


3) Task LED1 (3Hz), LED2 (10Hz) và LED3 (25Hz):

```c
void vTaskBlink3Hz(void *pvParameters) {
	while (1) {
		// XOR bit trên Output Data Register de dao trang thái PIN
		LED_PORT->ODR ^= LED1_PIN; 
		
		// Delay 167ms -> Tong chu ky 334ms -> Tan so khoang 3 Hz
		vTaskDelay(pdMS_TO_TICKS(167)); 
	}
}
void vTaskBlink10Hz(void *pvParameters) {
	while (1) {
		LED_PORT->ODR ^= LED2_PIN;
		
		vTaskDelay(pdMS_TO_TICKS(50));
	}
}
void vTaskBlink25Hz(void *pvParameters) {
	while (1) {
		LED_PORT->ODR ^= LED3_PIN; 
		
		vTaskDelay(pdMS_TO_TICKS(20));
	}
}
```

---

## 6. Source Code
#### Source code: [Mã nguồn chính](User/main.c)

- Video demo: https://drive.google.com/file/d/1TGZXjy8vQ2uARfhg47MrhXTECS0gZ88F/view?usp=sharing
---
- Video test: https://drive.google.com/file/d/1Jk3x4ZHgunEwTGd3Nf3y2Wwb_NM6w1cB/view?usp=drive_link
---
## 7. Kết luận
- Chương trình cho thấy FreeRTOS giúp quản lý nhiều task song song hiệu quả.

Hướng phát triển: mở rộng điều khiển nhiều ngoại vi (motor, sensor), dùng Queue/Message để truyền dữ liệu giữa task, thêm giao thức lệnh phong phú hơn (ví dụ JSON hoặc lệnh có tham số).
