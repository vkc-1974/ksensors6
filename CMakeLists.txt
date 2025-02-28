cmake_minimum_required(VERSION 3.16 FATAL_ERROR)

include(CMakePrintHelpers)

#set(CMAKE_AUTOMOC ON)
#set(CMAKE_AUTOUIC ON)

set(KSENSORS_VERSION "0.0.1")
set(KSENSORS_VERSION_RELEASE_SERVICE_MAJOR "0")
set(KSENSORS_VERSION_RELEASE_SERVICE_MINOR "0")
set(KSENSORS_VERSION_RELEASE_SERVICE_MICRO "1")

project(ksensors5 VERSION ${KSENSORS_VERSION})

if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    SET(CMAKE_INSTALL_PREFIX "/usr" CACHE PATH "set INSTALL_PREFIX to /usr" FORCE)
endif(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)


set(QT_MIN_VERSION "6.6.0")
set(KF_MIN_VERSION "6.5.0")

if(NOT DEFINED KS_QTVERSION OR KS_QTVERSION STREQUAL "")
    set(KS_QTVERSION "6")

    find_package(Qt${KS_QTVERSION} ${QT_MIN_VERSION} QUIET)
    find_package(ECM ${KF_MIN_VERSION} QUIET)

#                     cmake_print_variables(Qt6_FOUND)
#		      cmake_print_variables(ECM_FOUND)

    if(NOT (Qt6_FOUND AND ECM_FOUND))
        set(KS_QTVERSION "")
    endif()
endif()

if(NOT DEFINED KS_QTVERSION OR NOT KS_QTVERSION STREQUAL "6")
    set(QT_MIN_VERSION "5.3.0")
    set(KF_MIN_VERSION "5.2.0")

    set(KS_QTVERSION "5") 
endif()


find_package(ECM ${KF_MIN_VERSION} REQUIRED)

#set(CMAKE_MODULE_PATH ${ksensors5_SOURCE_DIR}/cmake/modules ${ECM_MODULE_PATH})
set(CMAKE_MODULE_PATH ${ECM_MODULE_PATH} ${CMAKE_CURRENT_SOURCE_DIR}/cmake)

include(KDEInstallDirs)
include(KDECMakeSettings)
include(KDECompilerSettings)
include(ECMInstallIcons)
include(FeatureSummary)

#                     cmake_print_variables(KS_QTVERSION)

set(KS_KF_PACKAGE
    StatusNotifierItem
)

if(KS_QTVERSION STREQUAL "5")
    set (KS_QT_PACKAGE
        X11Extras
    )

    set (KS_KF_PACKAGE
        Notifications
    )
endif()

find_package(Qt${KS_QTVERSION} ${QT_MIN_VERSION} CONFIG REQUIRED COMPONENTS
    Core
    Widgets
    Gui
    Multimedia
    Charts
    ${KS_QT_PACKAGE}
)

find_package(KF${KS_QTVERSION} ${KF_MIN_VERSION} REQUIRED COMPONENTS
    CoreAddons
    WidgetsAddons
    DBusAddons
    I18n
    XmlGui    
    WindowSystem
    ${KS_KF_PACKAGE}
)

#                     cmake_print_variables(QT_MIN_VERSION)
#                     cmake_print_variables(KF_MIN_VERSION)
#                     cmake_print_variables(QT_MAJOR_VERSION)
#                     cmake_print_variables(KF_MAJOR_VERSION)
#                     message(FATAL_ERROR "--- STOP ---")
### if(KS_QTVERSION STREQUAL "5")
###    find_package(Phonon4Qt${QT_MAJOR_VERSION} REQUIRED)
### endif()
find_package(Gettext REQUIRED)
find_library(SENSORS_LIBRARY NAMES sensors REQUIRED)
find_program(HDDTEMP_PROGRAM NAMES hddtemp REQUIRED)

feature_summary(WHAT ALL INCLUDE_QUIET_PACKAGES FATAL_ON_MISSING_REQUIRED_PACKAGES)


include_directories(${ksensors_SOURCE_DIR} ${ksensors_BINARY_DIR})

add_definitions(-DQT_MESSAGELOGCONTEXT)


option(USE_UNITY_CMAKE_SUPPORT "Use UNITY cmake support (speedup compile time)" OFF)

set(COMPILE_WITH_UNITY_CMAKE_SUPPORT OFF)
if (USE_UNITY_CMAKE_SUPPORT)
    set(COMPILE_WITH_UNITY_CMAKE_SUPPORT ON)
endif()


add_subdirectory(src)


#kdoctools_install(po)
ki18n_install(po)

