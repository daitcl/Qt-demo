# 指定 CMake 最低版本
cmake_minimum_required(VERSION 3.16)

# 项目名称（与 .pro 文件名保持一致）
project(QtSerial VERSION 1.0.0 LANGUAGES CXX)

# 启用自动处理 MOC 和 UI
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

# 设置 C++ 标准为 C++17（Qt 6 要求 C++17；Qt 5.12+ 的 qmake 工程也使用 c++17）
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 同时支持 Qt 6 与 Qt 5.12+（优先查找 Qt 6）
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Gui Widgets SerialPort)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Gui Widgets SerialPort)

# Qt 6 下 QTextCodec 位于 Core5Compat 模块；Qt 5 自带 QTextCodec，无需该模块
if(QT_VERSION_MAJOR GREATER_EQUAL 6)
    find_package(Qt6 REQUIRED COMPONENTS Core5Compat)
endif()

# 源文件列表（对应 .pro 中的 SOURCES）
set(SOURCES
    codetype.cpp
    main.cpp
    mainwidget.cpp
    serial.cpp
)

# 头文件列表（对应 .pro 中的 HEADERS）
set(HEADERS
    SerialInfo.h
    codetype.h
    mainwidget.h
    serial.h
)

# UI 文件列表（对应 .pro 中的 FORMS）
set(FORMS
    mainwidget.ui
)

# 创建可执行文件
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS} ${FORMS})

# 针对 MSVC 编译器设置源文件和执行字符集为 UTF-8
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /source-charset:utf-8 /execution-charset:utf-8)
endif()

# 链接 Qt 库
target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Gui
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::SerialPort
)

if(QT_VERSION_MAJOR GREATER_EQUAL 6)
    target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Core5Compat)
endif()

# 安装规则（对应 .pro 中的 INSTALLS）
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)
