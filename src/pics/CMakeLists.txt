if(NOT DEFINED ICON_INSTALL_DIR)
    set(ICON_INSTALL_DIR share/icons)
endif()

#                    cmake_print_variables(ICON_INSTALL_DIR)

ecm_install_icons(ICONS
  hicolor/16-apps-ksensors6.png
  hicolor/32-apps-ksensors6.png
  DESTINATION ${ICON_INSTALL_DIR} THEME hicolor)

ecm_install_icons(ICONS
  locolor/16-apps-ksensors6.png
  locolor/32-apps-ksensors6.png
  DESTINATION ${ICON_INSTALL_DIR} THEME locolor)
