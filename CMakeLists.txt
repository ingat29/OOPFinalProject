cmake_minimum_required(VERSION 3.5)

project(OOPProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Qt packages
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Test)

# Enable automatic moc, uic, and rcc
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

# Include directories
include_directories(${CMAKE_SOURCE_DIR})

# Source files
set(SOURCES
        main.cpp
        Domain/Recipe.cpp
        Repository/RecipeRepository.cpp
        Service/RecipeController.cpp
        Service/Command.cpp
        Service/RecipeFilter.cpp
        UI/MainWindow.cpp
        Tests/TestRepository.cpp
        Tests/TestController.cpp
)

# Header files
set(HEADERS
        Domain/Recipe.h
        Repository/RecipeRepository.h
        Service/RecipeController.h
        Service/Command.h
        Service/RecipeFilter.h
        UI/MainWindow.h
        Tests/TestRepository.h
        Tests/TestController.h
)

# Create executable
add_executable(OOPProject ${SOURCES} ${HEADERS})

# Link Qt libraries
target_link_libraries(OOPProject PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::Test
)

# Copy required DLLs on Windows
if(WIN32)
    add_custom_command(TARGET OOPProject POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:OOPProject>/plugins/platforms/
            COMMAND ${CMAKE_COMMAND} -E copy ${Qt6_DIR}/../../../plugins/platforms/qwindows.dll $<TARGET_FILE_DIR:OOPProject>/plugins/platforms/
            COMMAND ${CMAKE_COMMAND} -E copy ${Qt6_DIR}/../../../bin/Qt6Core.dll $<TARGET_FILE_DIR:OOPProject>
            COMMAND ${CMAKE_COMMAND} -E copy ${Qt6_DIR}/../../../bin/Qt6Gui.dll $<TARGET_FILE_DIR:OOPProject>
            COMMAND ${CMAKE_COMMAND} -E copy ${Qt6_DIR}/../../../bin/Qt6Widgets.dll $<TARGET_FILE_DIR:OOPProject>
            COMMAND ${CMAKE_COMMAND} -E copy ${Qt6_DIR}/../../../bin/Qt6Test.dll $<TARGET_FILE_DIR:OOPProject>
    )
endif()