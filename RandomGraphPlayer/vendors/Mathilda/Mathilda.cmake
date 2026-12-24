set(buildConfigSave ${CONFIG})
set(CONFIG "Dist")
add_subdirectory(RandomGraphPlayer/vendors/Mathilda/Mathilda)
set(CONFIG ${buildConfigSave})
