# 2026-06-08 Lesson 02 代码审查：`parse_frame` 状态检查

## 验证结果

已使用以下命令编译当前代码：

```powershell
gcc -Wall -Wextra -Werror -I projects\c_sensor_parser\include projects\c_sensor_parser\src\parser.c projects\c_sensor_parser\src\main.c -o projects\c_sensor_parser\sensor_parser.exe
```

结果：编译通过。

当前运行结果：

```text
status = PARSE_ERR_NULL
```

原因：`main.c` 当前只调用了 `parse_frame(NULL, 0, &msg)`，因此返回空指针错误是正确的。

## 代码优点

- 检查顺序基本正确：先空指针，再最小长度，再访问帧头。
- `expected_len = 5 + payload_len` 正确，对应 header(2) + length(1) + type(1) + payload + checksum(1)。
- 能区分 `PARSE_ERR_NULL`、`PARSE_ERR_LENGTH`、`PARSE_ERR_HEADER`、`PARSE_ERR_CHECKSUM`、`PARSE_ERR_TYPE`。
- 已经加入了温度和 IMU 的 payload 长度检查，虽然这本来是 Lesson 03 内容，但方向正确。

## 需要修正

### 1. 删除无意义的 `(void)` 语句

当前代码：

```c
(void)frame;
(void)frame_len;
(void)out_msg;
```

这些语句通常用于“暂时未使用参数”时消除编译器警告。现在这些参数已经被实际使用，应该删除。它们不影响运行，但会误导读代码的人。

### 2. checksum 循环少算了 payload 最后一个字节

当前代码：

```c
for (size_t i = 2; i < 3 + payload_len; i++) {
    checksum += frame[i];
}
```

问题：

以温度帧 `payload_len = 2` 为例：

```text
index:  0   1   2    3     4        5        6
byte:   AA  55  LEN  TYPE  PAYLOAD0 PAYLOAD1 CHECKSUM
```

应参与校验的是 index 2 到 5。

但当前循环 `i < 3 + payload_len`，也就是 `i < 5`，只会加 index 2、3、4，漏掉 index 5。

推荐改法：

```c
for (size_t i = 2; i < frame_len - 1; i++) {
    checksum = (uint8_t)(checksum + frame[i]);
}
```

这表示从 `LEN` 一直加到 checksum 前一个字节。

## 下一步

用户需要亲手修改 `src/parser.c`：

1. 删除 3 行 `(void)`。
2. 把 checksum 循环改为 `i < frame_len - 1`。
3. 重新编译。
4. 开始补 `main.c` 中的合法温度帧和错误校验帧。

