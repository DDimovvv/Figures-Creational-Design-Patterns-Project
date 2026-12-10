# Executable target for the unit tests
add_executable(unit-tests)

target_link_libraries(
    unit-tests
    PRIVATE
        figures_lib
        Catch2::Catch2WithMain
        myproject::build_options
        myproject::cxx_version
)

target_sources(
    unit-tests
    PRIVATE
        "triangle_test.cpp"
        "circle_test.cpp"
        "rectangle_test.cpp"
        "string_to_figure_test.cpp" 
        "stream_figure_factory_test.cpp" 
        "random_figure_factory_test.cpp" 
        "abstract_figure_factory_test.cpp" 
        "figure_list_test.cpp" 
        "figure_register_test.cpp")

# Automatically register all tests
catch_discover_tests(unit-tests ADD_TAGS_AS_LABELS)
