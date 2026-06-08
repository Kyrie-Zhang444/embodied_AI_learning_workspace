# 2026-06-08 Lesson 03 评估：测试帧构造与运行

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
status = PARSE_ERR_CHECKSUM
```

## 本次完成

- `parser.c` 中已删除无意义的 `(void)` 参数占位。
- checksum 循环已改为 `i < frame_len - 1`，能覆盖 payload 的最后一个字节。
- `main.c` 已构造合法温度帧。
- `main.c` 已构造错误 checksum 温度帧。
- 程序运行结果符合预期。

## 修正过的问题

用户最初写成：

```c
bad-checksum_temp_frame
```

这是非法 C 标识符。`-` 会被解析成减号运算符。已修正为：

```c
bad_checksum_temp_frame
```

标识符规则：

- 可包含字母、数字、下划线。
- 不能以数字开头。
- 不能包含 `-`。

## 仍需改进

- `valid_temp_frame` 和 `bad_checksum_temp_frame` 是文件级全局变量，建议后续改成 `static const`，限制在当前文件内部使用。
- `main.c` 当前打印两行相同前缀 `status = ...`，后续应增加 case 名称，便于测试结果阅读。
- `test_cases.md` 目前只填了两个 case，后续还要补 valid imu、bad header、bad length。
- `parse_frame` 当前只判断类型和 payload 长度，还没有真正把温度或 IMU 值写入 `out_msg`，这属于 Lesson 04。

## 下一步

进入 Lesson 04：

- 解析温度 payload。
- 解析 IMU payload。
- 写入 `out_msg->type`、`out_msg->value_count`、`out_msg->values`。
- 在 `main.c` 打印解析出的数值。

