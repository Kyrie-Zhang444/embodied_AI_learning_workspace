# 2026-06-08 Lesson 04 评估：payload 解析与输出参数

## 验证命令

```powershell
gcc -Wall -Wextra -Werror -I projects\c_sensor_parser\include projects\c_sensor_parser\src\parser.c projects\c_sensor_parser\src\main.c -o projects\c_sensor_parser\sensor_parser.exe
```

编译结果：通过。

运行命令：

```powershell
.\projects\c_sensor_parser\sensor_parser.exe
```

运行结果：

```text
status = PARSE_OK
type = 1, value_count = 1, values = [2500]
status = PARSE_ERR_CHECKSUM
status = PARSE_OK
type = 2, value_count = 3, values = [1, 2, 3]
status = PARSE_ERR_HEADER
```

## 本次完成

- 温度 payload 已按小端序解析为 `int16_t`。
- IMU payload 已按小端序解析为 3 个 `int16_t`。
- 成功路径已写入 `out_msg->type`、`out_msg->value_count`、`out_msg->values`。
- `main.c` 已打印解析出的温度和 IMU 数值。
- 测试帧已改为 `static const`，避免文件级变量暴露到其他编译单元。

## 发现并修正的问题

### IMU checksum 错误

用户初版 IMU 帧：

```c
0x06, 0x02, 0x01, 0x00, 0x02, 0x00, 0x03, 0x00, 0x0C
```

正确 checksum：

```text
06 + 02 + 01 + 00 + 02 + 00 + 03 + 00 = 0E
```

已将最后一字节修正为：

```c
0x0E
```

## 代码能力判断

本节说明用户已经能完成：

- 按协议索引读取字段。
- 使用位运算组合小端序 `int16_t`。
- 用输出参数返回解析数据。
- 构造基本合法帧和错误帧。
- 通过编译和运行结果验证代码。

当前仍需补强：

- 测试组织能力：case 名称、期望值、实际值、通过状态应更系统。
- 错误路径覆盖：还缺 bad length、unknown type、null pointer 等。
- 代码整理能力：去掉过时 TODO、抽取打印函数、统一格式。

## 下一步

进入 Lesson 05：

- 补全 bad length、unknown type、null pointer 测试。
- 把重复打印逻辑抽成 `run_case`。
- 更新 `tests/test_cases.md`。

