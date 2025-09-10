cmake_minimum_required(VERSION 3.15)
project(ModernTUI VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

set(CMAKE_CXX_FLAGS "-Wall -Wextra")
set(CMAKE_CXX_FLAGS_DEBUG "-g")
set(CMAKE_CXX_FLAGS_RELEASE "-O3")

# Find ncurses
find_package(PkgConfig REQUIRED)
pkg_check_modules(NCURSES REQUIRED ncurses)

include_directories(include)
include_directories(${NCURSES_INCLUDE_DIRS})

set(SOURCES
    src/core/terminal.cpp
    src/core/screen.cpp
    src/core/component.cpp
    src/core/event.cpp
    src/core/application.cpp
    src/components/button.cpp
    src/components/label.cpp
    src/components/panel.cpp
    src/components/window.cpp
    src/components/textfield.cpp
    src/components/checkbox.cpp
    src/components/combobox.cpp
    src/components/dropdown.cpp
    src/components/menu.cpp
    src/components/calendar.cpp
    src/components/dialog.cpp
    src/layouts/layout.cpp
)

set(HEADERS
    include/moderntui/core/terminal.h
    include/moderntui/core/screen.h
    include/moderntui/core/component.h
    include/moderntui/core/event.h
    include/moderntui/core/application.h
    include/moderntui/components/button.h
    include/moderntui/components/label.h
    include/moderntui/components/panel.h
    include/moderntui/components/window.h
    include/moderntui/components/textfield.h
    include/moderntui/components/checkbox.h
    include/moderntui/components/combobox.h
    include/moderntui/components/dropdown.h
    include/moderntui/components/menu.h
    include/moderntui/components/calendar.h
    include/moderntui/components/dialog.h
    include/moderntui/layouts/layout.h
    include/moderntui/moderntui.h
)

add_library(moderntui STATIC ${SOURCES} ${HEADERS})

target_include_directories(moderntui PUBLIC 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(moderntui ${NCURSES_LIBRARIES})
target_compile_options(moderntui PRIVATE ${NCURSES_CFLAGS_OTHER})

add_executable(demo examples/demo.cpp)
target_link_libraries(demo moderntui ${NCURSES_LIBRARIES})

install(TARGETS moderntui
    EXPORT ModernTUITargets
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
    INCLUDES DESTINATION include
)

install(DIRECTORY include/ DESTINATION include)

install(EXPORT ModernTUITargets
    FILE ModernTUITargets.cmake
    NAMESPACE ModernTUI::
    DESTINATION lib/cmake/ModernTUI
)