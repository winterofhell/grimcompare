#pragma once
// Where tests find their inputs.
#include <filesystem>

#include "detect.h"
#include "platform.h"

// The repo root: GDC_SOURCE_DIR at run time (a test binary built elsewhere, run against a local checkout),
// else the source tree it was built from.
inline const std::filesystem::path& source_dir() {
  static const std::filesystem::path dir = [] {
    const auto d = setup::env("GDC_SOURCE_DIR");
    return d && !d->empty() ? setup::u8path(*d) : std::filesystem::path(GDC_BUILD_SOURCE_DIR);
  }();
  return dir;
}

// The installed game (empty when absent: the test skips).
inline const std::filesystem::path& game_dir() {
  static const std::filesystem::path dir = setup::dev_game_dir();
  return dir;
}
