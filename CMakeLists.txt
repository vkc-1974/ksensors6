cmake_minimum_required(VERSION 3.16 FATAL_ERROR)

include(CMakePrintHelpers)

set(KSENSORS_VERSION "0.0.1")
set(KSENSORS_VERSION_RELEASE_SERVICE_MAJOR "0")
set(KSENSORS_VERSION_RELEASE_SERVICE_MINOR "0")
set(KSENSORS_VERSION_RELEASE_SERVICE_MICRO "1")

project(ksensors5 VERSION ${KSENSORS_VERSION})


IF(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
  SET(CMAKE_INSTALL_PREFIX "/usr" CACHE PATH "set INSTALL_PREFIX to /usr" FORCE)
ENDIF(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)


set(QT_MIN_VERSION "5.3.0")
set(KF5_MIN_VERSION "5.2.0")

find_package(ECM ${KF5_MIN_VERSION} REQUIRED)

#set(CMAKE_MODULE_PATH ${ksensors5_SOURCE_DIR}/cmake/modules ${ECM_MODULE_PATH})
set(CMAKE_MODULE_PATH ${ECM_MODULE_PATH} ${CMAKE_CURRENT_SOURCE_DIR}/cmake)

include(KDEInstallDirs)
include(KDECMakeSettings)
include(KDECompilerSettings)
include(ECMInstallIcons)
include(FeatureSummary)

find_package(Qt5 ${QT_MIN_VERSION} CONFIG REQUIRED COMPONENTS
    Core
    Widgets
    Gui
    X11Extras
)

find_package(KF5 ${KF5_MIN_VERSION} REQUIRED COMPONENTS
    CoreAddons
    WidgetsAddons
    DBusAddons
    I18n
    XmlGui    
    WindowSystem
    Notifications
)

find_package(Phonon4Qt${QT_MAJOR_VERSION} REQUIRED)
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

