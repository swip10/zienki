cmake_minimum_required (VERSION 3.0)
project (Zienki)

# Lien ou stocker les modules a charger
set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${CMAKE_SOURCE_DIR}/cmake")

# The version number.
set (VERSION_MAJOR 0)
set (VERSION_MINOR 1)

# Nom du fichier source
set(SOURCE_FILES main.cpp)


# Release or Debug version
#set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -Wall")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -Wall")

# C++ 2011
set(CMAKE_CXX_STANDARD 17) # C++17...
set(CMAKE_CXX_STANDARD_REQUIRED ON) #...is required...
set(CMAKE_CXX_EXTENSIONS OFF) #...without compiler extensions like gnu++11 

# export for vscode compile_commands.json
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

#ENABLE_LANGUAGE(CXX)
#set(CMAKE_CXX_STANDARD 11) # C++11...
#set(CMAKE_CXX_STANDARD_REQUIRED ON) #...is required...
#set(CMAKE_CXX_EXTENSIONS OFF) #...without compiler extensions like gnu++11 
#add_definitions(-D_GLIBCXX_USE_CXX11_ABI=0)


include_directories("${PROJECT_SOURCE_DIR}/include")

include_directories("${PROJECT_SOURCE_DIR}/miscellaneous")


##-------------- LOAD external lib ------------------
##---------------------------------------------------
# Require MPI for this project:
find_package(MPI REQUIRED)
IF ( MPI_FOUND )
   SET (CMAKE_Fortran_COMPILER  mpif90 -O -fopenmp)
   SET (CMAKE_CC_COMPILER  mpicc -O -fopenmp)
   SET (CMAKE_CXX_COMPILER  mpicxx)
ENDIF()
set(CMAKE_CXX_COMPILE_FLAGS ${CMAKE_CXX_COMPILE_FLAGS} ${MPI_COMPILE_FLAGS})
set(CMAKE_CXX_LINK_FLAGS ${CMAKE_CXX_LINK_FLAGS} ${MPI_LINK_FLAGS})
include_directories(${MPI_INCLUDE_PATH})

# Add OpenMP support for C++ compiler  
add_compile_options(-fopenmp)

SET (CMAKE_Fortran_COMPILER_FFLAGS "-O -fopenmp -fexceptions")

# Require EIGEN3
set(EIGEN3_INCLUDE_DIR $ENV{EIGEN3_INCLUDE_DIR})
find_package(Eigen3 3.3.7 REQUIRED)
include_directories(${EIGEN3_INCLUDE_DIR})
message("Chemin vers mon EIGEN3_INCLUDE_DIR  ${EIGEN3_INCLUDE_DIR}")

# MUMPS 
#find_package(MUMPS REQUIRED)
#include_directories("/home/loic/Softwares/solvers/Mumps/MUMPS_5.2.1/include")
#include_directories("/home/loic/Softwares/solvers/Mumps/MUMPS_5.2.1/src")
#include_directories(-DAdd_)

# MPI include
# set (MPI_INCLUDE $ENV{MPI_INCLUDE})
# include_directories(${MPI_INCLUDE})
# message("Chemin vers mon MPI_INCLUDE  ${MPI_INCLUDE}")

find_package(VTK COMPONENTS 
  vtkCommonColor
  vtkCommonCore
  vtkCommonDataModel
  vtkFiltersGeneral
  vtkIOXML
  vtkInteractionStyle
  vtkRenderingContextOpenGL2
  vtkRenderingCore
  vtkRenderingFreeType
  vtkRenderingGL2PSOpenGL2
  vtkRenderingOpenGL2
  QUIET
)

# VTK is OPTIONAL - continue compilation even if not found
if (NOT VTK_FOUND)
  message(WARNING "VTK not found - VTU output support will be skipped (optional)")
else()
  message(STATUS "VTK_VERSION: ${VTK_VERSION}")
endif()

##---------------------------------------------------

# add the binary tree to the search path for include files
# so that we will find TutorialConfig.h
include_directories("${PROJECT_BINARY_DIR}"/lib)

include_directories(lib/include)
include_directories(lib/fe_solvers)
include_directories(lib/algebraic_tools)

include_directories(lib/maths)
include_directories(lib/fe_tools)
include_directories(lib/geometries)
include_directories(lib/outputs)
include_directories (lib/miscellaneous)
include_directories(lib/materials)

include_directories(lib/physics/thermal)
include_directories(lib/physics/solid)
include_directories(lib/physics/fluid)

link_directories(lib/include)
link_directories(lib/algebraic_tools)
link_directories(lib/maths)
link_directories(lib/fe_solvers)
link_directories(lib/fe_tools)
link_directories(lib/geometries)
link_directories(lib/outputs)
link_directories(lib/materials)
link_directories(lib/physics/thermal)
link_directories(lib/physics/solid)
link_directories(lib/physics/fluid)
link_directories (lib/miscellaneous)

add_subdirectory (lib/miscellaneous)
set (EXTRA_LIBS ${EXTRA_LIBS} miscellaneous)

