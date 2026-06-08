# 2026-06-08 Lesson 05 评估：错误路径测试与 `run_case`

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
[Null Pointer] status = PARSE_ERR_NULL
[Valid Temperature Frame] status = PARSE_OK
  type = 1, value_count = 1, values = [2500]
[Valid IMU Frame] status = PARSE_OK
  type = 2, value_count = 3, values = [1, 2, 3]
[Bad Header Frame] status = PARSE_ERR_HEADER
[Bad Length Frame] status = PARSE_ERR_LENGTH
[Bad Checksum Frame] status = PARSE_ERR_CHECKSUM
[Unknown Type Frame] status = PARSE_ERR_TYPE
```

## 本次完成

- 增加了 `run_case`，把重复的 parse/print 逻辑抽出来。
- 增加了 null pointer 测试。
- 增加了 bad length 测试。
- 增加了 unknown type 测试。
- 保留了 valid temperature、valid imu、bad header、bad checksum 测试。
- 7 个 case 全部符合预期。

## 修正过的问题

### 1. C 标识符非法

用户初版写成：

```c
static const uint8_t bad-length frame[] = {
```

问题：

- C 变量名不能包含 `-`。
- 变量名不能包含空格。

已修正为：

```c
static const uint8_t bad_length_frame[] = {
```

### 2. 缺少数组定义分号

用户初版 `bad_length_frame` 数组末尾缺少 `;`。

已补齐：

```c
};
```

### 3. 重复测试逻辑未删除

用户已写出 `run_case`，但 `main` 中仍保留了上一阶段的大段重复 `parse_frame` 调用。

已整理为：

```c
int main(void) {
    run_case("Null Pointer", NULL, 0);
    run_case("Valid Temperature Frame", valid_temp_frame, sizeof(valid_temp_frame));
    run_case("Valid IMU Frame", valid_imu_frame, sizeof(valid_imu_frame));
    run_case("Bad Header Frame", bad_header_frame, sizeof(bad_header_frame));
    run_case("Bad Length Frame", bad_length_frame, sizeof(bad_length_frame));
    run_case("Bad Checksum Frame", bad_checksum_temp_frame, sizeof(bad_checksum_temp_frame));
    run_case("Unknown Type Frame", unknown_type_frame, sizeof(unknown_type_frame));

    return 0;
}
```

## 能力判断

本节说明用户已经具备：

- 能按测试目标构造多组二进制帧。
- 能用严格编译错误定位 C 标识符和语法问题。
- 能理解错误路径测试的重要性。
- 能开始把重复逻辑抽成函数。

当前仍需补强：

- 独立根据编译器错误定位到非法标识符。
- 更规范地清理旧代码和 TODO。
- 用 Git 记录一次完整代码迭代。

## 下一步

进入 Git 工作流验证：

- 增加 `.gitignore`，排除 `*.exe` 等构建产物。
- 初始化 Git 仓库。
- 提交当前学习工程。
- 建立分支，完成一次小修改，再合并。

