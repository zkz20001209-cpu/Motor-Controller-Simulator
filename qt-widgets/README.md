# MotorSimulatorQt

使用 C++ 和 Qt Widgets 开发的八轴电机控制模拟器。通过一个窗口切换轴号、发送运动指令并查看各轴状态。

**前一版：C++17 命令行版（V1.0）** · [查看源码](../main.cpp) · [编译和操作说明](../docs/console.md)

![MotorSimulatorQt 运行界面，1 号轴正向移动至 500 步](docs/motion.png)

## 功能

- **八轴控制**。每个轴独立保存位置、使能、报警和回零状态。
- **回零与运动**。支持使能、失能、回零和正反向定步移动，软件限位为 −1000 至 +1000 步。
- **报警互锁**。触发报警后，当前轴立即失能并清除回零状态。复位后需要重新使能和回零。

## 如何使用

用 Qt Creator 打开 `CMakeLists.txt`，选择 Qt 6.5 或更新版本的 Desktop 套件，点击运行。套件需要包含 Qt Widgets 和 LinguistTools。

1. 在 **Axis** 中选择要操作的轴，点击 **Enable**，再点击 **Home** 将位置归零。
2. 选择 `forward` 或 `reverse`，在 **Speed** 和 **Step** 中输入正数，点击 **Move**。例如正向移动 500 步，再反向移动 200 步，最终位置为 300。
3. 点击 **TriggerAlarm** 可模拟当前轴报警。按 **ResetALarm** → **Enable** → **Home** 的顺序恢复运动。
