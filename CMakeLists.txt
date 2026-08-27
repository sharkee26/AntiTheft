# SPDX-FileCopyrightText: 2024 Open Mobile Platform LLC <community@omp.ru>
# SPDX-License-Identifier: BSD-3-Clause

cmake_minimum_required(VERSION 3.15)
project(ru.auroraos.AntiTheft CXX)

if(CMAKE_SYSTEM_PROCESSOR MATCHES "^arm")
    set(CMAKE_SYSTEM_PROCESSOR "armv7l")
endif()

set(TFLITE_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/vendor/${CMAKE_SYSTEM_PROCESSOR}_${AURORA_TARGET_MAJOR_VERSION}")

find_package(Qt5 COMPONENTS Core Network Qml Gui Quick Sensors LinguistTools Concurrent REQUIRED)
find_package(Threads REQUIRED)
find_package(absl REQUIRED NO_DEFAULT_PATH PATHS "${TFLITE_ROOT}/lib/cmake/absl")

include(FindPkgConfig)
pkg_search_module(AURORA auroraapp REQUIRED)
pkg_search_module(AURORA auroraapp_i18n REQUIRED)

set(CMAKE_AUTOMOC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_CXX_STANDARD 17)

set(short_name AntiTheft)

file(GLOB TsFiles "translations/*.ts")
qt5_add_translation(QmFiles ${TsFiles})

add_compile_definitions(EGL_NO_X11)
add_compile_definitions(AURORA_MAJOR_VERSION=${AURORA_TARGET_MAJOR_VERSION})

set(SOURCES
    src/main.cpp
    src/sensormanager.cpp
    src/featurebuilder.cpp
    src/sensormodel.cpp

    src/workers/tfliteservice.cpp
)

set(HEADERS
    src/sensormanager.h
    src/featurebuilder.h
    src/sensormodel.h
    src/scaler.h

    src/workers/tfliteservice.h
    src/tfmodel.h
)

set(CMAKE_SKIP_RPATH FALSE)
set(CMAKE_BUILD_WITH_INSTALL_RPATH TRUE)
set(CMAKE_INSTALL_RPATH "${CMAKE_INSTALL_PREFIX}/share/${PROJECT_NAME}/lib")

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS} ${QmFiles})
target_compile_definitions(${PROJECT_NAME} PRIVATE
    $<$<OR:$<CONFIG:Debug>,$<CONFIG:RelWithDebInfo>>:QT_QML_DEBUG>
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
        $<BUILD_INTERFACE:${AURORA_INCLUDE_DIRS}>
        ${TFLITE_ROOT}/include/
        ${CMAKE_CURRENT_SOURCE_DIR}/src/
)

set(LIBRARIES
    libtensorflow-lite

    libfft2d_fftsg
    libfft2d_fftsg2d

    libflatbuffers

    libruy_ctx
    libruy_allocator
    libruy_frontend
    libruy_context
    libruy_context_get_ctx
    libruy_apply_multiplier
    libruy_prepacked_cache
    libruy_tune
    libruy_cpuinfo
    libruy_system_aligned_alloc
    libruy_prepare_packed_matrices
    libruy_trmul
    libruy_block_map
    libruy_denormal
    libruy_thread_pool
    libruy_blocking_counter
    libruy_wait
    libruy_kernel_arm
    libruy_kernel_avx2_fma
    libruy_kernel_avx512
    libruy_kernel_avx
    libruy_pack_arm
    libruy_pack_avx2_fma
    libruy_pack_avx512
    libruy_pack_avx
    libruy_have_built_path_for_avx2_fma
    libruy_have_built_path_for_avx512
    libruy_have_built_path_for_avx
    libruy_profiler_instrumentation
    libruy_profiler_profiler

    libeight_bit_int_gemm
    libfarmhash
    libpthreadpool
    libcpuinfo
)

foreach(LIBRARY ${LIBRARIES})
    add_library(${LIBRARY} STATIC IMPORTED)
    set_property(TARGET ${LIBRARY} PROPERTY IMPORTED_LOCATION ${TFLITE_ROOT}/lib/${LIBRARY}.a)
endforeach()

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt5::Quick
    Qt5::Sensors
    Qt5::Concurrent
    Threads::Threads
    ${AURORA_LDFLAGS}
    ${LIBRARIES}
    absl::any
    absl::flat_hash_map
    absl::flags
    absl::hash
    absl::status
    absl::strings
    absl::synchronization
    absl::variant
    ${CMAKE_DL_LIBS}
)

install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(DIRECTORY qml
    DESTINATION share/${PROJECT_NAME}
)
install(DIRECTORY models
    DESTINATION share/${PROJECT_NAME}
)

foreach(_file IN LISTS QmFiles)
    get_filename_component(_filename "${_file}" NAME)
    string(REPLACE "${short_name}" "${PROJECT_NAME}" _full_filename "${_filename}")
    install(FILES ${_file} DESTINATION share/${PROJECT_NAME}/translations RENAME ${_full_filename})
endforeach()

set(IconSize 86x86 108x108 128x128 172x172)
foreach(_size IN LISTS IconSize)
    install(FILES icons/${_size}/${PROJECT_NAME}.png DESTINATION share/icons/hicolor/${_size}/apps)
endforeach()

install(FILES ${PROJECT_NAME}.desktop
    DESTINATION share/applications
)

# Get the other files reachable from the project tree in Qt Creator
file(GLOB_RECURSE IconFiles "icons" "*.png")
set(RESOURCE_FILES ${IconFiles})

file(GLOB_RECURSE QmlFiles "qml/*.qml")

add_custom_target(distfiles
    SOURCES
        ${PROJECT_NAME}.desktop
        rpm/${PROJECT_NAME}.spec
        rpm/${PROJECT_NAME}.changes.in
        rpm/${PROJECT_NAME}.changes.run.in
        ${QmlFiles}
        ${TsFiles}
        ${IconFiles})

file(WRITE "${CMAKE_BINARY_DIR}/QtCreatorDeployment.txt"
    "${CMAKE_INSTALL_PREFIX}
${CMAKE_BINARY_DIR}/${PROJECT_NAME}:bin
")
