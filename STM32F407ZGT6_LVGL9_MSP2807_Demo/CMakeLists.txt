cmake_minimum_required(VERSION 3.22)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

set(CMAKE_PROJECT_NAME STM32F407ZGT6_LVGL9_MSP2807)
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

project(${CMAKE_PROJECT_NAME})
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

enable_language(C CXX ASM)

add_executable(${CMAKE_PROJECT_NAME})

# 1. STM32CubeMX HAL & Startup
add_subdirectory(cmake/stm32cubemx)

# 2. LVGL v9.5 Configuration (disable desktop ThorVG C++ & heavy demos for MCU build)
set(CONFIG_LV_USE_THORVG_INTERNAL OFF CACHE BOOL "Disable ThorVG on Cortex-M4" FORCE)
set(CONFIG_LV_BUILD_EXAMPLES OFF CACHE BOOL "Disable LVGL built-in examples" FORCE)
set(CONFIG_LV_BUILD_DEMOS OFF CACHE BOOL "Disable LVGL built-in demos" FORCE)
set(LV_BUILD_CONF_PATH "${CMAKE_CURRENT_SOURCE_DIR}/lv_conf.h" CACHE PATH "Path to lv_conf.h" FORCE)

add_subdirectory(Middlewares/Third_Party/lvgl)

# Always optimize LVGL rendering engine with -O2 even in Debug builds for 60 FPS
target_compile_options(lvgl PRIVATE -O2)

# 3. User BSP, LVGL Porting & Application UI Sources
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    Core/Src/bsp_ili9341.c
    Core/Src/bsp_xpt2046.c
    Core/Src/noto_sans_sc_16.c
    Core/Src/app_ui.c
    Middlewares/Third_Party/lvgl/porting/lv_port_disp.c
    Middlewares/Third_Party/lvgl/porting/lv_port_indev.c
)

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/Core/Inc
    ${CMAKE_CURRENT_SOURCE_DIR}/Middlewares/Third_Party
    ${CMAKE_CURRENT_SOURCE_DIR}/Middlewares/Third_Party/lvgl
    ${CMAKE_CURRENT_SOURCE_DIR}/Middlewares/Third_Party/lvgl/porting
)

target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
    LV_CONF_INCLUDE_SIMPLE
    LV_LVGL_H_INCLUDE_SIMPLE
)

list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

target_link_libraries(${CMAKE_PROJECT_NAME}
    stm32cubemx
    lvgl
)

# 4. Generate .hex and .bin automatically after linking .elf
add_custom_command(TARGET ${CMAKE_PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:${CMAKE_PROJECT_NAME}> ${CMAKE_PROJECT_NAME}.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${CMAKE_PROJECT_NAME}> ${CMAKE_PROJECT_NAME}.bin
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${CMAKE_PROJECT_NAME}>
    COMMENT "Generating HEX and BIN firmware images..."
)
