# Lesson 04 Task

## 目标

让 `parse_frame` 不只返回状态，还要真正把 payload 解析到 `out_msg`。

## 任务 1：解析温度数据

温度 payload 是 2 字节小端序 `int16_t`：

```text
TEMP_L TEMP_H
```

建议代码思路：

```c
int16_t temp = (int16_t)((uint16_t)frame[4] | ((uint16_t)frame[5] << 8));
out_msg->type = type;
out_msg->value_count = 1;
out_msg->values[0] = temp;
```

注意：

- `frame[4]` 是低字节。
- `frame[5]` 是高字节。
- 先转成 `uint16_t` 再移位，避免整型提升带来的困惑。

## 任务 2：解析 IMU 数据

IMU payload 是 6 字节小端序：

```text
AX_L AX_H AY_L AY_H AZ_L AZ_H
```

写入：

```c
out_msg->type = type;
out_msg->value_count = 3;
out_msg->values[0] = ax;
out_msg->values[1] = ay;
out_msg->values[2] = az;
```

## 任务 3：打印结果

在 `main.c` 中，如果 `status == PARSE_OK`，打印：

```text
type = ...
value_count = ...
values = ...
```

## 任务 4：补测试

至少补：

- 合法温度帧，检查输出 `2500`。
- 合法 IMU 帧，检查输出 3 个数。

