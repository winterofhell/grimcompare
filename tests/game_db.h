#pragma once
// The installed game's database for tests that need real records (null when the game is absent: the test
// skips). One instance for the whole test binary.
#include <filesystem>
#include <memory>

#include "gdc/arz.h"
#include "paths.h"

inline const gdc::arz::Database* game_db() {
  static const std::unique_ptr<gdc::arz::Database> db = []() -> std::unique_ptr<gdc::arz::Database> {
    const std::filesystem::path& dir = game_dir();
    if (dir.empty() || !std::filesystem::exists(dir / "database" / "database.arz")) return nullptr;
    return std::make_unique<gdc::arz::Database>(gdc::arz::Database::open_game(dir));
  }();
  return db.get();
}
