# VS Code Git 工作流

本工程后续默认使用 VS Code 图形界面完成 Git 操作，命令行只用于确认状态和排错。

## 核心原则

VS Code 的按钮不是另一套系统，它本质上仍然在执行 Git 操作：

| VS Code 操作 | Git 概念 |
|---|---|
| Source Control 中看到修改 | 工作区有改动 |
| 点击 `+` 暂存文件 | `git add` |
| 输入 message 并 Commit | `git commit` |
| Sync / Push | `git push` |
| Pull | `git pull` |
| 创建分支 | `git switch -c branch_name` |
| 切换分支 | `git switch branch_name` |
| 合并分支 | `git merge branch_name` |

学习时重点不是背命令，而是理解这些按钮背后的状态变化：

```text
工作区 -> 暂存区 -> 本地仓库 -> 远端仓库
```

## 日常推荐流程

1. 在 VS Code Source Control 面板查看修改文件。
2. 点开 diff，确认自己改了什么。
3. 暂存需要提交的文件。
4. 写清楚 commit message。
5. 点击 Commit。
6. 点击 Sync / Push 上传到 GitHub。
7. 必要时用终端确认：

```powershell
git status --short --branch
git log --oneline --graph --decorate --all -5
```

## 提交信息建议

提交信息应该说清楚“这次改动做了什么”。

示例：

```text
Record Git push workflow lesson
Add C sensor parser checksum tests
Document VS Code Git workflow
Fix IMU checksum test frame
```

不要长期使用太泛的提交信息，例如：

```text
update
test
AI_learning
修改
```

## 当前偏好

用户更喜欢在 VS Code 中手动点击提交和推送。后续教学中：

- 优先指导 VS Code 图形界面操作。
- 只在需要排错、验证提交图、查看远端关系时使用命令行。
- 不强迫用户用命令行完成常规提交。

