cmake_minimum_required(VERSION 3.5)

project(AAdetect.Tools.Simulate.Plugin.Emulator.Contrast)

if(NOT DEFINED ENV{QT_DIR})
	message("Not Define QT_DIR")
else()
    message("QT_DIR: $ENV{QT_DIR}")

    set(CMAKE_PREFIX_PATH $ENV{QT_DIR}) # Qt Kit Dir

    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../bins/plugins/${PROJECT_NAME})
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../bins/plugins/${PROJECT_NAME})
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../bins/plugins/${PROJECT_NAME})

    remove_definitions(-DUNICODE)

    set(CMAKE_AUTOUIC ON)
    set(CMAKE_AUTOMOC ON)
    set(CMAKE_AUTORCC ON)

    find_package(Qt5 COMPONENTS Widgets REQUIRED)

    find_package(Qt5 REQUIRED COMPONENTS Core SerialPort)

    file(GLOB SRC_FILES *.cpp *.c *.ui)

    add_library(${PROJECT_NAME} SHARED
        ${SRC_FILES}   
    )

    set(SYS_LIBS
        Qt5::Widgets
        # winSocket¿â
        ws2_32
        Qt5::Core
        Qt5::SerialPort
    )

    set(3RD_LIBS
         
    )

    set(LOCAL_LIBS 

        TAG.Coroutine.ThreadPool
        TAG.Coroutine.Loop
        TAG.Coroutine.Sqlite3

        TAG.Framework
        AAdetect.Tools.Simulate.Plugin.Emulator
        
        # TAG.Files.Interface

    )

    include_directories(${CMAKE_SOURCE_DIR}/libs/utils/include)
    include_directories(${CMAKE_SOURCE_DIR}/libs/channel/include)
    include_directories(${CMAKE_SOURCE_DIR}/libs/log/include)
    target_link_libraries(${PROJECT_NAME} PRIVATE 
        ${CMAKE_SOURCE_DIR}/libs/utils/lib/TAG.Utils.lib
        ${CMAKE_SOURCE_DIR}/libs/channel/lib/TAG.Network.Channel.lib
        ${CMAKE_SOURCE_DIR}/libs/log/lib/TAG.Coroutine.Log.lib
        ${SYS_LIBS}
        ${LOCAL_LIBS}
        ${3RD_LIBS}
    )
    

endif()