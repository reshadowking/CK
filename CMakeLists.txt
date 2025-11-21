cmake_minimum_required(VERSION 3.16)
project(ChuangKou LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)  # 自动处理 UI 文件（.ui → ui_*.h）
set(CMAKE_AUTOMOC ON)  # 自动处理 Qt 元对象系统（Q_OBJECT 等）
set(CMAKE_AUTORCC ON)  # 自动处理资源文件（.qrc）

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找 Qt 必需模块（Widgets 用于 UI 组件）
find_package(Qt6 REQUIRED COMPONENTS Widgets)

# 定义可执行文件，列出所有源文件和头文件（无重复）
add_executable(ChuangKou
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    aboutdialog.cpp
    aboutdialog.h
    aboutdialog.ui
    searchdialog.cpp
    searchdialog.h
    searchdialog.ui
    repalcedialog.cpp
    repalcedialog.h
    repalcedialog.ui
    CodeEditor.cpp
    CodeEditor.h
    image.qrc
)

# 关键：指定头文件目录（告诉编译器去哪里找 .h 文件）
# ${CMAKE_CURRENT_SOURCE_DIR} 是项目根目录（CodeEditor.h 所在目录）
target_include_directories(ChuangKou PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# 链接 Qt 库（将 Widgets 模块链接到可执行文件）
target_link_libraries(ChuangKou PRIVATE Qt6::Widgets)
