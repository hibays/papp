# 1. pocketpy

set(PKPY_ROOT pocketpy-2.1.6)
set(PK_ENABLE_OS ON)
set(PK_BUILD_MODULE_LZ4 OFF)
set(PK_BUILD_MODULE_LIBHV OFF)
set(PK_ENABLE_THREADS ON)
add_subdirectory(${PKPY_ROOT})

add_library(pkpy INTERFACE)
target_include_directories(pkpy INTERFACE ${PKPY_ROOT}/include)
target_link_libraries(pkpy INTERFACE pocketpy)

add_library(lib::pkpy ALIAS pkpy)

# 2. minhook
set(MINHOOK_ROOT minhook-1.3.4)

add_subdirectory(${MINHOOK_ROOT})

add_library(lib::minhook ALIAS minhook)
