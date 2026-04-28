add_library(solid
    solid_element.cpp
    quad4_element.cpp
    tri3_element.cpp
    hex8_element.cpp
    tet4_element.cpp
)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../../../lib/materials)
