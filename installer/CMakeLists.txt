# gdcompare-setup: installer + build-preset wizard, one console program for Windows and Linux.
add_library(gdc_setup STATIC
  src/buildpreset.cpp
  src/catalog.cpp
  src/detect.cpp
  src/install.cpp
  src/platform.cpp
  src/saves.cpp
  src/sha256.cpp
  src/steam.cpp
  src/tui.cpp
  src/tui_menu.cpp
  src/tui_term.cpp
  src/wizard.cpp
  src/wizard_custom.cpp
  src/wizard_save.cpp
)
target_link_libraries(gdc_setup PUBLIC gdc_core)
target_include_directories(gdc_setup PUBLIC src)
target_include_directories(gdc_setup SYSTEM PUBLIC ${PROJECT_SOURCE_DIR}/third_party)
if(WIN32)
  target_link_libraries(gdc_setup PUBLIC shell32 ole32 advapi32)
endif()

add_executable(gdcompare-setup src/main.cpp)
target_link_libraries(gdcompare-setup PRIVATE gdc_setup)
target_compile_definitions(gdcompare-setup PRIVATE GDC_VERSION="${PROJECT_VERSION}")
if(GDC_SETUP_STATIC AND NOT WIN32)
  # A release binary that runs on any distro. NixOS keeps libc.a apart (shell.nix GLIBC_STATIC_LIB).
  if(DEFINED ENV{GLIBC_STATIC_LIB})
    target_link_directories(gdcompare-setup PRIVATE $ENV{GLIBC_STATIC_LIB})
  endif()
  target_link_options(gdcompare-setup PRIVATE -static -s)
endif()
gdc_warnings(gdc_setup)
gdc_warnings(gdcompare-setup)
