# QtSerial — Qt 串口上位机

《Qt5 串口上位机实战：从零写一个串口助手》系列配套源码，基于 Qt Widgets + QSerialPort 实现的串口助手。

相关工程：[serialport](../serialport)（Qt6 多线程串口 Demo）、[boost-asio-serial](../boost-asio-serial)（Boost.Asio 串口 Demo）。

## 功能

- 自动枚举当前可用串口（QSerialPortInfo），支持手动刷新
- 配置并打开 / 关闭串口：波特率、数据位、校验位、停止位（流控界面预留，默认无流控）
- 文本与 HEX 模式收发，支持自动换行、发送新行、时间戳
- 字符编码转换：ASCII、UTF-8、UTF-16、GBK、Big5、Shift-JIS
- 定时发送（可设置周期）
- 接收区内容保存到文件、清空接收区
- 串口操作在子线程（QThread）中执行，避免阻塞界面

## 文件说明

| 文件 | 说明 |
| --- | --- |
| `main.cpp` | 程序入口 |
| `mainwidget.h` / `mainwidget.cpp` / `mainwidget.ui` | 主窗口界面与交互逻辑 |
| `serial.h` / `serial.cpp` | 串口底层封装（打开、关闭、收发） |
| `SerialInfo.h` | 串口配置结构体 `Sinfo` |
| `codetype.h` / `codetype.cpp` | 收发数据编码转换 |
| `QtSerial.pro` | qmake 工程文件 |
| `CMakeLists.txt` | CMake 工程文件 |

## 构建

需要 Qt SerialPort 模块（Qt 5.12–5.15 或 Qt 6）和支持 C++17 的编译器。Qt 6 下 `codetype.cpp` 使用的 `QTextCodec` 位于 **Qt 5 Compatibility Module**（`core5compat`），需要额外安装；Qt 5 自带 `QTextCodec`，无需处理。qmake 与 CMake 3.16+ 均支持 Qt 5.12+ 和 Qt 6：

- **Qt Creator**：打开 `QtSerial.pro` 或 `CMakeLists.txt`，选择套件后构建运行。
- **qmake 命令行**：`qmake QtSerial.pro`，然后执行 `make` / `nmake` / `mingw32-make`。
- **CMake 命令行**：

  ```bash
  cmake -S . -B build -DCMAKE_PREFIX_PATH=/path/to/Qt
  cmake --build build
  ```

  `CMAKE_PREFIX_PATH` 指向要使用的 Qt 套件目录；Qt 6 的 `.pro` 和 CMake 配置都会自动链接 `Core5Compat`。

已验证的构建组合：Qt 5.12.12 + MinGW 7.3.0 64-bit（qmake Release/Debug、CMake Release），Qt 6.12.1 + MinGW 15.1（qmake Release、CMake Release）。

## UI 控件对象名

代码中通过 `ui->` 访问的控件对象名以 `mainwidget.ui` 为准，例如：
`comPortName`、`comBaudRate`、`comDataBits`、`comParity`、`comStopBits`、`comEncode`、
`RxEdit`、`TxEdit`、`HexRxBox`、`HexTxBox`、`TimeBox`、`AWBox`、`AEBox`、`TRBox`、`TVBox`、
`OpenComBtn`、`upBtn`、`SaveRxBtn`、`ClearRxBtn`、`TxBtn`、`ClearTxBtn`、`Info`。

## 许可证

本项目基于 [MIT License](../LICENSE) 开源（[中文参考译文](../LICENSE.zh-CN.md)）。
