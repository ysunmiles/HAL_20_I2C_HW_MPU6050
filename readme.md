# HAL_20_I2C_HW_MPU6050

## 项目简介

这是一个基于 STM32F103xB 的嵌入式项目，展示如何在 STM32 上使用硬件 I2C 驱动 MPU6050 6 轴运动传感器：

- MPU6050 6 轴运动传感器（加速度计 + 陀螺仪 + 温度传感器）

项目使用 STM32 HAL 库的 `HAL_I2C_Mem_Read/Write` 接口，通过硬件 I2C 与 MPU6050 通信，实现寄存器的读写操作。

主程序会：

- 初始化 GPIO
- 初始化硬件 I2C2
- 初始化 MPU6050
- 读取设备 ID
- 读取加速度、陀螺仪和温度数据
- 持续循环采集新数据

---

## 硬件连接

目标 MCU：STM32F103 系列

本工程使用硬件 I2C2 与 MPU6050 通信，GPIO 引脚定义如下：

- I2C2_SCL (PB10) -> MPU6050 SCL
- I2C2_SDA (PB11) -> MPU6050 SDA

MPU6050 I2C 从设备地址：**0x68**（对应 AD0 接地）

对应定义可见：

- [Core/Inc/i2c.h](Core/Inc/i2c.h)
- [Core/Src/i2c.c](Core/Src/i2c.c)

---

## 功能概述

### 1. MPU6050 驱动

使用 STM32 HAL 硬件 I2C 库实现以下功能：

- 通过 `HAL_I2C_Mem_Read/Write` 进行寄存器读写
- 初始化 MPU6050 相关寄存器
- 读取设备 ID（WHO_AM_I）
- 一次读取所有传感器数据（14 字节）：
  - 加速度值（AccX / AccY / AccZ，各 2 字节）
  - 温度值（Temp，2 字节）
  - 陀螺仪值（GyroX / GyroY / GyroZ，各 2 字节）

相关代码：

- [Core/Inc/MPU6050.h](Core/Inc/MPU6050.h)
- [Core/Src/MPU6050.c](Core/Src/MPU6050.c)
- [Core/Inc/MPU6050_Reg.h](Core/Inc/MPU6050_Reg.h)

### 2. 硬件 I2C 接口

基于 STM32 HAL 库提供的 I2C 抽象层：

- `HAL_I2C_Mem_Write()` - 写入寄存器
- `HAL_I2C_Mem_Read()` - 读取寄存器
- 内置超时处理和错误检测

相关代码：

- [Core/Inc/i2c.h](Core/Inc/i2c.h)
- [Core/Src/i2c.c](Core/Src/i2c.c)

---

## 项目结构

```text
HAL_20_I2C_HW_MPU6050/
├── CMakeLists.txt
├── CMakePresets.json
├── config.ioc
├── readme.md
├── startup_stm32f103xb.s
├── STM32F103XX_FLASH.ld
├── cmake/
│   ├── gcc-arm-none-eabi.cmake
│   ├── user_sources.cmake
│   └── stm32cubemx/
├── Core/
│   ├── Inc/
│   │   ├── main.h
│   │   ├── gpio.h
│   │   ├── i2c.h
│   │   ├── MPU6050.h
│   │   ├── MPU6050_Reg.h
│   │   ├── stm32f1xx_hal_conf.h
│   │   └── stm32f1xx_it.h
│   └── Src/
│       ├── main.c
│       ├── gpio.c
│       ├── i2c.c
│       ├── MPU6050.c
│       ├── stm32f1xx_it.c
│       ├── stm32f1xx_hal_msp.c
│       ├── syscalls.c
│       ├── sysmem.c
│       └── system_stm32f1xx.c
├── Drivers/
│   ├── CMSIS/
│   └── STM32F1xx_HAL_Driver/
└── build/
```

---

## 构建方式

本项目使用 CMake + Ninja 构建，适合 VS Code 中使用 CMake Tools 直接编译。

### 方式 1：VS Code + CMake Tools

1. 打开项目目录
2. 确认已安装 ARM GCC 工具链
3. 在 VS Code 中打开 CMake Tools
4. 选择 `Debug` 预设
5. 运行 Build

### 方式 2：命令行

```bash
cd d:/Electronics/HAL_Projects/HAL_19_I2C_SW_MPU6050
cmake --preset Debug
cmake --build --preset Debug
```

如果当前环境使用的是 STM32 Cube 的 `cube-cmake`，也可以直接用 Cube 提供的 CMake 工具链进行构建。

---

## 烧录方式

生成的固件可通过 ST-LINK 下载到 STM32 开发板中。

常见步骤：

1. 编译生成 ELF / HEX / BIN 文件
2. 使用 ST-LINK Utility、STM32CubeProgrammer 或 VS Code 扩展烧录
3. 上电运行
4. 通过调试器或 UART 串口输出查看 MPU6050 的设备 ID 和传感器数据

---

## 运行效果

程序启动后会依次：

1. 初始化硬件 I2C2
2. 初始化 MPU6050（配置采样率、滤波等）
3. 读取并验证设备 ID（WHO_AM_I = 0x68）
4. 定期读取传感器数据：
   - 加速度数据（AccX / AccY / AccZ）
   - 陀螺仪数据（GyroX / GyroY / GyroZ）
   - 温度数据（Temp）

如果连接正常，`MPU6050_GetID()` 应该返回 **0x68**。传感器数据可通过调试器查看或通过 UART 打印输出。

---

## 代码说明

本项目的核心是"硬件 I2C + HAL 库 + 传感器驱动"的组合方式，适合学习以下内容：

- MCU I2C 外设配置
- HAL 库 I2C 接口使用（`HAL_I2C_Mem_Read/Write`）
- 传感器寄存器地址和数据格式
- 多字节数据读取和格式转换
- 实时数据采集

### 核心 API

**写入单个寄存器：**
```c
uint8_t value = 0x00;
HAL_I2C_Mem_Write(&hi2c2, 0x68, PWR_MGMT_1, 1, &value, 1, HAL_MAX_DELAY);
```

**一次读取多个寄存器（连续地址）：**
```c
uint8_t data[14];  // 读取14字节数据
HAL_I2C_Mem_Read(&hi2c2, 0x68, ACCEL_XOUT_H, 1, data, 14, HAL_MAX_DELAY);
```

参数说明：
- `&hi2c2` - I2C 句柄（硬件 I2C2）
- `0x68` - 从设备地址
- `ACCEL_XOUT_H` - 寄存器地址
- `1` - 寄存器地址宽度（1 字节）
- `&value` / `data` - 数据缓冲区指针
- `1` / `14` - 要写入/读取的字节数
- `HAL_MAX_DELAY` - 超时时间

---

## 注意事项

- **地址参数**：`HAL_I2C_Mem_Read/Write` 的从设备地址需要是 **7 位地址**（0x68），HAL 库会自动处理读写位
- **缓冲区指针**：数据参数必须是指针（`uint8_t*`），不能直接传递值或字面常数
- **连续读取**：当读取连续地址的寄存器时，可以用一次 `Mem_Read` 调用多个字节，提高效率
- **I2C 时钟**：确保在 `config.ioc` 中正确配置了 I2C2 的时钟频率（通常 100kHz 或 400kHz）
- **上拉电阻**：I2C 总线需要外部上拉电阻（通常 4.7kΩ）
- **硬件 I2C vs 软件 I2C**：硬件 I2C 更稳定可靠，但对 GPIO 和时序不如软件 I2C 灵活

---

## 许可证

本项目用于学习和开发实验，具体许可证以仓库中实际文件声明为准。
