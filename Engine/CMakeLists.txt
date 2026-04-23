file(GLOB ENGINE_SRC "*.cpp")

add_library(Engine STATIC ${ENGINE_SRC})

target_include_directories(Engine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)