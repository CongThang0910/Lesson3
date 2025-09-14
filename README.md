# STM32 - External Interrupt & Timer LED Blinking

## Mô tả
Dự án này minh họa:
- **Ngắt ngoài (EXTI0)** trên chân PA0: khi nhấn nút, LED PC13 sẽ **đảo trạng thái**.
- **Timer TIM2** được cấu hình để tạo ngắt mỗi **500ms**, nhấp nháy LED PA5 với chu kỳ **1Hz (1 giây)**.

Kết quả:  
- LED PC13 thay đổi trạng thái mỗi lần nhấn nút.  
- LED PA5 nhấp nháy đều đặn với tần số 1Hz, **không bị ảnh hưởng bởi việc nhấn nút**.

---

## Yêu cầu phần cứng
- STM32F103C8T6 (hoặc board STM32 tương tự).  
- 1 nút nhấn nối vào **PA0** (kéo lên VCC bằng điện trở, nhấn xuống GND).  
- LED nối vào **PA5** và **PC13**.  
- ST-Link để nạp chương trình.  

---

## Cấu hình
- **EXTI0**: Kích hoạt khi nhấn nút (mức xuống, Falling Edge).  
- **TIM2**:  
  - Prescaler: 7200 - 1  
  - Period: 5000 - 1  
  - Tạo ngắt mỗi 500ms → LED nhấp nháy 1Hz.  
