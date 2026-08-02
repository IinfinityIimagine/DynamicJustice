#ifndef __dynamic_justice_rational
#define __dynamic_justice_rational
#include <concepts>
#include <cstdint>
#include <numeric>
#include <stdexcept>
#include <type_traits>

namespace dynamic_justice::numeric {

template <std::integral T> constexpr T ipow(T base, std::integral auto exp) {
  auto result = static_cast<T>(1);
  for (;;) {
    if (exp & static_cast<T>(1))
      result *= base;
    exp >>= 1;
    if (!exp)
      break;
    base *= base;
  }
  return result;
}

template <std::integral T> struct rational {
  constexpr rational(T numerator, T denominator)
      : numerator_{numerator}, denominator_{denominator} {
    if (denominator_ == 0) [[unlikely]]
      throw std::domain_error("Invalid Rational with Zero Denominator");
    normalize();
  }

  template <std::integral U> friend struct rational;

  template <std::integral U>
    requires std::convertible_to<U, T>
  constexpr rational(const rational<U> &other) noexcept
      : numerator_{static_cast<T>(other.numerator_)},
        denominator_{static_cast<T>(other.denominator_)} {}

  template <std::floating_point U>
    requires std::convertible_to<T, U>
  explicit(false) constexpr operator U() const noexcept {
    return static_cast<U>(numerator_) / static_cast<U>(denominator_);
  }

  template <std::integral U>
    requires std::convertible_to<U, T>
  constexpr auto operator=(U other) noexcept {
    return *this = rational{static_cast<T>(other), static_cast<T>(1)};
  }

  constexpr bool operator==(const rational &other) const noexcept = default;

  template <std::integral U>
    requires std::convertible_to<T, U>
  constexpr auto operator==(U other) const noexcept {
    return *this == rational{static_cast<T>(other), static_cast<T>(1)};
  }

  constexpr auto operator<=>(const rational &other) const noexcept {
    return (static_cast<intmax_t>(numerator_) *
            static_cast<intmax_t>(other.denominator_)) <=>
           (static_cast<intmax_t>(other.numerator_) *
            static_cast<intmax_t>(denominator_));
  }

  template <std::integral U>
    requires std::convertible_to<T, U>
  constexpr auto operator<=>(U other) const noexcept {
    return *this <=> rational{static_cast<T>(other), static_cast<T>(1)};
  }

  template <std::floating_point U>
    requires std::convertible_to<T, U>
  constexpr auto operator<=>(U other) const noexcept {
    return static_cast<U>(*this) <=> other;
  }

  constexpr rational operator+(const rational &other) const noexcept {
    const auto gcd = std::gcd(denominator_, other.denominator_);
    const auto denominator =
        std::lcm(static_cast<intmax_t>(denominator_),
                 static_cast<intmax_t>(other.denominator_));
    const auto numerator = (static_cast<intmax_t>(numerator_) *
                            static_cast<intmax_t>(other.denominator_ / gcd)) +
                           (static_cast<intmax_t>(other.numerator_) *
                            static_cast<intmax_t>(denominator_ / gcd));
    return rational<T>{rational<intmax_t>{numerator, denominator}};
  }

  constexpr rational operator-(const rational &other) const noexcept {
    const auto gcd = std::gcd(denominator_, other.denominator_);
    const auto denominator =
        std::lcm(static_cast<intmax_t>(denominator_),
                 static_cast<intmax_t>(other.denominator_));
    const auto numerator = (static_cast<intmax_t>(numerator_) *
                            static_cast<intmax_t>(other.denominator_ / gcd)) -
                           (static_cast<intmax_t>(other.numerator_) *
                            static_cast<intmax_t>(denominator_ / gcd));
    return rational<T>{rational<intmax_t>{numerator, denominator}};
  }

  constexpr rational operator*(const rational &other) const noexcept {
    const auto numerator = static_cast<intmax_t>(numerator_) *
                           static_cast<intmax_t>(other.numerator_);
    const auto denominator = static_cast<intmax_t>(denominator_) *
                             static_cast<intmax_t>(other.denominator_);
    return rational<T>{rational<intmax_t>{numerator, denominator}};
  }

  constexpr rational operator/(const rational &other) const {
    const auto numerator = static_cast<intmax_t>(numerator_) *
                           static_cast<intmax_t>(other.denominator_);
    const auto denominator = static_cast<intmax_t>(denominator_) *
                             static_cast<intmax_t>(other.numerator_);
    return rational<T>{rational<intmax_t>{numerator, denominator}};
  }

  constexpr rational operator+(std::integral auto other) const noexcept {
    return *this + rational{other, static_cast<decltype(other)>(1)};
  }

  constexpr rational operator-(std::integral auto other) const noexcept {
    return *this - rational{other, static_cast<decltype(other)>(1)};
  }

  constexpr rational operator*(std::integral auto other) const noexcept {
    return *this * rational{other, static_cast<decltype(other)>(1)};
  }

  constexpr rational operator/(std::integral auto other) const noexcept {
    return *this / rational{other, static_cast<decltype(other)>(1)};
  }

  constexpr rational operator+() const noexcept { return *this; }

  constexpr rational operator-() const noexcept {
    return rational{-numerator_, denominator_};
  }

  constexpr auto &operator+=(auto &&other) noexcept {
    return *this = (*this + std::forward<decltype(other)>(other));
  }

  constexpr auto &operator-=(auto &&other) noexcept {
    return *this = (*this - std::forward<decltype(other)>(other));
  }

  constexpr auto &operator*=(auto &&other) noexcept {
    return *this = (*this * std::forward<decltype(other)>(other));
  }

  constexpr auto &operator/=(auto &&other) noexcept {
    return *this = (*this / std::forward<decltype(other)>(other));
  }

  constexpr rational exp(std::integral auto power) const noexcept {
    if (power < 0)
      return rational{ipow(denominator_, -power), ipow(numerator_, -power)};
    else
      return rational{ipow(numerator_, power), ipow(denominator_, power)};
  }

private:
  constexpr void normalize() noexcept {
    const auto sign = (denominator_ < 0) ? -1 : 1;
    const auto gcd = sign * std::gcd(numerator_, denominator_);
    numerator_ /= gcd;
    denominator_ /= gcd;
  }

  using intmax_t =
      std::conditional_t<std::is_unsigned_v<T>, std::uintmax_t, std::intmax_t>;

  T numerator_, denominator_;
};

#define __DYNAMIC_JUSTICE_CUSTOM_RATIONAL_LITERAL(type, suffix)                \
  constexpr auto operator""_##suffix(                                          \
      unsigned long long int numerator) noexcept {                             \
    return rational{static_cast<type>(numerator), static_cast<type>(1)};       \
  }

