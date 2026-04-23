add_executable(sintonia_tests
    test_sample.cpp
    test_audio_buffer.cpp
    test_effects.cpp
    test_effect_chain.cpp
    test_patterns.cpp
    test_project.cpp
    test_buffer_template.cpp
)

target_link_libraries(sintonia_tests
    PRIVATE
        sintonia_core
        Catch2::Catch2WithMain
)

target_include_directories(sintonia_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

include(CTest)
include(Catch)
catch_discover_tests(sintonia_tests)
