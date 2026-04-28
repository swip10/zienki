add_library(fluid
    fluid_material.cpp
    fluid_element.cpp
    stokes_element.cpp
    navier_stokes_element.cpp
    unsteady_navier_stokes.cpp
    fluid_solver_config.cpp
)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../../../lib/materials)
