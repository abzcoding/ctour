#include <cstddef>
#include <format>
#include <iostream>
#include <string_view>
#include <utility>
#include <vector>

namespace ctour {
namespace {

constexpr std::string_view VERSION = "0.1.0";

[[nodiscard]] auto greet(std::string_view name) -> std::string {
  return std::format("Hello, {}!", name);
}

auto square(double x) -> double { return x * x; }
struct Exponent {
  int value;
};

constexpr double nth(double x, Exponent exponent) {
  double result = 1;

  for (int i = 0; i < exponent.value; ++i) {
    result *= x;
  }

  return result;
}

} // namespace
} // namespace ctour

namespace {

struct Vector {
  std::vector<int> elem;
};

void vectorInit(Vector &v, std::size_t s) { v.elem.resize(s); }

void printVector(const Vector &v) {
  for (int value : v.elem) {
    std::cout << value << ", ";
  }
  std::cout << '\n';
}

enum class TrafficLight : std::uint8_t { Green, Yellow, Red };
constexpr TrafficLight &operator++(TrafficLight &light) noexcept {
  switch (light) {
  case TrafficLight::Green:
    return light = TrafficLight::Yellow;
  case TrafficLight::Yellow:
    return light = TrafficLight::Red;
  case TrafficLight::Red:
    return light = TrafficLight::Green;
  }

  std::unreachable();
}
} // namespace

auto main() -> int {
  std::cout << std::format("CTour v{}\n", ctour::VERSION);
  std::cout << ctour::greet("World") << '\n';
  std::cout << "Square of 2.4 is: " << ctour::square(2.4) << '\n';

  constexpr int DMV = 17;
  int var = 3;
  const double MAX8 = ctour::nth(2.0, ctour::Exponent{var});
  std::cout << "dmv is " << DMV << " and sqv is " << MAX8 << '\n';

  Vector v;
  vectorInit(v, 10);
  v.elem = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
  printVector(v);

  auto signal = TrafficLight::Red;
  while (signal != TrafficLight::Green) {
    std::cout << "wait for green\n";
    ++signal;
  }
  std::cout << "green light\n";
  return 0;
}
