# 能力矩阵

等级定义见 [AGENTS.md](../AGENTS.md)。

| 能力 | 目标等级 | 当前等级 | 证据 | 最近任务 |
|---|---:|---:|---|---|
| Python 基础 | L4 | L1 | 用户在菜鸟教程学过基础，没有实战应用 | 写一个读取 CSV、统计数据、画图、保存结果的脚本 |
| Git | L4 | L2 | 已完成本地仓库初始化、`.gitignore`、远端连接、GitHub 推送、分支提交与合并；用户偏好 VS Code 图形界面 | 用 VS Code 完成一次文档修改、暂存、提交、推送，并能解释背后的 Git 状态变化 |
| Linux / Ubuntu | L4 | L1-L2 | 嵌入式学习时安装 Ubuntu 并用于学习 C，没有项目经验 | 熟悉 shell、环境变量、包管理、进程查看，并在 Linux 编译运行 C 程序 |
| C++ 基础 | L4 | L1 | 用户自述基本了解，没有实战 | 类、STL、智能指针、CMake、调试 |
| C 语言基础 | L4-L5 | L3 | 已完成 C 协议解析器的状态检查、checksum、温度/IMU payload 解析和 7 个测试 case | 用 Git 记录项目，并继续补代码整理与构建脚本 |
| C 指针与内存模型 | L4-L5 | L2-L3 待验证 | Lesson 01 中 `const uint8_t *` 判断正确；已用输出参数写结构体；栈/堆、rodata/Flash、动态内存释放仍需补强 | 用代码验证指针、数组、内存分配和错误处理 |
| CMake | L3 | 未测 | 暂无 | 构建一个 C++ 小项目 |
| Docker | L3 | L0-L1 | 暂无 | 能运行 ROS 2 或 PyTorch 环境 |
| ROS 2 Topic/Service/Action | L4 | L0 | 用户明确未接触 ROS/ROS 2 | 写发布订阅、服务、Action 示例 |
| ROS 2 tf2 | L4 | L0 | 用户明确未接触 ROS/ROS 2 | 画出坐标树并发布 transform |
| rosbag / 日志 | L4 | L0 | 用户明确未接触 ROS/ROS 2 | 录制、回放、分析一次传感器数据 |
| 机器人坐标变换 | L4 | 未测 | 暂无 | 手算并用代码验证齐次变换 |
| 正逆运动学 | L3-L4 | 未测 | 暂无 | 机械臂二连杆 FK/IK 小实验 |
| PID / 控制基础 | L4 | 未测 | 专业背景可能相关 | 仿真小车速度控制 |
| 路径规划 | L3 | L0-L1 | 暂无 | 实现 A* 并可视化 |
| PyTorch 训练循环 | L4 | L0-L1 | 暂无 | 手写最小训练循环 |
| CNN / Transformer | L3 | L0-L1 | 暂无 | 能解释输入输出和训练流程 |
| 模仿学习 | L3 | L0 | 暂无 | 行为克隆小实验 |
| Diffusion Policy / ACT | L2-L3 | L0 | 暂无 | 先读论文和跑开源 demo |
| LLM Tool Calling | L4 | L0-L1 | 暂无 | 写一个工具调用任务编排器 |
| 状态机 / Behavior Tree | L4 | L0-L1 | 暂无 | 用状态机处理机器人任务失败 |
| 嵌入式传感器接入 | L4-L5 | L3 待验证 | 用户有 STM32 和摄像头；嵌入式学习背景 | 先用 C 协议解析器验证，再接 STM32 串口数据 |
| 面试表达 | L4 | L1-L2 | 暂无 | 每个项目写 STAR 和故障排查故事 |

## 近期验证顺序

1. C/Git 概念纠偏与项目验证。
2. Python 文件处理小练习。
3. Linux/Ubuntu 编译运行与命令行验证。
4. C++ 与 CMake 基础验证。
5. ROS 2 最小通信项目。
