#include <cstddef>
#include <cstdint>
#include <format>
#include <iostream>
#include <new>
#include <utility>
#include <vector>

import ctour;

namespace {

struct Vector {
    std::vector<int> elem;
};

void vectorInit(Vector& v, std::size_t s) {
    v.elem.resize(s);
}

void printVector(const Vector& v) {
    for (int value : v.elem) {
        std::cout << value << ", ";
    }
    std::cout << '\n';
}
int sum(const Vector& v) {
    int s = 0;
    for (const int I : v.elem) {
        s += I;
    }
    return s;
}

enum class TrafficLight : std::uint8_t {
    Green,
    Yellow,
    Red
};
constexpr TrafficLight& operator++(TrafficLight& light) noexcept {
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
}  // namespace

auto main() -> int {
    std::cout << std::format("CTour v{}\n", ctour::VERSION);
    std::cout << ctour::greet("World") << '\n';
    std::cout << "Square of 2.4 is: " << ctour::square(2.4) << '\n';

    constexpr int DMV = 17;
    int var           = 3;
    const double MAX8 = ctour::nth(2.0, ctour::Exponent{var});
    std::cout << "dmv is " << DMV << " and sqv is " << MAX8 << '\n';

    Vector v;
    try {
        vectorInit(v, 10);
        v.elem = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    } catch (const std::bad_alloc& error) {
        std::cerr << "ctour could not allocate vector storage: " << error.what() << '\n';
        return 1;
    }
    printVector(v);
    std::cout << "sum of v is = " << sum(v) << "\n";

    auto signal = TrafficLight::Red;
    while (signal != TrafficLight::Green) {
        std::cout << "wait for green\n";
        ++signal;
    }
    std::cout << "green light\n";
    return 0;
}
