# Lesson 02 Task

## 目标

实现 `parse_frame` 的第一版状态检查。

本节先不要解析温度和 IMU 的具体数值，只把“这帧是否合法”判断出来。

## 需要实现的检查

在 `src/parser.c` 中完成：

1. 如果 `frame == NULL` 或 `out_msg == NULL`，返回 `PARSE_ERR_NULL`。
2. 如果 `frame_len < 5`，返回 `PARSE_ERR_LENGTH`。
3. 如果帧头不是 `0xAA 0x55`，返回 `PARSE_ERR_HEADER`。
4. 读取 `payload_len = frame[2]`。
5. 计算 `expected_len = 2 + 1 + 1 + payload_len + 1`。
6. 如果 `frame_len != expected_len`，返回 `PARSE_ERR_LENGTH`。
7. 计算校验和。
8. 如果校验和不匹配，返回 `PARSE_ERR_CHECKSUM`。
9. 如果以上都通过，暂时返回 `PARSE_OK`。

## 长度公式

```text
expected_len = header(2) + length(1) + type(1) + payload_len + checksum(1)
```

也就是：

```c
size_t expected_len = 2 + 1 + 1 + payload_len + 1;
```

## 校验范围

校验和从 `frame[2]` 开始，到 payload 的最后一个字节结束。

```text
AA 55 LEN TYPE PAYLOAD... CHECKSUM
      ^                ^
      |________________|
        参与校验
```

代码提示：

```c
uint8_t checksum = 0;
for (size_t i = 2; i < frame_len - 1; ++i) {
    checksum = (uint8_t)(checksum + frame[i]);
}
```

然后比较：

```c
if (checksum != frame[frame_len - 1]) {
    return PARSE_ERR_CHECKSUM;
}
```

## 本节不要做的事

先不要写：

- 温度 payload 解析。
- IMU payload 解析。
- `out_msg->values[...]` 赋值。

这些放到 Lesson 03。

