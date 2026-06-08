# Lesson 01 Task

## 目标

你先不要急着写完整代码，先把解析步骤写成自己的伪代码。

## 任务 1：解释函数签名

请用自己的话解释：

```c
ParseStatus parse_frame(
    const uint8_t *frame,
    size_t frame_len,
    SensorMessage *out_msg
);
```

重点回答：

- 为什么 `frame` 用 `const uint8_t *`？
- 为什么 `frame_len` 用 `size_t`？
- 为什么 `out_msg` 不加 `const`？
- 为什么返回 `ParseStatus`，而不是直接返回 `SensorMessage`？

## 任务 2：写伪代码

按下面格式补全：

```text
parse_frame(frame, frame_len, out_msg):
    如果 frame 或 out_msg 是空指针：
        返回 ...

    如果 frame_len 太短：
        返回 ...

    如果帧头不是 AA 55：
        返回 ...

    读取 payload_len
    读取 type

    如果总长度不匹配：
        返回 ...

    计算 checksum

    如果 checksum 不匹配：
        返回 ...

    如果 type 是温度：
        ...
    否则如果 type 是 IMU：
        ...
    否则：
        返回 ...

    返回 ...
```

## 任务 3：回答一个指针问题

在这个函数里：

```c
const uint8_t *frame
```

下面两件事哪个允许，哪个不允许？

```c
frame = frame + 1;
frame[0] = 0x00;
```

说明原因。

