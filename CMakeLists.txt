add_library(serializer_lib
    src/serialization/Serializer.cpp
)

target_include_directories(serializer_lib PUBLIC include)

add_executable(test_serializer tests/test_serializer.cpp)

target_link_libraries(test_serializer serializer_lib gtest gtest_main)

enable_testing()
add_test(NAME SerializerTest COMMAND test_serializer)
