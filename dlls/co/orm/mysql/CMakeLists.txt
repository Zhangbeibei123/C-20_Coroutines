cmake_minimum_required(VERSION 3.5)

project(TAG.Coroutine.Mysql)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../bins/dlls/${PROJECT_NAME})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../bins/dlls/${PROJECT_NAME})
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../bins/dlls/${PROJECT_NAME})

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
    mysql/lib/libmysql
)

set(LOCAL_LIBS 


    TAG.Coroutine.ThreadPool
    TAG.Coroutine.Loop
)

include_directories(${CMAKE_SOURCE_DIR}/libs/utils/include)
    target_link_libraries(${PROJECT_NAME} PRIVATE 
        ${CMAKE_SOURCE_DIR}/libs/utils/lib/TAG.Utils.lib
        ${SYS_LIBS}
        ${LOCAL_LIBS}
        ${3RD_LIBS}
    )

