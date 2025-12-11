cmake_minimum_required(VERSION 3.5)

project(TAG.Plugin.Mysql)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../bins/plugins/${PROJECT_NAME})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../bins/plugins/${PROJECT_NAME})
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../bins/plugins/${PROJECT_NAME})

add_definitions(-D_MYSQL_API_EXPORT)

remove_definitions(-DUNICODE)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
file(GLOB SRC_FILES *.cpp *.c *h)

add_library(${PROJECT_NAME} SHARED
    ${SRC_FILES}
    
    
)



set(SYS_LIBS
)

set(3RD_LIBS
    zip/zlib1
    libxl/libxl64
     
)


set(LOCAL_LIBS 


    TAG.Coroutine.ThreadPool
    TAG.Coroutine.Loop
    TAG.Coroutine.Mysql
    TAG.Framework

)

include_directories(${CMAKE_SOURCE_DIR}/libs/utils/include)
include_directories(${CMAKE_SOURCE_DIR}/libs/dispatcher/include)
include_directories(${CMAKE_SOURCE_DIR}/libs/channel/include)
include_directories(${CMAKE_SOURCE_DIR}/libs/log/include)
target_link_libraries(${PROJECT_NAME} PRIVATE 
    ${CMAKE_SOURCE_DIR}/libs/utils/lib/TAG.Utils.lib
    ${CMAKE_SOURCE_DIR}/libs/dispatcher/lib/TAG.Plugin.Dispatcher.lib
    ${CMAKE_SOURCE_DIR}/libs/channel/lib/TAG.Network.Channel.lib
    ${CMAKE_SOURCE_DIR}/libs/log/lib/TAG.Coroutine.Log.lib
        
    ${SYS_LIBS}
    ${LOCAL_LIBS}
    ${3RD_LIBS}
)
