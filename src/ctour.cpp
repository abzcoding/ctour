module;

#include <format>
#include <string>
#include <string_view>

module ctour;

namespace ctour {

auto greet(std::string_view name) -> std::string {
  return std::format("Hello, {}!", name);
}

auto square(double x) -> double { return x * x; }

} // namespace ctour