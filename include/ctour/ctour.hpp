#pragma once

// CTour - Main header file
// Include this header to access all ctour functionality

#include <string>
#include <string_view>

namespace ctour {

/// Project version string
constexpr std::string_view VERSION = "0.1.0";

/// Returns a greeting message for the given name
/// @param name The name to greet
/// @return A formatted greeting string
[[nodiscard]] auto greet(std::string_view name) -> std::string;

}  // namespace ctour

