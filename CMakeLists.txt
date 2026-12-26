cmake_minimum_required(VERSION 3.16)

project(SailTimer C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Find cJSON installed from apt
find_package(PkgConfig REQUIRED)
pkg_check_modules(CJSON REQUIRED libcjson)

# Find RGB installed from apt
#find_package(PkgConfig REQUIRED)
#pkg_check_modules(CJSON REQUIRED libcjson)

# Find RGB matrix library
find_library(RGBMATRIX_LIB
    NAMES rgbmatrix
    PATHS ${PROJECT_SOURCE_DIR}/../rpi-rgb-led-matrix/lib
    NO_DEFAULT_PATH
    REQUIRED
)

#find rgbmatrix lib
#find_library(RGBMATRIX rgbmatrix-c)

# Executable
add_executable(json-test
    src/json-test.c
    src/read-text.c
)

# I2C test executable
add_executable(i2c-test
    src/i2c-test.c
    src/i2c-driver.c
)

# Include paths
target_include_directories(json-test PRIVATE
    ${PROJECT_SOURCE_DIR}/include
    ${CJSON_INCLUDE_DIRS}
)

# Link libraries
target_link_libraries(json-test PRIVATE
    ${CJSON_LIBRARIES}
)

# Project headers
target_include_directories(json-test PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

target_include_directories(i2c-test PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

# I2C utilities test executable
add_executable(i2c-utils-test
    src/i2c-utils-test.c
    src/i2c-utils.c
    src/i2c-driver.c
)

target_include_directories(i2c-utils-test PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

# Switch driver test executable
add_executable(switch-driver-test
    src/switch-driver-test.c
    src/switch-driver.c
    src/i2c-utils.c
    src/i2c-driver.c
)

target_include_directories(switch-driver-test PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

add_executable(mode-lib-io-test
    src/mode-lib-io-test.c
    src/mode-lib-io.c
    src/read-text.c
    )

target_include_directories(mode-lib-io-test PRIVATE
    ${PROJECT_SOURCE_DIR}/include
    ${CJSON_INCLUDE_DIRS}
)

target_link_libraries(mode-lib-io-test  PRIVATE
    ${CJSON_LIBRARIES}
)

add_executable(display-utils-test
    src/display-utils-test.c
    src/display-utils.c
)

target_include_directories(display-utils-test PRIVATE
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/../rpi-rgb-led-matrix/include
)

# Link RGB matrix library and dependencies
target_link_libraries(display-utils-test PRIVATE
    ${RGBMATRIX_LIB}
    stdc++
    pthread
    m
    rt
)

#target_link_directories(display-utils-test PRIVATE
#    ${PROJECT_SOURCE_DIR}/../rpi-rgb-led-matrix/lib
#)

#target_link_libraries(display-utils-test PRIVATE
#    ${RGBMATRIX_LIBRARIES}
#)