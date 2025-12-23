cmake_minimum_required(VERSION 3.16)
project(RBAC_System)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

# Находим Qt6
find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

# Создаем исполняемый файл
add_executable(rbac_system
    main.cpp
    rbac_app.cpp
    rbac_app.h
)

# Подключаем Qt6
target_link_libraries(rbac_system
    Qt6::Core
    Qt6::Widgets
)

# Устанавливаем выходной файл
set_target_properties(rbac_system PROPERTIES
    OUTPUT_NAME "rbac-system"
    WIN32_EXECUTABLE FALSE
    MACOSX_BUNDLE FALSE
)
