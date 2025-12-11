# CMakeLists.txt for QXlsx Library

cmake_minimum_required(VERSION 3.16)

project(QXlsx
    VERSION 1.4.4
    LANGUAGES CXX
)

if(NOT DEFINED ENV{QT_DIR})
	message("Not Define QT_DIR")
else()
    message("QT_DIR: $ENV{QT_DIR}")

    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../bins/dlls/${PROJECT_NAME})
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../bins/dlls/${PROJECT_NAME})
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../bins/dlls/${PROJECT_NAME})

    set(CMAKE_INCLUDE_CURRENT_DIR ON)

    set(CMAKE_PREFIX_PATH $ENV{QT_DIR}) # Qt Kit Dir

    set(CMAKE_AUTOMOC ON)

    find_package(Qt5 COMPONENTS Core Gui REQUIRED)

    set(CMAKE_CXX_STANDARD 11 CACHE STRING "")
    set(CMAKE_CXX_STANDARD_REQUIRED ON)

    # Due historical reasons this value is kept off
    option(BUILD_SHARED_LIBS "Build in shared lib mode" ON)

    set(SRC_FILES
        source/xlsxcellrange.cpp
        source/xlsxcellrange.cpp
        source/xlsxcontenttypes.cpp
        source/xlsxdrawinganchor.cpp
        source/xlsxrichstring.cpp
        source/xlsxworkbook.cpp
        source/xlsxabstractooxmlfile.cpp
        source/xlsxcellreference.cpp
        source/xlsxdatavalidation.cpp
        source/xlsxdrawing.cpp
        source/xlsxsharedstrings.cpp
        source/xlsxworksheet.cpp
        source/xlsxabstractsheet.cpp
        source/xlsxchart.cpp
        source/xlsxdatetype.cpp
        source/xlsxformat.cpp
        source/xlsxsimpleooxmlfile.cpp
        source/xlsxzipreader.cpp
        source/xlsxcell.cpp
        source/xlsxchartsheet.cpp
        source/xlsxdocpropsapp.cpp
        source/xlsxmediafile.cpp
        source/xlsxstyles.cpp
        source/xlsxzipwriter.cpp
        source/xlsxcellformula.cpp
        source/xlsxcolor.cpp
        source/xlsxdocpropscore.cpp
        source/xlsxnumformatparser.cpp
        source/xlsxtheme.cpp
        source/xlsxcelllocation.cpp
        source/xlsxconditionalformatting.cpp
        source/xlsxdocument.cpp
        source/xlsxrelationships.cpp
        source/xlsxutility.cpp
        header/xlsxabstractooxmlfile_p.h
        header/xlsxchartsheet_p.h
        header/xlsxdocpropsapp_p.h
        header/xlsxformat_p.h
        header/xlsxsharedstrings_p.h
        header/xlsxworkbook_p.h
        header/xlsxabstractsheet_p.h
        header/xlsxcolor_p.h
        header/xlsxdocpropscore_p.h
        header/xlsxmediafile_p.h
        header/xlsxsimpleooxmlfile_p.h
        header/xlsxworksheet_p.h
        header/xlsxcellformula_p.h
        header/xlsxconditionalformatting_p.h
        header/xlsxdocument_p.h
        header/xlsxnumformatparser_p.h
        header/xlsxstyles_p.h
        header/xlsxzipreader_p.h
        header/xlsxcell_p.h
        header/xlsxcontenttypes_p.h
        header/xlsxdrawinganchor_p.h
        header/xlsxrelationships_p.h
        header/xlsxtheme_p.h
        header/xlsxzipwriter_p.h
        header/xlsxchart_p.h
        header/xlsxdatavalidation_p.h
        header/xlsxdrawing_p.h
        header/xlsxrichstring_p.h
        header/xlsxutility_p.h
    )

    set(QXLSX_PUBLIC_HEADERS
        header/xlsxabstractooxmlfile.h
        header/xlsxabstractsheet.h
        header/xlsxabstractsheet_p.h
        header/xlsxcellformula.h
        header/xlsxcell.h
        header/xlsxcelllocation.h
        header/xlsxcellrange.h
        header/xlsxcellreference.h
        header/xlsxchart.h
        header/xlsxchartsheet.h
        header/xlsxconditionalformatting.h
        header/xlsxdatavalidation.h
        header/xlsxdatetype.h
        header/xlsxdocument.h
        header/xlsxformat.h
        header/xlsxglobal.h
        header/xlsxrichstring.h
        header/xlsxworkbook.h
        header/xlsxworksheet.h
    )

    add_library(QXlsx
        ${SRC_FILES}
        ${QXLSX_PUBLIC_HEADERS}
    )

    target_compile_definitions(QXlsx PRIVATE
        QT_NO_KEYWORDS
        QT_NO_CAST_TO_ASCII
        QT_NO_CAST_FROM_ASCII
        QT_NO_URL_CAST_FROM_STRING
        QT_NO_CAST_FROM_BYTEARRAY
        QT_USE_QSTRINGBUILDER
        QT_NO_SIGNALS_SLOTS_KEYWORDS
        QT_USE_FAST_OPERATOR_PLUS
        QT_DISABLE_DEPRECATED_BEFORE=0x060200
    )

    target_compile_features(QXlsx INTERFACE cxx_std_11)

    if (BUILD_SHARED_LIBS)
        target_compile_definitions(QXlsx PUBLIC QXlsx_SHAREDLIB)
    endif()

    target_link_libraries(${PROJECT_NAME}
    Qt5::Core
    Qt5::GuiPrivate
    )

    target_include_directories(QXlsx
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/header
    )
endif()