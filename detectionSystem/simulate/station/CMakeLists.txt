cmake_minimum_required(VERSION 3.5)

project(AAdectect.Tools.Simulate)

if(NOT DEFINED ENV{QT_DIR})
	message("Not Define QT_DIR")
else()
    message("QT_DIR: $ENV{QT_DIR}")

    set(CMAKE_PREFIX_PATH $ENV{QT_DIR}) # Qt Kit Dir

    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../bins/${PROJECT_NAME})
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../bins/${PROJECT_NAME})
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../bins/${PROJECT_NAME})

    remove_definitions(-DUNICODE)

    set(CMAKE_AUTOUIC ON)
    set(CMAKE_AUTOMOC ON)
    set(CMAKE_AUTORCC ON)

    find_package(Qt5 COMPONENTS Widgets REQUIRED)

    # 生成可执行文件
    add_executable(${PROJECT_NAME} WIN32
        main.cpp

        ${CMAKE_SOURCE_DIR}/includes/utils/create_dump.cpp
    )

    

    set(SYS_LIBS
        ws2_32

        Qt5::Widgets
    )

    set(3RD_LIBS
        zip/zlib1
    )

    set(LOCAL_LIBS 

        
        TAG.Coroutine.ThreadPool
        TAG.Coroutine.Loop

        TAG.Framework

    )

    # 链接main文件所需的库
    include_directories(${CMAKE_SOURCE_DIR}/libs/utils/include)
    include_directories(${CMAKE_SOURCE_DIR}/libs/dispatcher/include)
    include_directories(${CMAKE_SOURCE_DIR}/libs/log/include)
    target_link_libraries(${PROJECT_NAME} PRIVATE 
        ${CMAKE_SOURCE_DIR}/libs/utils/lib/TAG.Utils.lib
        ${CMAKE_SOURCE_DIR}/libs/dispatcher/lib/TAG.Plugin.Dispatcher.lib
        ${CMAKE_SOURCE_DIR}/libs/log/lib/TAG.Coroutine.Log.lib
        
        ${SYS_LIBS}
        ${LOCAL_LIBS}
        ${3RD_LIBS}
    )

    # 连接 主界面 + 分界面
    set(PLUGIN_LIBS


        detect.Tools.Simulate.Plugin.MainWindow

        AAdetect.Tools.Simulate.Plugin.Emulator.Contrast
        AAdetect.Tools.Simulate.Plugin.Emulator.Detect
        AAdetect.Tools.Simulate.Plugin.Emulator.Playbackrr
    )

    add_dependencies(${PROJECT_NAME}
        ${PLUGIN_LIBS}
    )

    # 将动态库从bin下拷贝到exe文件目录下
    COPY_DLLS(PRJ_NAME ${PROJECT_NAME} 3RD_LIBS ${3RD_LIBS} LOCAL_LIBS ${LOCAL_LIBS} PLUGIN_LIBS ${PLUGIN_LIBS})
endif()