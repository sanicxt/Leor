# Host simulator for the face engine. Builds the real engine sources and
# u8g2 against a frame-dumping display backend.
#
#   cmake -S tools/face_sim -B build/face_sim && cmake --build build/face_sim
#   build/face_sim/face_sim tour /tmp/tour.bin 60 0
#   python3 tools/face_sim/render.py /tmp/tour.bin /tmp/tour
#
# Tools (outputs go to the git-ignored tools/face_sim/out):
#   regress.sh save|check   pixel regression of every scenario vs a baseline
#   diff.py a.bin b.bin     frame-by-frame pixel diff (+ --sheet diff image)
#   size.sh [build]         linked flash/RAM of the face engine
#   render_all.sh           the standard set of GIFs and contact sheets
#   eye_lab out.bin "h=9,w=38,bend=-16:16:9"   eye shape parameter sweeps
#   face_sim gallery|morph:<from>,<to>|bench   extra scenarios
cmake_minimum_required(VERSION 3.16)
project(face_sim C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(REPO ${CMAKE_CURRENT_LIST_DIR}/../..)
set(U8G2 ${REPO}/managed_components/nixy4__u8g2/src)

# u8g2_d_setup.c references every display driver, so build them all.
file(GLOB U8G2_SRCS ${U8G2}/core/*.c ${U8G2}/driver/*.c)
add_library(u8g2_host STATIC ${U8G2_SRCS})
target_include_directories(u8g2_host PUBLIC ${U8G2}/core)
target_compile_options(u8g2_host PRIVATE -w -O2)

add_executable(face_sim
  main.cpp
  ${REPO}/components/leor_core/src/mochi_eyes_engine.cpp
  ${REPO}/components/leor_core/src/face_raster.cpp
  ${REPO}/components/leor_core/src/face_shapes.cpp)
target_include_directories(face_sim PRIVATE
  ${CMAKE_CURRENT_LIST_DIR}/shim
  ${CMAKE_CURRENT_LIST_DIR}
  ${REPO}/components/leor_core/include)
target_link_libraries(face_sim PRIVATE u8g2_host)
target_compile_options(face_sim PRIVATE -O2 -Wall -Wextra -Wno-unused-parameter
  -Wno-unused-private-field)  # perf counters are device-only

# Shape lab: face_shapes + raster only (no engine).
add_executable(eye_lab eye_lab.cpp
  ${REPO}/components/leor_core/src/face_raster.cpp
  ${REPO}/components/leor_core/src/face_shapes.cpp)
target_include_directories(eye_lab PRIVATE ${REPO}/components/leor_core/include)
target_compile_options(eye_lab PRIVATE -O2 -Wall -Wextra)

# Optional: the engine from another git revision, for side-by-side
# comparisons (-DFACE_SIM_OLD_REV=main).
if(FACE_SIM_OLD_REV)
  set(OLD ${CMAKE_BINARY_DIR}/old)
  foreach(f include/leor/mochi_eyes_engine.hpp include/leor/display_backend.hpp
            include/leor/config.hpp src/mochi_eyes_engine.cpp)
    get_filename_component(d ${OLD}/${f} DIRECTORY)
    file(MAKE_DIRECTORY ${d})
    execute_process(
      COMMAND git show ${FACE_SIM_OLD_REV}:components/leor_core/${f}
      WORKING_DIRECTORY ${REPO}
      OUTPUT_FILE ${OLD}/${f})
  endforeach()
  add_executable(face_sim_old main.cpp ${OLD}/src/mochi_eyes_engine.cpp)
  target_include_directories(face_sim_old PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/shim ${CMAKE_CURRENT_LIST_DIR} ${OLD}/include)
  target_compile_definitions(face_sim_old PRIVATE SIM_OLD_ENGINE)
  target_link_libraries(face_sim_old PRIVATE u8g2_host)
  target_compile_options(face_sim_old PRIVATE -O2 -w)
endif()
