#include <format>
#include <iostream>
#include <string_view>

namespace ctour {
namespace {

constexpr std::string_view VERSION = "0.1.0";

[[nodiscard]] auto greet(std::string_view name) -> std::string {
  return std::format("Hello, {}!", name);
}

} // namespace
} // namespace ctour

auto main() -> int {
  std::cout << std::format("CTour v{}\n", ctour::VERSION);
  std::cout << ctour::greet("World") << '\n';
  return 0;
}
