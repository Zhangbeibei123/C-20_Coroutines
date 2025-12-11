cmake_minimum_required(VERSION 3.5)

project(detect.Tools.Simulate.Plugin.MainWindow)

if(NOT DEFINED ENV{QT_DIR})
	message("Not Define QT_DIR")
else()
    message("QT_DIR: $ENV{QT_DIR}")

    set(CMAKE_PREFIX_PATH $ENV{QT_DIR}) # Qt Kit Dir

    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../bins/plugins/${PROJECT_NAME})
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../bins/plugins/${PROJECT_NAME})
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../bins/plugins/${PROJECT_NAME})

    remove_definitions(-DUNICODE)

    add_definitions(-D_MAINWINDOW_API_EXPORT)

    set(CMAKE_AUTOUIC ON)
    set(CMAKE_AUTOMOC ON)
    set(CMAKE_AUTORCC ON)

    find_package(Qt5 COMPONENTS Widgets REQUIRED)

    file(GLOB SRC_FILES *.cpp *.c *.ui)

    add_library(${PROJECT_NAME} SHARED
        ${SRC_FILES}

        
        
        
    )

    

    set(SYS_LIBS
        Qt5::Widgets
    )

    set(3RD_LIBS
         
    )

    set(LOCAL_LIBS 


    TAG.Coroutine.ThreadPool
        TAG.Coroutine.Loop
        TAG.Coroutine.Sqlite3

        TAG.Framework
        AAdetect.Tools.Simulate.Plugin.Emulator
    )

    include_directories(${CMAKE_SOURCE_DIR}/libs/utils/include)
    target_link_libraries(${PROJECT_NAME} PRIVATE 
        ${CMAKE_SOURCE_DIR}/libs/utils/lib/TAG.Utils.lib
        ${CMAKE_SOURCE_DIR}/libs/log/lib/TAG.Coroutine.Log.lib
        ${SYS_LIBS}
        ${LOCAL_LIBS}
        ${3RD_LIBS}
    )

endif()