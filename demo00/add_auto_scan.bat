@echo off
setlocal enabledelayedexpansion
chcp 65001 >nul

set TARGET_FILE=CMakeLists.txt
set TEMP_FILE=temp_cmake_append.txt
set MARKER=AUTO_SCAN_USER_SOURCES

if not exist %TARGET_FILE% (
    echo [错误] 找不到 %TARGET_FILE%！
    pause
    exit /b
)

findstr /C:"%MARKER%" %TARGET_FILE% >nul
if %errorlevel% equ 0 (
    echo [提示] 自动扫描代码已经存在于 CMakeLists.txt 中，无需重复添加。
    pause
    exit /b
)

echo 正在向 %TARGET_FILE% 添加自动扫描规则...

(
echo.
echo # ========================================================
echo # === %MARKER% START ===
echo # 自动扫描 Core/Src 目录下的所有 .c 文件
echo file^(GLOB_RECURSE USER_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Core/Src/*.c"^)
echo.
echo # 排除 CubeMX 自动生成的文件，避免重复编译报错
echo list^(REMOVE_ITEM USER_SOURCES
echo     "${CMAKE_CURRENT_SOURCE_DIR}/Core/Src/main.c"
echo     "${CMAKE_CURRENT_SOURCE_DIR}/Core/Src/stm32f4xx_it.c"
echo     "${CMAKE_CURRENT_SOURCE_DIR}/Core/Src/stm32f4xx_hal_msp.c"
echo     "${CMAKE_CURRENT_SOURCE_DIR}/Core/Src/sysmem.c"
echo     "${CMAKE_CURRENT_SOURCE_DIR}/Core/Src/syscalls.c"
echo     "${CMAKE_CURRENT_SOURCE_DIR}/Core/Src/system_stm32f4xx.c"
echo ^)
echo.
echo # 将扫描到的剩余用户代码添加到工程
echo target_sources^(${CMAKE_PROJECT_NAME} PRIVATE ${USER_SOURCES}^)
echo # === %MARKER% END ===
echo # ========================================================
) > %TEMP_FILE%

type %TEMP_FILE% >> %TARGET_FILE%
del %TEMP_FILE%

echo.
echo [成功] 自动扫描代码已成功添加！
pause