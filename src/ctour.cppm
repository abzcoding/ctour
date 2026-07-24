module;

#include <string>
#include <string_view>

export module ctour;

export namespace ctour {

inline constexpr std::string_view VERSION = "0.1.0";

struct Exponent {
  int value;
};

[[nodiscard]] auto greet(std::string_view name) -> std::string;

auto square(double x) -> double;

constexpr auto nth(double x, Exponent exponent) -> double {
  double result = 1.0;
  for (int i = 0; i < exponent.value; ++i) {
    result *= x;
  }

  return result;
}

} // namespace ctour