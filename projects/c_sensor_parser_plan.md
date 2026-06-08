# C 语言模拟传感器二进制协议解析器

## 项目定位

这是进入具身智能主线前的第一个验证项目。

它不只是 C 语言练习，而是在为后续链路铺路：

```text
STM32 / 传感器
  -> 二进制协议
  -> 上位机解析
  -> ROS 2 topic
  -> rosbag / 可视化
  -> 机器人系统或具身 Agent 调用
```

## 项目目标

实现一个 C 语言解析器，能从字节流中解析模拟传感器数据帧。

## 协议初版

```text
Byte 0: 0xAA
Byte 1: 0x55
Byte 2: payload length
Byte 3: message type
Byte 4...N: payload
Last byte: checksum
```

校验规则：

```text
checksum = 从 Byte 2 到 payload 最后一个字节的累加和低 8 位
```

## 消息类型

第一版只实现两个类型：

| 类型 | 含义 | payload |
|---|---|---|
| `0x01` | 温度数据 | `int16_t temperature_x100` |
| `0x02` | 简化 IMU 数据 | `int16_t ax, ay, az` |

## 必须覆盖的 C 语言能力

- `uint8_t`、`int16_t` 等固定宽度类型。
- 结构体。
- 指针。
- 数组。
- 函数拆分。
- `const` 指针参数。
- 错误码。
- 边界检查。

## 解析结果结构体

建议：

```c
typedef enum {
    PARSE_OK = 0,
    PARSE_ERR_HEADER,
    PARSE_ERR_LENGTH,
    PARSE_ERR_CHECKSUM,
    PARSE_ERR_TYPE
} ParseStatus;

typedef struct {
    uint8_t type;
    int16_t values[3];
    uint8_t value_count;
} SensorMessage;
```

## 文件结构

建议后续创建：

```text
projects/c_sensor_parser/
  README.md
  include/
    parser.h
  src/
    parser.c
    main.c
  tests/
    test_cases.md
```

## 第一版验收标准

- 能解析 1 帧温度数据。
- 能解析 1 帧 IMU 数据。
- 能识别错误帧头。
- 能识别长度错误。
- 能识别校验失败。
- 程序输出清晰日志。

## 面试表达目标

完成后你应该能这样介绍：

> 我做了一个模拟传感器二进制协议解析器，用 C 语言实现帧头搜索、长度检查、payload 解析和校验失败处理。这个项目是为了后续把 STM32 采集到的数据桥接到 ROS 2。它让我重新验证了指针、结构体、数组、固定宽度整数和错误处理这些嵌入式 C 的基础能力。

