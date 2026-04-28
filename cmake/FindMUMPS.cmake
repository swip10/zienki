set (LIB_MUMPS $ENV{MUMPS_DIR})
message("Chemin vers mon MUMPS  ${LIB_MUMPS}")

#enable_language (C Fortran)

# set(extern_INCLUDE ${extern_INCLUDE} ${LIB_MUMPS}/libseq)
set(extern_INCLUDE ${extern_INCLUDE} ${LIB_MUMPS}/include)
set(extern_INCLUDE ${extern_INCLUDE} ${LIB_MUMPS}/src)

set(extern_LIB ${extern_LIB} ${LIB_MUMPS}/lib/libdmumps.a)
set(extern_LIB ${extern_LIB} ${LIB_MUMPS}/lib/libmumps_common.a)
set(extern_LIB ${extern_LIB} /usr/lib/x86_64-linux-gnu/libmetis.so)
set(extern_LIB ${extern_LIB} ${LIB_MUMPS}/PORD/lib/libpord.a)
set(extern_LIB ${extern_LIB} /usr/lib/x86_64-linux-gnu/libesmumps.so)
set(extern_LIB ${extern_LIB} /usr/lib/x86_64-linux-gnu/libscotch.a)
set(extern_LIB ${extern_LIB} /usr/lib/x86_64-linux-gnu/libscotcherr.a)
set(extern_LIB ${extern_LIB} /usr/lib/x86_64-linux-gnu/liblapack.so)
# set(extern_LIB ${extern_LIB} ${LIB_MUMPS}/libseq/libmpiseq.a)
set(extern_LIB ${extern_LIB} blas)
set(extern_LIB ${extern_LIB} pthread) 
set(extern_LIB ${extern_LIB} m)
set(extern_LIB ${extern_LIB} gfortran)

include_directories(${extern_INCLUDE})

# find_library(GFORTRAN_LIB gfortran)
# if(GFORTRAN_LIB)
#   list(APPEND EXTERNAL_LIBRARIES ${GFORTRAN_LIB})
# endif()


add_definitions(-DAdd_)
