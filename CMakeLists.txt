cmake_minimum_required(VERSION 3.14)
project(InventoryManager LANGUAGES C CXX)

# ── Standards ──────────────────────────────────────────────────────────────
set(CMAKE_C_STANDARD   11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED   ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ── Warnings ───────────────────────────────────────────────────────────────
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# ── Include directory ──────────────────────────────────────────────────────
include_directories(include)

# ── C static library (data layer) ─────────────────────────────────────────
add_library(inventory_c STATIC src/inventory.c)
set_target_properties(inventory_c PROPERTIES LINKER_LANGUAGE C)

# ── Executable (C++ layer + main) ─────────────────────────────────────────
add_executable(inventory
    src/InventoryManager.cpp
    src/main.cpp
)
target_link_libraries(inventory PRIVATE inventory_c)

# ── Install (optional) ────────────────────────────────────────────────────
install(TARGETS inventory DESTINATION bin)
