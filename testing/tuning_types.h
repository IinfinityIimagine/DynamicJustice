#include <vector>
namespace dynamic_justice::tuning::__testing {
#define __dynamic_justice_test_cref(condition, ...)                            \
  static_assert(condition<__VA_ARGS__>);                                       \
  static_assert(condition<const __VA_ARGS__>);                                 \
  static_assert(condition<__VA_ARGS__ &>);                                     \
  static_assert(condition<const __VA_ARGS__ &>);

consteval bool __string() {
  __dynamic_justice_test_cref(String, std::string);
  __dynamic_justice_test_cref(String, std::string_view);
  __dynamic_justice_test_cref(String, char *);

  __dynamic_justice_test_cref(!String, std::array<double, 100>);
  __dynamic_justice_test_cref(!String, std::array<int, 100>);
  __dynamic_justice_test_cref(!String, std::array<char, 100>);
  __dynamic_justice_test_cref(!String, std::array<std::string, 100>);
  __dynamic_justice_test_cref(!String, std::vector<double>);
  __dynamic_justice_test_cref(!String, std::vector<int>);
  __dynamic_justice_test_cref(!String, std::vector<char>);
  __dynamic_justice_test_cref(!String, std::vector<std::string>);
  return true;
}
static_assert(__string());

consteval bool __array() {
  __dynamic_justice_test_cref(!Array, std::string);
  __dynamic_justice_test_cref(!Array, std::string_view);
  __dynamic_justice_test_cref(!Array, char *);
  // __dynamic_justice_test_cref(!Array, char[100]);
  // __dynamic_justice_test_cref(!Array, char[12]);

  // __dynamic_justice_test_cref(!Array, std::vector<double>);
  // __dynamic_justice_test_cref(!Array, std::vector<int>);
  // __dynamic_justice_test_cref(!Array, std::vector<char>);
  // __dynamic_justice_test_cref(!Array, std::vector<std::string>);

  __dynamic_justice_test_cref(!Array, std::array<double, 100>);
  __dynamic_justice_test_cref(!Array, std::array<int, 100>);
  __dynamic_justice_test_cref(!Array, std::array<char, 100>);
  __dynamic_justice_test_cref(!Array, std::array<std::string, 100>);

  // __dynamic_justice_test_cref(!Array, double[100]);
  // __dynamic_justice_test_cref(!Array, int[100]);
  // __dynamic_justice_test_cref(!Array, char[100]);
  // __dynamic_justice_test_cref(!Array, std::string[100]);

  __dynamic_justice_test_cref(Array, std::array<double, 12>);
  __dynamic_justice_test_cref(Array, std::array<int, 12>);
  __dynamic_justice_test_cref(Array, std::array<char, 12>);
  __dynamic_justice_test_cref(Array, std::array<std::string, 12>);

  // __dynamic_justice_test_cref(Array, double[12]);
  // __dynamic_justice_test_cref(Array, int[12]);
  // __dynamic_justice_test_cref(Array, char[12]);
  // __dynamic_justice_test_cref(Array, std::string[12]);

  // __dynamic_justice_test_cref(ArrayOf, std::array<double, 12>);
  // __dynamic_justice_test_cref(ArrayOf, std::array<int, 12>);
  // __dynamic_justice_test_cref(ArrayOf, std::array<char, 12>);
  // __dynamic_justice_test_cref(ArrayOf, std::array<std::string, 12>);

  // __dynamic_justice_test_cref(!IterableArray, double[12]);
  // __dynamic_justice_test_cref(!IterableArray, int[12]);
  // __dynamic_justice_test_cref(!IterableArray, char[12]);
  // __dynamic_justice_test_cref(!IterableArray, std::string[12]);

  __dynamic_justice_test_cref(IterableArray, std::array<double, 12>);
  __dynamic_justice_test_cref(IterableArray, std::array<int, 12>);
  __dynamic_justice_test_cref(IterableArray, std::array<char, 12>);
  __dynamic_justice_test_cref(IterableArray, std::array<std::string, 12>);

  // __dynamic_justice_test_cref(IterableArrayOf, std::array<double, 12>);
  // __dynamic_justice_test_cref(IterableArrayOf, std::array<int, 12>);
  // __dynamic_justice_test_cref(IterableArrayOf, std::array<char, 12>);
  // __dynamic_justice_test_cref(IterableArrayOf, std::array<std::string, 12>);
  return true;
}
static_assert(__array());

template <size_t start, size_t end> consteval bool __equal_temperament_ratio() {
  if constexpr (start < end) {
    constexpr auto round_trip = power(f_equal_temperament_ratio<start>, start);
    // constexpr auto maximum_scaled_error = start *
    // std::numeric_limits<double>::epsilon();
    constexpr auto maximum_scaled_error = 1e-10;
    constexpr auto error = round_trip - octave_ratio;
    constexpr auto abs_error = (error < 0) ? -error : error;
    static_assert(abs_error < maximum_scaled_error);
    static_assert(__equal_temperament_ratio<start + 1, end>());
  }
  return true;
}
static_assert(__equal_temperament_ratio<1, 101>());
#undef __dynamic_justice_test_string_cvref
} // namespace dynamic_justice::tuning::__testing*/
