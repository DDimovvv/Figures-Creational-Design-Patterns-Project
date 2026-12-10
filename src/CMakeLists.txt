#Static library
add_library(figures_lib OBJECT)

set_target_properties(figures_lib PROPERTIES OUTPUT_NAME "figures_lib")

target_sources(
    figures_lib
    PRIVATE
        "validation.cpp"
        "triangle.cpp"
        "circle.cpp"
        "rectangle.cpp"
        "string_to_figure.cpp"
        "random_figure_factory.cpp"
        "stream_figure_factory.cpp"
        "abstract_figure_factory.cpp"
        "figure_list.cpp"
        "figure_register.cpp"
    PUBLIC
        "validation.h"
        "string_convertible.h"
        "cloneable.h"
        "figure.h"
        "triangle.h"
        "circle.h"
        "rectangle.h"
        "string_to_figure.h"
        "figure_factory.h"
        "random_figure_factory.h"
        "stream_figure_factory.h"
        "abstract_figure_factory.h"
        "figure_list.h"
        "figure_register.h"
)

target_link_libraries(
    figures_lib
    PRIVATE
        myproject::build_options
        myproject::cxx_version
)

# Executable target for the application
add_executable(application)

set_target_properties(application PROPERTIES OUTPUT_NAME "figures")

target_sources(
    application
    PRIVATE
        "application.cpp"
)

target_link_libraries(
    application
    PRIVATE
        figures_lib
        myproject::build_options
        myproject::cxx_version
)
