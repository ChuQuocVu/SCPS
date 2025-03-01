cmake_minimum_required(VERSION 3.16)

project(SCPS VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Sql Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Sql Widgets)


include_directories(
    ${CMAKE_SOURCE_DIR}/Core/include
    ${CMAKE_SOURCE_DIR}/Service/include
    ${CMAKE_SOURCE_DIR}/View/include
    ${CMAKE_SOURCE_DIR}/CoS/include
    ${CMAKE_SOURCE_DIR}/Vendors/include
)

file(GLOB_RECURSE CORE_SOURCES 
    ${CMAKE_SOURCE_DIR}/Core/include/*.h
    ${CMAKE_SOURCE_DIR}/Core/src/*.cpp
)

file(GLOB_RECURSE VIEW_SOURCES 
    ${CMAKE_SOURCE_DIR}/View/include/*.h
    ${CMAKE_SOURCE_DIR}/View/src/*.cpp
)

file(GLOB_RECURSE SERVICE_SOURCES
    ${CMAKE_SOURCE_DIR}/Service/include/*.h
    ${CMAKE_SOURCE_DIR}/Service/src/*.cpp
)

file(GLOB_RECURSE COS_SOURCES
    ${CMAKE_SOURCE_DIR}/CoS/include/*.h
    ${CMAKE_SOURCE_DIR}/CoS/src/*.cpp
)

# Run all submodules
add_subdirectory(Core)
add_subdirectory(Service)
add_subdirectory(View)
add_subdirectory(CoS)

# Wrap all sub module' source code into PROJECT_SOURCE
set(PROJECT_SOURCES
        main.cpp
        ${CORE_SOURCES}
        ${VIEW_SOURCES}
        ${SERVICE_SOURCES}
        ${COS_SOURCES}
)

set(WINDOW_FLAG 
    WINDOW_RUNNING
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(${PROJECT_NAME}
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        Resource.qrc
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET ${PROJECT_NAME} APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(${PROJECT_NAME} SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(${PROJECT_NAME}
            ${PROJECT_SOURCES}
        )
    endif()
endif()

if(${CMAKE_CXX_COMPILER_ID} STREQUAL MSVC OR (CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_SYSTEM_NAME STREQUAL "Windows"))
    message("Compiler: ${CMAKE_CXX_COMPILER_ID}")
    target_compile_definitions(${PROJECT_NAME} PUBLIC ${WINDOW_FLAG})
endif()

target_link_libraries(${PROJECT_NAME} PRIVATE Qt${QT_VERSION_MAJOR}::Sql Qt${QT_VERSION_MAJOR}::Widgets CoS Core Service View)
#target_compile_options(${PROJECT_NAME} PUBLIC ${Definiation_flag})
target_precompile_headers(${PROJECT_NAME} PUBLIC ${CMAKE_SOURCE_DIR}/Core/include/pch.h)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.${PROJECT_NAME})
endif()
set_target_properties(${PROJECT_NAME} PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS ${PROJECT_NAME}
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
set(ANDROID_ASSETS_DIR "${ANDROID_PACKAGE_SOURCE_DIR}/assets")

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(${PROJECT_NAME})
endif()
