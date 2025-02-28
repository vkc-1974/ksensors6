include_directories(
    ${CMAKE_CURRENT_BINARY_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/
)

include_directories(${Qt${QT_MAJOR_VERSION}Core_INCLUDE_DIRS})
include_directories(${INTERFACE_INCLUDE_DIRECTORIES})

set(ksensors_bin_SRCS
    aboutcfgdesign.cpp
#    cpupanel.cpp
#    cputimepanel.cpp
    general.cpp
    generalcfg.cpp
    generalcfgdesign.cpp
    hdsensorslist.cpp
    i8ksensorslist.cpp
    syssensorslist.cpp
#    infopanels.cpp
    ksensors.cpp
    ksensorssplash.cpp
    ksensorsmain.cpp
    ksensorssetting.cpp
    ksensorscfg.cpp
    lmsensor.cpp
    lmsensordockpanel.cpp
    sensorpanel.cpp
    lmsensorsalarms.cpp
    lmsensorscfg.cpp
    lmsensorscfgdesign.cpp
    lmsensorschip.cpp
    sensordevsgroups.cpp
    lmsensorswidget.cpp
    main.cpp
    palettecfg.cpp
    palettecfgdesign.cpp
    panel.cpp
#    panelsgroup.cpp
    processexec.cpp
    procinfo.cpp
    qbarmeter.cpp
    qdialarc.cpp
    qlcdraw.cpp
    qlcdstring.cpp
#    rampanel.cpp
    sensor.cpp
    sensorslist.cpp
#    systemcfg.cpp
#    systemcfgdesign.cpp
#    uptimepanel.cpp
    qlchart.cpp
)

set(ksensors_bin_h_MOC
    aboutcfgdesign.h
#    cpupanel.h
#    cputimepanel.h
    general.h
    generalcfgdesign.h
    generalcfg.h
    hdsensorslist.h
    i8ksensorslist.h
    syssensorslist.h
#    infopanels.h
    ksensors.h
    ksensorssplash.h
    ksensorsmain.h
    ksensorssetting.h
    ksensorscfg.h
    lmsensordockpanel.h
    lmsensor.h
    sensorpanel.h
    lmsensorsalarms.h
    lmsensorscfgdesign.h
    lmsensorscfg.h
    lmsensorschip.h
    sensordevsgroups.h
    lmsensorswidget.h
    palettecfgdesign.h
    palettecfg.h
    panel.h
#    panelsgroup.h
    processexec.h
    procinfo.h
    qbarmeter.h
    qdialarc.h
    qlcddraw.h
    qlcdstring.h
#    rampanel.h
    sensor.h
    sensorslist.h
#    systemcfgdesign.h
#    systemcfg.h
#    uptimepanel.h
    qlchart.h
)


if(QT_MAJOR_VERSION EQUAL 5)
    add_executable(ksensors_bin ${ksensors_bin_SRCS})
#    qt5_wrap_cpp(ksensors_bin ksensors_bin_SRCS ksensors_bin_h_MOC)
else()    
    qt6_add_executable(ksensors_bin ${ksensors_bin_SRCS})
#    qt6_wrap_cpp(ksensors_bin ${ksensors_bin_SRCS} ${ksensors_bin_h_MOC})
endif()    
set_target_properties(ksensors_bin PROPERTIES OUTPUT_NAME ksensors5)
set_target_properties(ksensors_bin PROPERTIES RUNTIME_OUTPUT_DIRECTORY bin)
#                    message(FATAL_ERROR "--- STOP ---")


set(COMPID sourceforge.net.${CMAKE_PROJECT_NAME})
set(COMPICON ${CMAKE_PROJECT_NAME})

if(DEFINED ENV{FLATPAK_ID})
    set(COMPID $ENV{FLATPAK_ID})
    set(COMPICON ${COMPID})
endif()

string(REGEX MATCH "^([a-z]+)\\.([a-z]+)\\.([a-z]+)" COMPID_MATCH ${COMPID})
set(COMPDOM ${CMAKE_MATCH_2}.${CMAKE_MATCH_1})


target_compile_features(ksensors_bin PRIVATE cxx_std_20)

target_compile_definitions(ksensors_bin PRIVATE -DCOMPVERS="${KSENSORS_VERSION}")
target_compile_definitions(ksensors_bin PRIVATE -DCOMPNAME="${CMAKE_PROJECT_NAME}")
target_compile_definitions(ksensors_bin PRIVATE -DCOMPICON="${COMPICON}")
target_compile_definitions(ksensors_bin PRIVATE -DCOMPDOM="${COMPDOM}")
target_compile_definitions(ksensors_bin PRIVATE -DCOMPID="${COMPID}")

add_library(set-ksensors-flags INTERFACE)
target_compile_options(set-ksensors-flags INTERFACE -O0)
#target_link_libraries(app PRIVATE set-ksensors-flags)


set(KS_LIBRARIES
    KF${QT_MAJOR_VERSION}::StatusNotifierItem
)

if(KS_QTVERSION STREQUAL "5")
    set(KS_LIBRARIES
        Qt${QT_MAJOR_VERSION}::X11Extras
        KF${QT_MAJOR_VERSION}::Notifications
###	Phonon::phonon4qt${QT_MAJOR_VERSION}
    )
endif()

target_link_libraries( ksensors_bin PRIVATE set-ksensors-flags
    Qt${QT_MAJOR_VERSION}::Core
    Qt${QT_MAJOR_VERSION}::Widgets
    Qt${QT_MAJOR_VERSION}::Gui
    Qt${QT_MAJOR_VERSION}::Multimedia
    Qt${QT_MAJOR_VERSION}::Charts
    KF${QT_MAJOR_VERSION}::CoreAddons
    KF${QT_MAJOR_VERSION}::WidgetsAddons
    KF${QT_MAJOR_VERSION}::DBusAddons
    KF${QT_MAJOR_VERSION}::I18n
    KF${QT_MAJOR_VERSION}::XmlGui
    KF${QT_MAJOR_VERSION}::WindowSystem
    ${SENSORS_LIBRARY}
    ${KS_LIBRARIES}
)
    

file(GLOB ksensors_bin_ICON pics/*.png)
list(FILTER ksensors_bin_ICON EXCLUDE REGEX ".*-apps-.*")
file(GLOB ksensors_bin_SOUND sounds/*.wav)

#cmake_print_variables(ksensors_bin INSTALL_TARGETS_DEFAULT_ARGS)
#cmake_print_variables(ksensors_bin ksensors_bin_ICON)
#cmake_print_variables(KDE_INSTALL_TARGETS_DEFAULT_ARGS)
#cmake_print_variables(KDE_INSTALL_DATADIR)
#cmake_print_variables(KDE_INSTALL_KCFGDIR)
#cmake_print_variables(KDE_INSTALL_KXMLGUIDIR)
#cmake_print_variables(KDE_INSTALL_ICONDIR)
#cmake_print_variables(KDE_INSTALL_SOUNDDIR)
#cmake_print_variables(KDE_INSTALL_DOCBUNDLEDIR)

install(TARGETS ksensors_bin DESTINATION ${INSTALL_TARGETS_DEFAULT_ARGS})
install(FILES ksensors5ui.rc DESTINATION ${KDE_INSTALL_KXMLGUIDIR}/${CMAKE_PROJECT_NAME})
install(PROGRAMS ksensors5.desktop DESTINATION ${KDE_INSTALL_APPDIR} )
install(FILES ksensors5.desktop DESTINATION ${KDE_INSTALL_AUTOSTARTDIR} )
install(FILES ${ksensors_bin_ICON} DESTINATION ${KDE_INSTALL_DATADIR}/${CMAKE_PROJECT_NAME}/icons)
install(FILES ${ksensors_bin_SOUND} DESTINATION ${KDE_INSTALL_DATADIR}/${CMAKE_PROJECT_NAME}/sounds)
install(FILES ${PROJECT_SOURCE_DIR}/doc/en/index.docbook DESTINATION ${KDE_INSTALL_DOCBUNDLEDIR}/en/${CMAKE_PROJECT_NAME})


##set(DOMAIN ksensors5)
##set(POT_FILE ${DOMAIN}.pot)
##file(GLOB PO_FILES ${PROJECT_SOURCE_DIR}/po/*.po)

##foreach(PO_FILE ${PO_FILES})
##    get_filename_component(LANG ${PO_FILE} NAME_WE)
#    GETTEXT_PROCESS_PO_FILES(${LANG} ALL PO_FILES ${PO_FILE})

##    if(EXISTS "${PROJECT_SOURCE_DIR}/po/${LANG}.gmo")
##      set(INSTALL_DIR ${SHARE_INSTALL_PREFIX}/locale/${LANG}/LC_MESSAGES)
##      install(FILES ${PROJECT_SOURCE_DIR}/po/${LANG}.gmo
##        DESTINATION ${INSTALL_DIR}
##        RENAME ${DOMAIN}.mo)
##    endif()	  
##endforeach(PO_FILE)


add_subdirectory(pics)
