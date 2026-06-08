# 2026-06-08 Lesson 01 评估：`parse_frame` 签名与伪代码

## 总体判断

用户已经能正确理解 `const uint8_t *frame` 的核心含义：指针变量本身可以移动，但不能通过它修改指向的数据。`out_msg` 不加 `const` 的理解也正确。当前需要补齐的是：

- `size_t` 是什么，以及为什么适合表示缓冲区长度。
- `ParseStatus` 的作用是表达解析成功或失败原因，而 `SensorMessage` 通过输出参数返回。
- 长度错误应返回 `PARSE_ERR_LENGTH`，未知类型应返回 `PARSE_ERR_TYPE`。
- 当前枚举中没有 `PARSE_UNKNOWN`，不能返回未定义的错误码。

## 任务 1：函数签名

函数：

```c
ParseStatus parse_frame(
    const uint8_t *frame,
    size_t frame_len,
    SensorMessage *out_msg
);
```

### `const uint8_t *frame`

用户回答：

- 这是一个指向常量的指针。
- 指针可以改变，指向的内容不能改变。
- `uint8_t` 是指向的数据类型。

评估：基本正确。

更准确表达：

- `frame` 指向一段只读输入字节缓冲区。
- `uint8_t` 表示每个元素是 8 位无符号整数，适合表达原始二进制协议字节。
- `const` 表示解析函数承诺不修改输入数据。

### `size_t frame_len`

用户回答：

- 猜测是协议长度，但不理解为什么用 `size_t`。

评估：需要补强。

更准确表达：

- `frame_len` 是当前传入缓冲区的实际字节数，不是协议类型本身的长度。
- `size_t` 是 C 标准库中用于表示对象大小、数组下标、内存长度的无符号整数类型。
- `sizeof(...)` 的结果类型就是 `size_t`。
- `size_t` 在 `<stddef.h>` 中定义，本项目的 `parser.h` 已经包含：

```c
#include <stddef.h>
```

为什么不用 `int`：

- 长度不应该为负数。
- 不同平台上内存和数组大小可能超过 `int` 能表示的范围。
- C 标准库函数如 `memcpy`、`strlen` 等也使用 `size_t` 表示长度。

### `SensorMessage *out_msg`

用户回答：

- 不加 `const` 是因为结构体中的数据需要改变。

评估：正确。

更准确表达：

- `out_msg` 是输出参数。
- `parse_frame` 成功后会把解析出的消息类型、数值个数和数值写入 `*out_msg`。
- 所以不能写成 `const SensorMessage *out_msg`。

### 返回 `ParseStatus`

用户回答：

- 返回枚举类型；`SensorMessage` 是结构体，二者不是一回事。

评估：方向正确，但原因还可以更工程化。

更准确表达：

- 返回 `ParseStatus` 是为了告诉调用者解析是否成功，以及失败原因是什么。
- `SensorMessage` 通过 `out_msg` 输出。
- 这种写法能同时返回“状态”和“数据”。

常见模式：

```c
status = parse_frame(frame, len, &msg);
if (status == PARSE_OK) {
    // 使用 msg
} else {
    // 根据 status 处理错误
}
```

## 任务 2：伪代码

用户写对的部分：

- 空指针返回 `PARSE_ERR_NULL`。
- 太短返回 `PARSE_ERR_LENGTH`。
- 帧头错误返回 `PARSE_ERR_HEADER`。
- 校验失败返回 `PARSE_ERR_CHECKSUM`。

需要纠正：

- 总长度不匹配应该返回 `PARSE_ERR_LENGTH`，不是 `PARSE_ERR_TYPE`。
- 未知消息类型应该返回 `PARSE_ERR_TYPE`。
- 枚举中没有 `PARSE_UNKNOWN`，不能返回它。

推荐伪代码：

```text
parse_frame(frame, frame_len, out_msg):
    如果 frame 或 out_msg 是空指针：
        返回 PARSE_ERR_NULL

    如果 frame_len < 5：
        返回 PARSE_ERR_LENGTH

    如果 frame[0] != 0xAA 或 frame[1] != 0x55：
        返回 PARSE_ERR_HEADER

    payload_len = frame[2]
    type = frame[3]

    expected_len = 2 + 1 + 1 + payload_len + 1
    如果 frame_len != expected_len：
        返回 PARSE_ERR_LENGTH

    checksum = 从 frame[2] 累加到 frame[3 + payload_len]
    如果 checksum != frame[frame_len - 1]：
        返回 PARSE_ERR_CHECKSUM

    如果 type == SENSOR_TYPE_TEMPERATURE：
        如果 payload_len != 2：
            返回 PARSE_ERR_LENGTH
        解析 1 个 int16_t
        写入 out_msg
        返回 PARSE_OK

    如果 type == SENSOR_TYPE_IMU：
        如果 payload_len != 6：
            返回 PARSE_ERR_LENGTH
        解析 3 个 int16_t
        写入 out_msg
        返回 PARSE_OK

    返回 PARSE_ERR_TYPE
```

## 任务 3：指针判断

用户回答：

```c
frame = frame + 1;   // 允许
frame[0] = 0x00;     // 不允许
```

评估：正确。

原因：

- `const uint8_t *frame` 中，`const` 修饰的是 `frame` 指向的数据，不是指针变量 `frame` 本身。
- 所以可以移动指针。
- 但不能通过这个指针修改输入缓冲区内容。

## 下一步

进入 Lesson 02：实现 `parse_frame` 的最小版本。

只实现：

- 空指针检查。
- 最小长度检查。
- 帧头检查。
- 总长度检查。
- 校验和检查。

先不要解析温度和 IMU 的具体数值，等状态检查全部正确后再加。

