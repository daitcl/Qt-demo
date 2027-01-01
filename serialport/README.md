# Qt6 多线程串口通信 Demo（serialport）

一个基于 **Qt 6** 的多线程串口通信示例项目，展示如何将串口操作封装到独立工作线程，并通过信号槽机制实现线程安全、高内聚低耦合的串口通信架构，同时附带一个简易的串口调试助手界面。

相关工程：[QtSerial](../QtSerial)（Qt5 串口上位机）、[boost-asio-serial](../boost-asio-serial)（沿用相同 SerialWorker / SerialManager 思路的 Boost.Asio 版本）。

## 功能特点

- **多线程隔离**：串口读写完全运行在独立工作线程，不阻塞 GUI
- **线程安全接口**：通过 `SerialManager` 提供信号驱动的异步接口，可在任意线程安全调用
- **智能接收聚合**：利用定时器延迟聚合数据包（默认 100 ms），减少界面刷新频率并缓解粘包问题，带 10 MiB 缓冲上限保护
- **完整状态反馈**：打开 / 关闭 / 错误等信号实时通知上层
- **串口调试助手**：
  - 启动时自动枚举系统可用串口
  - 支持波特率、数据位、校验位、停止位配置（默认 9600 / 8 / N / 1）
  - 文本与十六进制两种发送 / 显示模式，十六进制输入实时格式化
  - 时间戳、自动换行等可选显示功能
  - 定时发送、清空收发区域

## 架构设计

```text
┌─────────────┐      signals/slots      ┌─────────────────┐
│   Widget     │ ◄──────────────────────► │ SerialManager    │
│  (GUI 线程)  │                         │ (主线程，管理类)  │
└─────────────┘                         └────────┬────────┘
                                                  │
                                        moveToThread + 信号槽连接
                                                  │
                                        ┌─────────▼────────┐
                                        │  SerialWorker    │
                                        │ (工作线程)        │
                                        │  QSerialPort     │
                                        │  QTimer (聚合)   │
                                        └──────────────────┘
```

- **SerialWorker**：封装 `QSerialPort` 全部操作，包括打开 / 关闭、读写、错误处理及接收延迟聚合。
- **SerialManager**：负责将 `SerialWorker` 移至 `QThread`，对外提供异步接口，并转发工作对象的状态信号。
- **Widget**：简易调试助手界面，展示如何使用 `SerialManager` 进行串口控制及数据收发。

## 环境要求

- Qt 6.7 或更高版本（含 **Qt SerialPort** 模块；界面用到了 Qt 6.7 引入的 `QCheckBox::checkStateChanged`）
- 支持 C++17 的编译器（如 MSVC 2019+、GCC 9+、Clang 10+）
- CMake 3.16+ 或 qmake
- CMake 构建还需要 Qt 的 **LinguistTools** 模块（`qt_add_translations` 用于处理翻译文件）

## 构建

```bash
git clone https://github.com/daitcl/Qt-demo.git
cd Qt-demo/serialport

# 使用 CMake
cmake -S . -B build -DCMAKE_PREFIX_PATH=/path/to/Qt6
cmake --build build

# 或使用 qmake
qmake serialport.pro
make   # 或 nmake / jom / mingw32-make
```

`CMAKE_PREFIX_PATH` 指向 Qt 6 套件目录，例如 Windows 下 `D:/Qt/6.12.1/mingw_64`。构建产物为 `serialport`（Windows 下为 `serialport.exe`）。已用 Qt 6.12.1 + MinGW 15.1 验证 CMake 与 qmake 两种方式均可构建。

## 使用说明

1. 启动程序后会自动枚举当前可用串口，在串口号下拉框中选择目标串口。
2. 配置波特率、数据位、校验位、停止位（默认 9600 / 8 / N / 1）。
3. 点击 **打开串口**，按钮变为 **关闭串口** 即表示连接成功。
4. 在发送区输入文本，或勾选 **16进制** 输入十六进制字节（支持空格分隔）。
5. 点击 **发送数据**，数据将通过工作线程发出；接收到的数据会显示在接收区。
6. 可启用 **时间戳**、**自动换行**、接收区 **16进制** 显示等选项。
7. 勾选 **定时发送** 并设置间隔，实现周期发送。

## 目录结构

```text
serialport/
├── CMakeLists.txt          // CMake 构建脚本
├── serialport.pro          // qmake 工程文件
├── main.cpp
├── widget.h / widget.cpp   // 主界面
├── widget.ui               // Qt Designer 界面文件
├── serialport_zh_CN.ts     // 翻译文件
├── serial/
│   ├── serialworker.h / .cpp
│   └── serialmanager.h / .cpp
└── README.md
```

## 核心代码片段

### 接收聚合（SerialWorker）

```cpp
void SerialWorker::onReadyRead() {
    m_buffer.append(m_serial->readAll());
    constexpr int MAX_BUFFER_SIZE = 10 * 1024 * 1024;
    if (m_buffer.size() > MAX_BUFFER_SIZE) flushBuffer();
    if (m_receiveDelay == 0) flushBuffer();
    else m_delayTimer->start(m_receiveDelay);
}

void SerialWorker::flushBuffer() {
    if (m_buffer.isEmpty()) return;
    emit dataReceived(m_buffer);
    m_buffer.clear();
}
```

### 异步接口（SerialManager）

```cpp
void SerialManager::open(const SerialConfig &config) {
    emit requestOpen(config); // 跨线程信号触发 SerialWorker::open
}

void SerialManager::sendData(const QByteArray &data) {
    emit requestSendData(data);
}
```

## 注意事项

- 关闭程序时，`SerialManager` 析构会安全退出工作线程并释放资源。
- 十六进制发送模式下，请确保输入偶数个有效十六进制字符（可含空格）。
- 如果运行时提示找不到串口库，请检查 Qt Serial Port 模块是否正确安装。

## 许可证

本项目基于 [MIT License](../LICENSE) 开源（[中文参考译文](../LICENSE.zh-CN.md)）。