__DYNAMIC_JUSTICE_CUSTOM_RATIONAL_LITERAL(int, Q);
__DYNAMIC_JUSTICE_CUSTOM_RATIONAL_LITERAL(int, q);
__DYNAMIC_JUSTICE_CUSTOM_RATIONAL_LITERAL(unsigned, UQ);
__DYNAMIC_JUSTICE_CUSTOM_RATIONAL_LITERAL(unsigned, uq);

__DYNAMIC_JUSTICE_CUSTOM_RATIONAL_LITERAL(long, QL);
__DYNAMIC_JUSTICE_CUSTOM_RATIONAL_LITERAL(long, ql);
__DYNAMIC_JUSTICE_CUSTOM_RATIONAL_LITERAL(unsigned long, UQL);
__DYNAMIC_JUSTICE_CUSTOM_RATIONAL_LITERAL(unsigned long, uql);

__DYNAMIC_JUSTICE_CUSTOM_RATIONAL_LITERAL(long long, QLL);
__DYNAMIC_JUSTICE_CUSTOM_RATIONAL_LITERAL(long long, qll);
__DYNAMIC_JUSTICE_CUSTOM_RATIONAL_LITERAL(unsigned long long, UQLL);
__DYNAMIC_JUSTICE_CUSTOM_RATIONAL_LITERAL(unsigned long long, uqll);

#undef __DYNAMIC_JUSTICE_CUSTOM_RATIONAL_LITERAL
} // namespace dynamic_justice::numeric
#include "testing/rational.h"
#endif // __dynamic_justice_rational