cmake_minimum_required(VERSION 3.5)

project(CPDectecProject)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_definitions(-D_HAS_STD_BYTE=0)
add_definitions(-DWIN32_LEAN_AND_MEAN)

add_compile_options($<$<CXX_COMPILER_ID:MSVC>:/MP>)

include_directories(
    # dlls
    dlls
    dlls/co
    dlls/network
    
    dlls/plugins
    dlls/utils

    # includes
    includes
    includes/kernal
    includes/mfc

    # 3rd
    3rd

    # libs
    ../libs
    ../libs/zip 
    ../libs/fmt
    ../libs/rapidjson/include
    ../libs/oci/include
    ../libs/mysql/include
    ../libs/tcmalloc/include
    ../libs/json/include
    ../libs/json/src
    ../libs/kafka
    ../libs/ChartCtrl
    ../libs/GridCtrl
    ../libs/opencv/build/include
)

link_directories(../libs)

file(GLOB_RECURSE SCHEMATICS_SRCS
    includes/E-Schematics/*.c
    includes/E-Schematics/*.cpp
)

file(GLOB_RECURSE MFC_SRCS
    includes/mfc/*.c
    includes/mfc/*.cpp
)

file(GLOB_RECURSE SKINBUTTON_SRCS
    includes/control/skinButton/*.c
    includes/control/skinButton/*.cpp
)

file(GLOB_RECURSE LIMITEDIT_SRCS
    includes/control/LimitEdit/*.c
    includes/control/LimitEdit/*.cpp
)

file(GLOB_RECURSE WEBCTROL_SRCS
    includes/control/webctrol/*.c
    includes/control/webctrol/*.cpp
)


add_subdirectory(3rd)

add_subdirectory(dlls)

# 定义copy_dlls函数，将指定动态库拷贝到exe文件目录下
# 需要在函数中调用3rd dlls下的库， 按照顺序，放在库文件之后
function(COPY_DLLS)
    set(options)  # 参数1
    set(one_value_keywords PRJ_NAME)  # 参数2
    set(multi_value_keywords 3RD_LIBS LOCAL_LIBS PLUGIN_LIBS)  # 参数3--- 传入需要拷贝的dll文件
    cmake_parse_arguments(GEN "${options}" "${one_value_keywords}" "${multi_value_keywords}" ${ARGN}) # 将dll库以GEN开头命名

    set(RUNTIME_3RD_DLLS ${GEN_3RD_LIBS})
    set(RUNTIME_LOCAL_DLLS ${GEN_LOCAL_LIBS})
    set(RUNTIME_PLUGIN_DLLS ${GEN_PLUGIN_LIBS})

    foreach(LIB ${GEN_PLUGIN_LIBS})    # 遍历封装的插件库--- 具体包含的dll在对应的cmakelists.txt文件下
        message(STATUS "plugin LIB: ${LIB}")
        get_target_property(SUB_LIBS ${LIB} LINK_LIBRARIES)  # 获取该库所连接的库
        message(STATUS "plugin Linked libraries: ${SUB_LIBS}")
        foreach(SUB_LIB ${SUB_LIBS})
            STRING(FIND ${SUB_LIB} "Qt" pos) # remove qt
            if(pos EQUAL -1)
                if(TARGET ${SUB_LIB})
                    list(APPEND RUNTIME_LOCAL_DLLS ${SUB_LIB})
                elseif(EXISTS ${CMAKE_SOURCE_DIR}/../libs/${SUB_LIB}.dll)
                    list(APPEND RUNTIME_3RD_DLLS ${SUB_LIB})
                endif()
            endif()
        endforeach()
    endforeach()

    foreach(LIB ${RUNTIME_LOCAL_DLLS})
    message(STATUS "local Linked libraries: ${LIBS}")
        get_target_property(SUB_LIBS ${LIB} LINK_LIBRARIES)
        foreach(SUB_LIB ${SUB_LIBS})
            if(EXISTS ${CMAKE_SOURCE_DIR}/../libs/${SUB_LIB}.dll)
                list(APPEND RUNTIME_3RD_DLLS ${SUB_LIB})
            endif()
        endforeach()
    endforeach()

    list(REMOVE_DUPLICATES RUNTIME_3RD_DLLS)
    list(REMOVE_DUPLICATES RUNTIME_LOCAL_DLLS)
    list(REMOVE_DUPLICATES RUNTIME_PLUGIN_DLLS)

    get_target_property(OUTPUT_DIR ${GEN_PRJ_NAME} RUNTIME_OUTPUT_DIRECTORY)

    file(GLOB DEBUG_PLUGINS ${OUTPUT_DIR}/Debug/*Plugin*.dll)
    file(GLOB RELWITHDEBINFO_PLUGINS ${OUTPUT_DIR}/RelWithDebInfo/*Plugin*.dll)

    foreach(PLUGIN ${DEBUG_PLUGINS})
        add_custom_command(
            TARGET ${GEN_PRJ_NAME}  POST_BUILD 
                COMMAND ${CMAKE_COMMAND} -E remove -f
                $<$<CONFIG:Debug>:${PLUGIN}>
        )
    endforeach()
    foreach(PLUGIN ${RELWITHDEBINFO_PLUGINS})
        add_custom_command(
            TARGET ${GEN_PRJ_NAME}  POST_BUILD 
                COMMAND ${CMAKE_COMMAND} -E remove -f
                $<$<CONFIG:RelWithDebInfo>:${PLUGIN}>
        )
    endforeach()

    foreach(LIB ${RUNTIME_3RD_DLLS})
        add_custom_command(
            TARGET ${GEN_PRJ_NAME}  POST_BUILD 
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                ${CMAKE_SOURCE_DIR}/../libs/${LIB}.dll
                ${OUTPUT_DIR}/$<$<CONFIG:Debug>:Debug>$<$<CONFIG:RelWithDebInfo>:RelWithDebInfo>
        )
    endforeach()

    foreach(LIB ${RUNTIME_LOCAL_DLLS})
        get_target_property(LIB_OUTPUT_DIR ${LIB} LIBRARY_OUTPUT_DIRECTORY)
        add_custom_command(
            TARGET ${GEN_PRJ_NAME}  POST_BUILD 
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                ${LIB_OUTPUT_DIR}/$<$<CONFIG:Debug>:Debug>$<$<CONFIG:RelWithDebInfo>:RelWithDebInfo>/${LIB}.dll
                ${OUTPUT_DIR}/$<$<CONFIG:Debug>:Debug>$<$<CONFIG:RelWithDebInfo>:RelWithDebInfo>
        )
    endforeach()

    foreach(LIB ${RUNTIME_PLUGIN_DLLS})
        get_target_property(LIB_OUTPUT_DIR ${LIB} LIBRARY_OUTPUT_DIRECTORY)
        add_custom_command(
            TARGET ${GEN_PRJ_NAME}  POST_BUILD 
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                ${LIB_OUTPUT_DIR}/$<$<CONFIG:Debug>:Debug>$<$<CONFIG:RelWithDebInfo>:RelWithDebInfo>/${LIB}.dll
                ${OUTPUT_DIR}/$<$<CONFIG:Debug>:Debug>$<$<CONFIG:RelWithDebInfo>:RelWithDebInfo>
        )
    endforeach()

endfunction(COPY_DLLS)

function(SRC_CLASSIFY PRO_NAME)
    get_target_property(PRO_SOURCES ${PRO_NAME} SOURCES)
    foreach(_source IN ITEMS ${PRO_SOURCES})
        get_filename_component(_source_path "${_source}" PATH)
        file(RELATIVE_PATH _source_path_rel "${CMAKE_CURRENT_SOURCE_DIR}" "${_source_path}")
        string(REPLACE "/" "\\" _group_path "${_source_path_rel}")
        source_group("${_group_path}" FILES "${_source}")
    endforeach()
endfunction(SRC_CLASSIFY)

# 需要在tools的cmake中调用 copy_dlls， 按照顺序放在函数之后


# add_subdirectory(tools)
add_subdirectory(detectionSystem)

