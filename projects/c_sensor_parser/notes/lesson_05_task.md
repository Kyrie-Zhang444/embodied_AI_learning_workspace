# Lesson 05 Task

## 目标

补全错误路径测试，并整理 `main.c` 的重复打印逻辑。

## 任务 1：补测试帧

至少增加 3 个 case：

### null pointer

```c
parse_frame(NULL, 0, &msg)
```

预期：

```text
PARSE_ERR_NULL
```

### bad length

例子：payload length 写成 3，但实际 payload 只有 2 字节。

```c
static const uint8_t bad_length_frame[] = {
    0xAA, 0x55, 0x03, 0x01, 0xC4, 0x09, 0xD1
};
```

预期：

```text
PARSE_ERR_LENGTH
```

注意：这里 frame 总长度是 7，但 length 字段声称 payload 是 3，所以 expected_len 是 8。

### unknown type

例子：

```c
static const uint8_t unknown_type_frame[] = {
    0xAA, 0x55, 0x00, 0x99, 0x99
};
```

预期：

```text
PARSE_ERR_TYPE
```

checksum 计算：

```text
00 + 99 = 99
```

## 任务 2：抽取 `run_case`

当前 `main.c` 中多次重复：

```c
status = parse_frame(...);
if (status == PARSE_OK) {
    ...
} else {
    ...
}
```

尝试写一个函数：

```c
static void run_case(const char *name, const uint8_t *frame, size_t frame_len) {
    SensorMessage msg = {0};
    ParseStatus status = parse_frame(frame, frame_len, &msg);
    printf("[%s] status = %s\n", name, status_to_string(status));
    if (status == PARSE_OK) {
        printf("  type = %u, value_count = %u, values =", msg.type, msg.value_count);
        for (uint8_t i = 0; i < msg.value_count; ++i) {
            printf(" %d", msg.values[i]);
        }
        printf("\n");
    }
}
```

## 任务 3：更新测试表

把所有 case 的 Input、Expected、Actual、Pass 写进：

```text
projects/c_sensor_parser/tests/test_cases.md
```

