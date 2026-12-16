# 八轴电机控制模拟器

用 C++ 模拟八个电机轴的位置、使能、回零和报警状态。项目从命令行菜单迭代到 Qt Widgets 桌面界面，用于演示运动控制流程和报警互锁。

## 项目演进

| 版本 | 开发内容 | 查看代码 |
| --- | --- | --- |
| V1.0 · C++ 命令行版 | 用 `AxisStatus` 结构体和数组管理八个轴，通过菜单切换轴号，完成回零、正反向定步移动、软件限位和报警处理。 | [命令行源码](main.cpp) · [编译和操作说明](docs/console.md) |
| V2.0 · Qt Widgets 版 | 将命令行交互扩展为桌面界面，在同一窗口切换轴号、发送模拟运动指令并查看状态。移动前校验使能、回零、报警和软限位，使用 Qt Test 验证关键流程。 | [Qt 版源码和运行说明](https://github.com/zkz20001209-cpu/Motor-Controller-Simulator/tree/main/qt-widgets) · [验收测试](qt-widgets/tests/acceptance.cpp) |

## Qt 版运行界面

![Qt Widgets 八轴电机控制模拟器，1 号轴正向移动到 500 步](qt-widgets/docs/motion.png)

报警触发后，当前轴自动失能并清除回零状态。复位后需重新使能和回零，才能继续移动。[报警界面](qt-widgets/docs/alarm.png)

## 本地运行

- **命令行版**。在仓库根目录用 C++17 编译 `main.cpp`。[编译和操作说明](docs/console.md)
- **Qt Widgets 版**。用 Qt Creator 打开 `qt-widgets/CMakeLists.txt`，选择 Qt 6.5 或更新版本的桌面套件。[依赖和操作步骤](qt-widgets/README.md)
