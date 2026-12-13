cmake_minimum_required(VERSION 3.10)
project(FreeGLUTCustomDemo)

set(BINARY_NAME hierarchical-model)

set(CMAKE_CXX_STANDARD 17)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

set(OpenGL_GL_PREFERENCE GLVND)

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

include_directories(src ${OPENGL_INCLUDE_DIRS} ${GLUT_INCLUDE_DIRS})

add_executable(${BINARY_NAME}
    src/main.cpp
    src/camera.cpp
    src/config.cpp
    src/keyboard.cpp
    src/mouse.cpp
    src/paintings.cpp
    src/paintingUtils.cpp
    src/utils.cpp
)

target_link_libraries(hierarchical-model ${OPENGL_LIBRARIES} ${GLUT_LIBRARIES})

add_custom_target(run
    COMMAND ./${BINARY_NAME}
    DEPENDS hierarchical-model
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)
