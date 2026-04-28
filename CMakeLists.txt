cmake_minimum_required(VERSION 3.16)
project(DataVisualizer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# 如果你使用 Qt 在线安装，请将下面的路径改为你的 Qt 安装目录
# 也可以直接在命令行指定: -DCMAKE_PREFIX_PATH=D:/workapp/qt/6.5.3/mingw_64
list(APPEND CMAKE_PREFIX_PATH "D:/workapp/qt/6.5.3/mingw_64")

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

add_subdirectory(src)
