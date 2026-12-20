include_directories(
    ${CMAKE_CURRENT_BINARY_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/
)

include_directories(${INTERFACE_INCLUDE_DIRECTORIES})

set(ksensors6_bin_SRCS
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
    lmsensorsalarms.cpp
    lmsensorschip.cpp
    main.cpp
    palettecfg.cpp
    palettecfgdesign.cpp
    panel.cpp
    panelswindow.cpp
#    panelsgroup.cpp
    processexec.cpp
    procinfo.cpp
    qbarmeter.cpp
    qdialarc.cpp
    qlcdraw.cpp
    qlcdstring.cpp
    qlchart.cpp
#    rampanel.cpp
    sensor.cpp
    sensordevslist.cpp
    sensorpanel.cpp
    sensorscfg.cpp
    sensorscfgdesign.cpp
    sensordev.cpp
#    systemcfg.cpp
#    systemcfgdesign.cpp
#    uptimepanel.cpp
)



qt6_add_executable(ksensors6_bin ${ksensors6_bin_SRCS})
set_target_properties(ksensors6_bin PROPERTIES OUTPUT_NAME ksensors6)
set_target_properties(ksensors6_bin PROPERTIES RUNTIME_OUTPUT_DIRECTORY bin)
#                    message(FATAL_ERROR "--- STOP ---")


set(COMPID sourceforge.net.${CMAKE_PROJECT_NAME})
set(COMPICON ${CMAKE_PROJECT_NAME})

if(DEFINED ENV{FLATPAK_ID})
    set(COMPID $ENV{FLATPAK_ID})
    set(COMPICON ${COMPID})
endif()

string(REGEX MATCH "^([a-z]+)\\.([a-z]+)\\.([a-z]+)" COMPID_MATCH ${COMPID})
set(COMPDOM ${CMAKE_MATCH_2}.${CMAKE_MATCH_1})


target_compile_features(ksensors6_bin PRIVATE cxx_std_20)

target_compile_definitions(ksensors6_bin PRIVATE -DCOMPVERS="${KSENSORS_VERSION}")
target_compile_definitions(ksensors6_bin PRIVATE -DCOMPNAME="${CMAKE_PROJECT_NAME}")
target_compile_definitions(ksensors6_bin PRIVATE -DCOMPICON="${COMPICON}")
target_compile_definitions(ksensors6_bin PRIVATE -DCOMPDOM="${COMPDOM}")
target_compile_definitions(ksensors6_bin PRIVATE -DCOMPID="${COMPID}")

add_library(set-ksensors6-flags INTERFACE)
target_compile_options(set-ksensors6-flags INTERFACE -O0)
#target_link_libraries(app PRIVATE set-ksensors6-flags)


target_link_libraries(ksensors6_bin PRIVATE set-ksensors6-flags
    Qt6::Core
    Qt6::Widgets
    Qt6::Gui
    Qt6::Multimedia
    Qt6::Charts
    KF6::CoreAddons
    KF6::WidgetsAddons
    KF6::DBusAddons
    KF6::I18n
    KF6::XmlGui
    KF6::WindowSystem
    KF6::StatusNotifierItem
    ${SENSORS_LIBRARY}
)
    

file(GLOB ksensors6_bin_ICON pics/*.png)
list(FILTER ksensors6_bin_ICON EXCLUDE REGEX ".*-apps-.*")
file(GLOB ksensors6_bin_SOUND sounds/*.wav)

#cmake_print_variables(ksensors6_bin INSTALL_TARGETS_DEFAULT_ARGS)
#cmake_print_variables(ksensors6_bin ksensors6_bin_ICON)
#cmake_print_variables(KDE_INSTALL_TARGETS_DEFAULT_ARGS)
#cmake_print_variables(KDE_INSTALL_DATADIR)
#cmake_print_variables(KDE_INSTALL_KCFGDIR)
#cmake_print_variables(KDE_INSTALL_KXMLGUIDIR)
#cmake_print_variables(KDE_INSTALL_ICONDIR)
#cmake_print_variables(KDE_INSTALL_SOUNDDIR)
#cmake_print_variables(KDE_INSTALL_DOCBUNDLEDIR)

install(TARGETS ksensors6_bin DESTINATION ${INSTALL_TARGETS_DEFAULT_ARGS})
install(FILES ksensors6ui.rc DESTINATION ${KDE_INSTALL_KXMLGUIDIR}/${CMAKE_PROJECT_NAME})
install(PROGRAMS ksensors6.desktop DESTINATION ${KDE_INSTALL_APPDIR} )
install(FILES ksensors6.desktop DESTINATION ${KDE_INSTALL_AUTOSTARTDIR} )
install(FILES ${ksensors6_bin_ICON} DESTINATION ${KDE_INSTALL_DATADIR}/${CMAKE_PROJECT_NAME}/icons)
install(FILES ${ksensors6_bin_SOUND} DESTINATION ${KDE_INSTALL_DATADIR}/${CMAKE_PROJECT_NAME}/sounds)
install(FILES ${PROJECT_SOURCE_DIR}/doc/en/index.docbook DESTINATION ${KDE_INSTALL_DOCBUNDLEDIR}/en/${CMAKE_PROJECT_NAME})


##set(DOMAIN ksensors6)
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
