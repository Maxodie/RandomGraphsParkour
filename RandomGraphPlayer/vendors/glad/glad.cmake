add_library( glad
    RandomGraphPlayer/vendors/glad/glad/src/glad.c
    RandomGraphPlayer/vendors/glad/glad/include/glad/glad.h
    RandomGraphPlayer/vendors/glad/glad/include/KHR/khrplatform.h
)

target_compile_options(glad PRIVATE
    -o3
)

set_target_properties(glad PROPERTIES
    OUTPUT_NAME glad
    ARCHIVE_OUTPUT_DIRECTORY ${OUTPUT_DIR}/glad
    LIBRARY_OUTPUT_DIRECTORY ${OUTPUT_DIR}/glad
    RUNTIME_OUTPUT_DIRECTORY ${OUTPUT_DIR}/glad
)

target_include_directories(glad PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/RandomGraphPlayer/vendors/glad/glad/include
)
