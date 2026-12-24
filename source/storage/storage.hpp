#pragma once

#include "../core/acil_models.hpp"

#include <string>

namespace acil3ds {
namespace storage {

inline constexpr const char* kDefaultRoot = "sdmc:/3ds/Acil3DS";

void ensure_directories(const std::string& root_dir);
bool atomic_write_text(const std::string& path, const std::string& content);
bool save_all(const AppConfig& cfg, const UserStats& stats, const std::string& root_dir);
bool load_all(AppConfig& cfg, UserStats& stats, const std::string& root_dir);

} // namespace storage
} // namespace acil3ds
