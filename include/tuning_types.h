#ifndef __dynamic_justice_tuning_types
#define __dynamic_justice_tuning_types
#include <array>
#include <cmath>
#include <concepts>
#include <optional>
#include <string>
#include <tuple>
#include <type_traits>

consteval double power(double base, std::size_t exp) {
  double result = 1.0;
  for (; exp > 0; base *= base, exp >>= 1)
    if (exp & 1)
      result *= base;
  return result;
}

consteval double nth_root(double A, int N) {
  // const double epsilon = std::numeric_limits<double>::epsilon();
  double x = A;
  double delta = std::numeric_limits<double>::max();

  while (delta > 1e-10) {
    double x_new = ((N - 1.0) * x + A / power(x, N - 1)) / N;
    delta = (x_new - x);
    if (delta < 0)
      delta = -delta;
    x = x_new;
  }

  return x;
}

#define __dynamic_justice_edo_template(...)                                    \
  template <__VA_ARGS__ __VA_OPT__(, ) size_t unique_notes_per_octave = 12>    \
    requires(unique_notes_per_octave > 0)
// namespace dyj = dynamic_justice;
namespace dynamic_justice::tuning {
template <typename S>
concept String = std::constructible_from<std::string, S>;

template <typename An, size_t unique_notes_per_octave = 12>
concept Array =
    !String<An> && (unique_notes_per_octave > 0) &&
    (unique_notes_per_octave == std::tuple_size_v<std::remove_cvref_t<An>>) &&
    !std::is_same_v<void, decltype(std::declval<An>()[size_t{0}])>;

template <typename An, typename T, size_t unique_notes_per_octave = 12>
concept ArrayOf =
    Array<An, unique_notes_per_octave> &&
    std::is_same_v<
        T, std::remove_cvref_t<decltype(std::declval<An>()[size_t{0}])>>;

template <typename An, size_t unique_notes_per_octave = 12>
concept IterableArray =
    Array<An, unique_notes_per_octave> &&
    !std::is_same_v<void, decltype(std::declval<An>().begin())> &&
    !std::is_same_v<void, decltype(std::declval<An>().end())>;

template <typename An, typename T, size_t unique_notes_per_octave = 12>
concept IterableArrayOf = IterableArray<An, unique_notes_per_octave> &&
                          ArrayOf<An, T, unique_notes_per_octave>;

static constexpr auto octave_ratio = 2.0;

__dynamic_justice_edo_template() using tuning_t =
    std::array<double, unique_notes_per_octave>;

__dynamic_justice_edo_template() constexpr double f_equal_temperament_ratio =
    nth_root(octave_ratio, unique_notes_per_octave);

__dynamic_justice_edo_template() class note_id {
public:
  constexpr note_id(size_t id = 0) noexcept
      : id_{id % unique_notes_per_octave} {}
  constexpr operator size_t() const noexcept { return id_; }
  constexpr bool operator==(const note_id &) const noexcept = default;
  constexpr note_id operator-(const note_id &other) const noexcept {
    return unique_notes_per_octave + id_ - other.id_;
  };

private:
  size_t id_;
};

__dynamic_justice_edo_template() struct note_info {
  constexpr note_info(note_id<unique_notes_per_octave> tet, double freq = 440.0,
                      size_t counter = 0) noexcept
      : input{tet}, closest_tet{tet}, frequency{freq}, count{counter} {}
  note_id<unique_notes_per_octave> input{0}, closest_tet{0};
  double frequency;
  size_t count;
  constexpr operator bool() const noexcept { return count > 0; }
};
} // namespace dynamic_justice::tuning
#include "testing/tuning_types.h"
#endif // __dynamic_justice_tuning_types
