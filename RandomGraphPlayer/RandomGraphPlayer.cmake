add_executable(RandomGraphPlayer

    RandomGraphPlayer/src/Application.h
    RandomGraphPlayer/src/Application.c

    RandomGraphPlayer/src/EntryPoint.c
    RandomGraphPlayer/src/Core.h

    RandomGraphPlayer/src/Log/Log.h
    RandomGraphPlayer/src/Log/Log.c

    RandomGraphPlayer/src/Window/Window.h
    RandomGraphPlayer/src/Window/Window.c

    RandomGraphPlayer/src/Event/Event.h

    RandomGraphPlayer/src/Renderer/Vertex.h
    RandomGraphPlayer/src/Renderer/Renderer.h
    RandomGraphPlayer/src/Renderer/Renderer.c
    RandomGraphPlayer/src/Renderer/Camera.h
    RandomGraphPlayer/src/Renderer/Camera.c
    RandomGraphPlayer/src/Renderer/Text.h
    RandomGraphPlayer/src/Renderer/Text.c

    RandomGraphPlayer/src/Utils/List.h
    RandomGraphPlayer/src/Utils/List.c
    RandomGraphPlayer/src/Utils/String.h
    RandomGraphPlayer/src/Utils/String.c
    RandomGraphPlayer/src/Utils/ThreadPool.h
    RandomGraphPlayer/src/Utils/ThreadPool.c

    RandomGraphPlayer/src/Editor/GraphData.h
    RandomGraphPlayer/src/Editor/GraphData.c
    RandomGraphPlayer/src/Editor/GraphLoop.h
    RandomGraphPlayer/src/Editor/GraphLoop.c
    RandomGraphPlayer/src/Editor/GraphPlayer.h
    RandomGraphPlayer/src/Editor/GraphPlayer.c

    RandomGraphPlayer/src/Editor/Nuklear/EditorGUI.h
    RandomGraphPlayer/src/Editor/Nuklear/EditorGUI.c

    RandomGraphPlayer/src/Editor/Nuklear/EditorGUIFields.h
    RandomGraphPlayer/src/Editor/Nuklear/EditorGUIFields.c

    RandomGraphPlayer/src/Editor/Modelisations/BasicDFS.h
    RandomGraphPlayer/src/Editor/Modelisations/BasicDFS.c
    RandomGraphPlayer/src/Editor/Modelisations/BasicBFS.h
    RandomGraphPlayer/src/Editor/Modelisations/BasicBFS.c
    RandomGraphPlayer/src/Editor/Modelisations/BellmanFord.h
    RandomGraphPlayer/src/Editor/Modelisations/BellmanFord.c
    RandomGraphPlayer/src/Editor/Modelisations/Dijkstra.h
    RandomGraphPlayer/src/Editor/Modelisations/Dijkstra.c

    RandomGraphPlayer/src/GUILayer/GUILayer.h
    RandomGraphPlayer/src/GUILayer/GUILayer.c
    RandomGraphPlayer/src/GUILayer/nuklearGlfwGL3.h
)

target_link_libraries(RandomGraphPlayer PRIVATE
    glfw
    glad
    Mathilda
    freetype
)

target_include_directories(RandomGraphPlayer PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/RandomGraphPlayer/src/
    ${CMAKE_CURRENT_SOURCE_DIR}/RandomGraphPlayer/vendors/GLFW/glfw/include
    ${CMAKE_CURRENT_SOURCE_DIR}/RandomGraphPlayer/vendors/glad/glad/include
    ${CMAKE_CURRENT_SOURCE_DIR}/RandomGraphPlayer/vendors/nuklear/nuklear
    ${CMAKE_CURRENT_SOURCE_DIR}/RandomGraphPlayer/vendors/Mathilda/Mathilda/Mathilda/include
    ${CMAKE_CURRENT_SOURCE_DIR}/RandomGraphPlayer/vendors/FreeType/freetype/include
)

set_target_properties(RandomGraphPlayer PROPERTIES
    OUTPUT_NAME RandomGraphPlayer.out
    ARCHIVE_OUTPUT_DIRECTORY ${OUTPUT_DIR}/RandomGraphPlayer
    LIBRARY_OUTPUT_DIRECTORY ${OUTPUT_DIR}/RandomGraphPlayer
    RUNTIME_OUTPUT_DIRECTORY ${OUTPUT_DIR}/RandomGraphPlayer
)
