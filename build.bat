@echo off
chcp 65001 >nul
echo ========================================
echo  数据结构可视化程序 - 构建脚本
echo ========================================
echo.

:: Qt 路径
set QT_PATH=D:\workapp\qt\6.5.3\mingw_64

:: Qt 自带的 MinGW 工具链
set MINGW_PATH=D:\workapp\qt\Tools\mingw1120_64\bin

:: 加入 PATH
set PATH=%MINGW_PATH%;%QT_PATH%\bin;%PATH%

echo [1/4] 创建构建目录...
mkdir build 2>nul
cd build

echo [2/4] 配置 CMake...
cmake .. -G "MinGW Makefiles" ^
    -DCMAKE_PREFIX_PATH=%QT_PATH% ^
    -DCMAKE_CXX_COMPILER=%MINGW_PATH%\g++.exe ^
    -DCMAKE_MAKE_PROGRAM=%MINGW_PATH%\mingw32-make.exe ^
    -DCMAKE_BUILD_TYPE=Release

if %ERRORLEVEL% NEQ 0 (
    echo.
    echo ❌ CMake 配置失败!
    pause
    exit /b 1
)

echo [3/4] 编译...
mingw32-make -j%NUMBER_OF_PROCESSORS%

if %ERRORLEVEL% NEQ 0 (
    echo.
    echo ❌ 编译失败!
    pause
    exit /b 1
)

echo [4/4] 完成!
echo.
echo ✅ 可执行文件: build\src\DataVisualizer.exe
echo.
pause
