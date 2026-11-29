# Packaging and install. Warning : not for faint of the heart
set(CPACK_PACKAGE_NAME "Tagaini Jisho")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY
    "A Free Japanese dictionary and study assistant")
set(CPACK_PACKAGE_VENDOR "tagaini.net")
set(CPACK_PACKAGE_CONTACT https://www.tagaini.net)
set(CPACK_PACKAGE_DESCRIPTION_FILE "${CMAKE_SOURCE_DIR}/README.md")
set(CPACK_PACKAGE_VERSION ${VERSION})
set(CPACK_PACKAGE_FILE_NAME "${CMAKE_PROJECT_NAME}-${VERSION}")
# Source package should always be named the same regardless of the platform on
# which we build
set(CPACK_SOURCE_PACKAGE_FILE_NAME "tagainijisho-${VERSION}")
set(CPACK_SOURCE_GENERATOR "TGZ")
set(CPACK_SOURCE_IGNORE_FILES
    "~$" "\\\\.gitignore$" "^${PROJECT_SOURCE_DIR}/.git/"
    "^${PROJECT_SOURCE_DIR}/*.kdev4/")
set(CPACK_SOURCE_STRIP_FILES true)
set(CPACK_STRIP_FILES true)
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_SOURCE_DIR}/COPYING.txt")
set(CPACK_RESOURCE_FILE_README "${CMAKE_SOURCE_DIR}/README.md")
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS "ON")

# OSX?
if(UNIX AND APPLE)
  set(CPACK_DMG_VOLUME_NAME "Tagaini Jisho")
  set(CPACK_DMG_DS_STORE "${CMAKE_CURRENT_SOURCE_DIR}/MacOS/DS_Store")
  set(CPACK_DMG_BACKGROUND_IMAGE
      "${CMAKE_CURRENT_SOURCE_DIR}/MacOS/background.png")
  set_target_properties(
    ${tagaini_binary}
    PROPERTIES MACOSX_BUNDLE_INFO_PLIST
               "${CMAKE_CURRENT_SOURCE_DIR}/MacOS/MacOSXBundleInfo.plist.in"
               MACOSX_BUNDLE_BUNDLE_NAME "Tagaini Jisho"
               MACOSX_BUNDLE_BUNDLE_VERSION ${VERSION}
               MACOSX_BUNDLE_SHORT_VERSION_STRING ${VERSION}
               MACOSX_BUNDLE_LONG_VERSION_STRING ${VERSION}
               MACOSX_BUNDLE_GUI_IDENTIFIER "net.tagaini.TagainiJisho"
               MACOSX_BUNDLE_ICON_FILE appicon.icns
               MACOSX_BUNDLE_COPYRIGHT "© 2008 - 2026, Alexandre Courbot.")

  set(ROOT_DIR "${tagaini_binary}.app/Contents")
  set(EXE_DIR "${ROOT_DIR}/MacOS")
  set(DB_DIR ${EXE_DIR})
  set(I18N_DIR "${EXE_DIR}/i18n")

  # Other UNIX?
elseif(UNIX)
  set(CPACK_PACKAGE_NAME "tagainijisho")
  set(ROOT_DIR share/tagainijisho)
  set(DB_DIR ${ROOT_DIR})
  set(I18N_DIR ${ROOT_DIR}/i18n)

  # Desktop and icon files
  install(
    FILES ${CMAKE_SOURCE_DIR}/tagainijisho.desktop
    DESTINATION share/applications
    PERMISSIONS OWNER_READ GROUP_READ WORLD_READ
    COMPONENT Runtime)
  install(
    FILES ${CMAKE_SOURCE_DIR}/tagainijisho.appdata.xml
    DESTINATION share/metainfo
    RENAME net.tagaini.TagainiJisho.metainfo.xml
    PERMISSIONS OWNER_READ GROUP_READ WORLD_READ
    COMPONENT Runtime)
  foreach(SIZE 16 22 32 48 64 128)
    install(
      FILES ${CMAKE_SOURCE_DIR}/images/tagainijisho-${SIZE}x${SIZE}.png
      DESTINATION share/icons/hicolor/${SIZE}x${SIZE}/apps
      RENAME tagainijisho.png
      PERMISSIONS OWNER_READ GROUP_READ WORLD_READ
      COMPONENT Icons)
  endforeach()
  # Windows? (32 or 64-bit)
elseif(WIN32)
  set(CPACK_MONOLITHIC_INSTALL 1)
  # Looks broken... set(CPACK_NSIS_ENABLE_UNINSTALL_BEFORE_INSTALL 1)
  set(CPACK_NSIS_MUI_FINISHPAGE_RUN "tagainijisho")
  set(CPACK_PACKAGE_INSTALL_DIRECTORY "Tagaini Jisho")
  set(CPACK_NSIS_EXECUTABLES_DIRECTORY ".")
  set(CPACK_PACKAGE_EXECUTABLES "tagainijisho" "Tagaini Jisho")
  set(CPACK_NSIS_INSTALLED_ICON_NAME "tagainijisho")
  # this \\\\ syntax is weird but NSIS will fail without it.
  set(CPACK_PACKAGE_ICON "${CMAKE_SOURCE_DIR}/images\\\\appicon.ico")

  set(DB_DIR ".")
  set(I18N_DIR "./i18n")

  # Runtime libraries
  set(MINGW_DIR "c:/msys64/ucrt64" CACHE PATH "Path to MinGW installation")
  install(
    FILES ${MINGW_DIR}/bin/zlib1.dll ${MINGW_DIR}/bin/libzstd.dll
          ${MINGW_DIR}/bin/libwinpthread-1.dll ${MINGW_DIR}/bin/libstdc++-6.dll
          ${MINGW_DIR}/bin/libgcc_s_seh-1.dll
    COMPONENT Runtime
    DESTINATION ".")
endif(UNIX AND APPLE)

# Databases
install(
  FILES ${CMAKE_BINARY_DIR}/jmdict.db ${CMAKE_BINARY_DIR}/kanjidic2.db
  DESTINATION ${DB_DIR}
  PERMISSIONS OWNER_READ GROUP_READ WORLD_READ
  COMPONENT Databases)
foreach(LANG en;${DICT_LANG})
  install(
    FILES ${CMAKE_BINARY_DIR}/jmdict-${LANG}.db
          ${CMAKE_BINARY_DIR}/kanjidic2-${LANG}.db
    DESTINATION ${DB_DIR}
    PERMISSIONS OWNER_READ GROUP_READ WORLD_READ
    COMPONENT Databases)
endforeach()

# i18n files
foreach(LANG ${UI_LANG})
  install(
    FILES ${CMAKE_BINARY_DIR}/i18n/tagainijisho_${LANG}.qm
    DESTINATION ${I18N_DIR}
    PERMISSIONS OWNER_READ GROUP_READ WORLD_READ
    COMPONENT I18n)
endforeach()

include(CPack)
