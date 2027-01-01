# QtSerial — Qt 串口上位机

《Qt5 串口上位机实战：从零写一个串口助手》系列配套源码，基于 Qt Widgets + QSerialPort 实现的串口助手。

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
| `CMakeLists.txt` | CMake 工程文件（Qt 6 配置） |

## 构建

推荐环境：Qt 5.12–5.15（含 Qt SerialPort 模块）+ qmake。

1. 用 Qt Creator 打开 `QtSerial.pro`（或命令行执行 `qmake QtSerial.pro` 后 `make` / `nmake` / `mingw32-make`）。
2. 选择编译套件，构建并运行。

说明：`CMakeLists.txt` 为 Qt 6 版本的构建配置（已自动链接 Qt 5 Compat 模块 `Qt6::Core5Compat`）；用 Qt 6 + qmake 时 `.pro` 也会自动追加 `core5compat`。`codetype.cpp` 使用了 Qt 5 的 `QTextCodec`，因此 Qt 6 环境需要安装 Qt 5 Compat 模块；使用 Qt 5.12–5.15 + qmake 则无需额外处理。

## UI 控件对象名

代码中通过 `ui->` 访问的控件对象名以 `mainwidget.ui` 为准，例如：
`comPortName`、`comBaudRate`、`comDataBits`、`comParity`、`comStopBits`、`comEncode`、
`RxEdit`、`TxEdit`、`HexRxBox`、`HexTxBox`、`TimeBox`、`AWBox`、`AEBox`、`TRBox`、`TVBox`、
`OpenComBtn`、`upBtn`、`SaveRxBtn`、`ClearRxBtn`、`TxBtn`、`ClearTxBtn`、`Info`。
