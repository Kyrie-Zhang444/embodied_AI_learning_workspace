# Lesson 03 Task

## 目标

修正 Lesson 02 的 checksum bug，并在 `main.c` 中构造测试帧。

## 任务 1：修正 `parser.c`

修改两处：

1. 删除以下 3 行：

```c
(void)frame;
(void)frame_len;
(void)out_msg;
```

2. 把 checksum 循环改成：

```c
for (size_t i = 2; i < frame_len - 1; i++) {
    checksum = (uint8_t)(checksum + frame[i]);
}
```

## 任务 2：构造合法温度帧

温度帧格式：

```text
AA 55 02 01 TEMP_L TEMP_H CHECKSUM
```

例如温度值 `2500` 表示 `25.00` 摄氏度。

`2500` 的十六进制是 `0x09C4`。

如果按小端序放入 payload：

```text
TEMP_L = C4
TEMP_H = 09
```

checksum 计算：

```text
02 + 01 + C4 + 09 = D0
```

所以合法温度帧是：

```c
uint8_t valid_temp[] = {0xAA, 0x55, 0x02, 0x01, 0xC4, 0x09, 0xD0};
```

## 任务 3：构造错误校验帧

把最后一个字节故意写错：

```c
uint8_t bad_checksum[] = {0xAA, 0x55, 0x02, 0x01, 0xC4, 0x09, 0x00};
```

## 任务 4：运行并记录

在 `main.c` 中分别调用：

- `parse_frame(valid_temp, sizeof(valid_temp), &msg)`
- `parse_frame(bad_checksum, sizeof(bad_checksum), &msg)`

预期：

- 合法温度帧返回 `PARSE_OK`。
- 错误校验帧返回 `PARSE_ERR_CHECKSUM`。

把结果填到 `tests/test_cases.md`。