add_subdirectory (lib/maths)
set (EXTRA_LIBS ${EXTRA_LIBS} maths)

add_subdirectory (lib/materials)
set (EXTRA_LIBS ${EXTRA_LIBS} materials)

add_subdirectory (lib/fe_solvers)
set (EXTRA_LIBS ${EXTRA_LIBS} fe_solvers)

add_subdirectory (lib/fe_tools)
set (EXTRA_LIBS ${EXTRA_LIBS} fe_tools)

add_subdirectory (lib/geometries)
set (EXTRA_LIBS ${EXTRA_LIBS} geometries)

add_subdirectory (lib/algebraic_tools)
set (EXTRA_LIBS ${EXTRA_LIBS} algebraic_tools)

add_subdirectory (lib/outputs)
set (EXTRA_LIBS ${EXTRA_LIBS} outputs)

add_subdirectory (lib/physics/thermal)
set (PHYSICS_LIBS ${PHYSICS_LIBS} thermal)

add_subdirectory (lib/physics/solid)
set (PHYSICS_LIBS ${PHYSICS_LIBS} solid)

add_subdirectory (lib/physics/fluid)
set (PHYSICS_LIBS ${PHYSICS_LIBS} fluid)

include_directories(${EXTRA_LIBS})
message(STATUS "MPI_CXX_LINK_FLAGS: ${MPI_CXX_LINK_FLAGS}")
option(BUILD_SHARED_LIBS "Build shared libraries" OFF)

ENABLE_LANGUAGE(Fortran)


include_directories(${MPI_CXX_INCLUDE_PATH})

ADD_EXECUTABLE(${PROJECT_NAME} MACOSX_BUNDLE ${SOURCE_FILES})
SET_TARGET_PROPERTIES(${PROJECT_NAME} PROPERTIES LINKER_LANGUAGE Fortran)

# Link with all libraries properly
TARGET_LINK_LIBRARIES(${PROJECT_NAME}
    -Wl,--whole-archive ${EXTRA_LIBS} ${PHYSICS_LIBS} -Wl,--no-whole-archive
    ${extern_LIB} ${EXTERNAL_LIBRARIES}
    -L/usr/lib/x86_64-linux-gnu
    -ldmumps -lmumps_common -lmetis -lpord
    -lscalapack-openmpi
    /usr/lib/x86_64-linux-gnu/liblapack.so.3
    /usr/lib/x86_64-linux-gnu/libblas.so.3
    -lpthread -lm -lgfortran
    ${MPI_CXX_LIBRARIES}
    -fopenmp
)

# target_link_libraries(${PROJECT_NAME} --std=c++11 blabla ${VTK_LIBRARIES} )

#TARGET_LINK_LIBRARIES(${PROJECT_NAME} --std=c++11 -Wunused -Wl,--whole-archive ${EXTRA_LIBS} ${PHYSICS_LIBS} -Wl,--no-whole-archive ${extern_LIB} ${EXTERNAL_LIBRARIES} -L./lib/physics/thermal -lthermal -O -fopenmp /home/loic/Softwares/solvers/Mumps/MUMPS_5.2.1/lib/libdmumps.a /home/loic/Softwares/solvers/Mumps/MUMPS_5.2.1/lib/libmumps_common.a -L/usr/lib/x86_64-linux-gnu -lmetis -L/home/loic/Softwares/solvers/Mumps/MUMPS_5.2.1/PORD/lib -lpord -L/usr/lib/x86_64-linux-gnu -lptesmumps -lptscotch -lptscotcherr -lscalapack-openmpi -llapack -L -lmpi -lopenblas -lpthread ${MPI_CXX_LIBRARIES} ${MPI_CXX_LINK_FLAGS})

#TARGET_LINK_LIBRARIES(${PROJECT_NAME} miscellaneous algebraic_tools maths fe_tools fe_solvers geometries -L./physics/thermal -lthermal -O -fopenmp /home/loic/Softwares/solvers/Mumps/MUMPS_5.2.1/lib/libdmumps.a /home/loic/Softwares/solvers/Mumps/MUMPS_5.2.1/lib/libmumps_common.a -L/usr/lib/x86_64-linux-gnu -lmetis -L/home/loic/Softwares/solvers/Mumps/MUMPS_5.2.1/PORD/lib -lpord -L/usr/lib/x86_64-linux-gnu -lptesmumps -lptscotch -lptscotcherr -lscalapack-openmpi -llapack -L -lmpi -lopenblas -lpthread ${MPI_CXX_LIBRARIES} ${MPI_CXX_LINK_FLAGS} --std=c++11 -Wunused ${EXTRA_LIBS} ${PHYSICS_LIBS} -Wl,--no-whole-archive ${extern_LIB} ${EXTERNAL_LIBRARIES})

#vtk_module_autoinit(
#    TARGETS ${PROJECT_NAME}
#    MODULES ${VTK_LIBRARIES}
#    )

