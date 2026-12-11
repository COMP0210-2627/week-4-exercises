add_executable(Renderer Renderer.cpp ImageUtils.cpp Shapes.cpp)
target_include_directories(Renderer PUBLIC ${CMAKE_SOURCE_DIR}/include)