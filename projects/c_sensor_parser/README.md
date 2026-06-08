# C Sensor Parser

这个项目用于练习嵌入式 C 的核心能力，并为后续 `STM32 -> 上位机 -> ROS 2 topic` 做准备。

## 当前阶段

阶段 1：只实现单帧解析，不处理连续字节流。

输入是一帧完整数据：

```text
AA 55 LEN TYPE PAYLOAD... CHECKSUM
```

## 协议

| 字节 | 含义 |
|---|---|
| Byte 0 | `0xAA` |
| Byte 1 | `0x55` |
| Byte 2 | payload length |
| Byte 3 | message type |
| Byte 4... | payload |
| Last | checksum |

校验：

```text
checksum = Byte2 到 payload 最后一个字节的累加和低 8 位
```

## 第一版目标

- 能解析温度帧：`type = 0x01`，payload 是 1 个 `int16_t`。
- 能解析 IMU 帧：`type = 0x02`，payload 是 3 个 `int16_t`。
- 能识别帧头错误、长度错误、校验错误、类型错误。

## 你要先完成

1. 阅读 `include/parser.h`。
2. 在 `src/parser.c` 里实现 `parse_frame`。
3. 在 `src/main.c` 里构造 2 个合法帧和 3 个错误帧。
4. 把运行结果写到 `tests/test_cases.md`。

## 当前课程进度

- Lesson 01：函数签名、伪代码、`const uint8_t *` 指针语义。已完成口头回答，详见 `records/assessments/2026-06-08_lesson_01_parse_frame_review.md`。
- Lesson 02：实现 `parse_frame` 的第一版状态检查，已完成。
- Lesson 03：修正 checksum 循环并构造温度测试帧，已通过 `PARSE_OK` 和 `PARSE_ERR_CHECKSUM` 两个测试，详见 `records/assessments/2026-06-08_lesson_03_test_frame_review.md`。
- Lesson 04：解析温度和 IMU payload，已通过温度 `2500` 和 IMU `[1, 2, 3]` 输出验证，详见 `records/assessments/2026-06-08_lesson_04_payload_parse_review.md`。
- Lesson 05：补全错误路径测试并整理 `main.c`，7 个 case 全部通过，详见 `records/assessments/2026-06-08_lesson_05_error_path_review.md`。
