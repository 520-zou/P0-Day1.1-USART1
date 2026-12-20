# P0 — STM32 裸机串口命令行

## 目标
在 STM32 裸机上实现不丢字节的串口命令行，作为后续 TinyML 项目的调试接口。

## 硬件
STM32F103C8T6 + USB-TTL(CH340)

## 环境
Keil MDK 5（勾 Use MicroLIB、C99 Mode）+ STM32CubeMX

## 进度
- [x] USART1 115200 8N1
- [x] printf 重定向
- [x] 上电打印 [P0] boot ok
- [x] 环形缓冲（下午）
- [x] CLI 状态机
