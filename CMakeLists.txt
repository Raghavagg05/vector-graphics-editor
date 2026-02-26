cmake_minimum_required(VERSION 3.16)

project(VectorEditor)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON) # Ensures it explicitly requires C++17

# Enable Qt's automatic compilation tools
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Added WIN32 and MACOSX_BUNDLE to prevent the console window from appearing
add_executable(VectorEditor WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h     
    shape.cpp
    shape.h         
    line.cpp
    line.h         
    rect.cpp
    rect.h           
    circle.cpp
    circle.h         
    round_rect.cpp
    round_rect.h      
    hexagon.cpp
    hexagon.h        
    freehand.cpp
    freehand.h       
    text.cpp
    text.h            
    canvas.cpp
    canvas.h         
    helper_func.cpp
    helper_func.h
    canvas_funcs.h
    canvas_funcs.cpp
    mouse_events.h
    mouse_events.cpp
    std_ops.h
    std_ops.cpp
)

target_link_libraries(VectorEditor PRIVATE Qt6::Widgets)