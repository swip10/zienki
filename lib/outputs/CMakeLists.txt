set(OUTPUTS_SOURCES
    outputs.cpp 
    output_results.cpp
)

if (VTK_FOUND)
  list(APPEND OUTPUTS_SOURCES outputsVtu.cpp)
  message(STATUS "VTK found - VTU output support enabled")
else()
  message(STATUS "VTK not found - VTU output support will be disabled")
endif()

add_library(outputs ${OUTPUTS_SOURCES})

if (VTK_FOUND)
  target_link_libraries(outputs PRIVATE ${VTK_LIBRARIES})
  vtk_module_autoinit(
      TARGETS outputs
      MODULES ${VTK_LIBRARIES}
      )
endif()
