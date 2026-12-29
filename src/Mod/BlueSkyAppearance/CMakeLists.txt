# SPDX-License-Identifier: LGPL-2.1-or-later
# Keep the development GUI and the installed Mac bundle on the same startup module.
set(appearance_scripts Init.py InitGui.py bluesky_appearance.py)
foreach(script IN LISTS appearance_scripts)
    configure_file("${script}" "${CMAKE_BINARY_DIR}/Mod/BlueSkyAppearance/${script}" COPYONLY)
endforeach()
install(FILES ${appearance_scripts} DESTINATION Mod/BlueSkyAppearance)
