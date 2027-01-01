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

# 查找 Qt6 的必要组件（Core5Compat 提供 QTextCodec）
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets SerialPort Core5Compat)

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
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::SerialPort
    Qt6::Core5Compat
)

# 安装规则（对应 .pro 中的 INSTALLS）
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)
