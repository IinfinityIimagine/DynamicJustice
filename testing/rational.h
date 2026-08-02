namespace dynamic_justice::numeric::__testing {
#define __dynamic_justice_test_rational_equal(value, ...)                      \
  static_assert(value == static_cast<double>(__VA_ARGS__))

#define __dynamic_justice_test_rational_less_than(value, ...)                  \
  static_assert(value < static_cast<double>(__VA_ARGS__))

__dynamic_justice_test_rational_equal(1.5, 3_q / 2);
__dynamic_justice_test_rational_equal(1.5, 3_Q / 2);
__dynamic_justice_test_rational_equal(1.5, 3_ql / 2);
__dynamic_justice_test_rational_equal(1.5, 3_QL / 2);
__dynamic_justice_test_rational_equal(1.5, 3_qll / 2);
__dynamic_justice_test_rational_equal(1.5, 3_QLL / 2);

__dynamic_justice_test_rational_equal(1, (3_QLL / 2).exp(0));
static_assert(3_QLL / 2 == (3_QLL / 2).exp(1));
static_assert(9_QLL / 4 == (3_QLL / 2).exp(2));
static_assert(27_QLL / 8_QLL == (3_QLL / 2).exp(3));

static_assert(2_Q / 3 == (3_Q / 2).exp(-1));
static_assert(4_Q / 9 == (3_Q / 2).exp(-2));
static_assert(8_Q / 27_Q == (3_Q / 2).exp(-3));

__dynamic_justice_test_rational_equal(1, 2_q / 2);
__dynamic_justice_test_rational_equal(1, 1_q);

__dynamic_justice_test_rational_equal(7.0 / 256, rational{7, 256});

static_assert(-1325_q / 126435 == 1325_q / -126435);
static_assert(70_q / 231 == 10_q / 33);

static_assert(17_q / 6 == (3_q / 2) + (4_q / 3));
static_assert(1_q / 6 == (3_q / 2) - (4_q / 3));
__dynamic_justice_test_rational_equal(2, (3_q / 2) * (4_q / 3));
__dynamic_justice_test_rational_equal(2, (3_q / 2) / (3_q / 4_q));

static_assert(9_q / 2 == 3_q / 2 + 3);
static_assert(-3_q / 2 == 3_q / 2 - 3);
static_assert(3_q == (3_q / 2) * 2);

__dynamic_justice_test_rational_equal(1, rational<long long>{1_q});
__dynamic_justice_test_rational_equal(1, rational<unsigned>{1_q});

__dynamic_justice_test_rational_less_than(11, 80_q / 7);

static_assert(requires(rational<int> rq, int i) {
  rational<int>{rq};
  rational<long>{rq};
  rational<long long>{rq};
  { rq = rq } -> std::same_as<rational<int> &>;
  { rq += rq } -> std::same_as<rational<int> &>;
  { rq -= rq } -> std::same_as<rational<int> &>;
  { rq *= rq } -> std::same_as<rational<int> &>;
  { rq /= rq } -> std::same_as<rational<int> &>;
  { rq == rq } -> std::same_as<bool>;
  { rq < rq } -> std::same_as<bool>;
  { rq <= rq } -> std::same_as<bool>;
  { rq > rq } -> std::same_as<bool>;
  { rq >= rq } -> std::same_as<bool>;
  { rq != rq } -> std::same_as<bool>;
  { static_cast<float>(rq) } -> std::same_as<float>;
  { static_cast<double>(rq) } -> std::same_as<double>;
  { rq + rq } -> std::same_as<rational<int>>;
  { rq - rq } -> std::same_as<rational<int>>;
  { rq * rq } -> std::same_as<rational<int>>;
  { rq / rq } -> std::same_as<rational<int>>;
  { +rq } -> std::same_as<rational<int>>;
  { -rq } -> std::same_as<rational<int>>;
  { rq + i } -> std::same_as<rational<int>>;
  { rq - i } -> std::same_as<rational<int>>;
  { rq * i } -> std::same_as<rational<int>>;
  { rq / i } -> std::same_as<rational<int>>;
});

#define __dynamic_justice_test_rational_modification(value, init, ...)         \
  static_assert([] {                                                           \
    auto x = (init);                                                           \
    x __VA_ARGS__;                                                             \
    return x == (value);                                                       \
  }())

__dynamic_justice_test_rational_modification(11, 1_q / 2, = 11);
__dynamic_justice_test_rational_modification(11, 1_q / 2, = 11_q);
__dynamic_justice_test_rational_modification(11_q / 17, 1_q / 2, = 11_q / 17);
__dynamic_justice_test_rational_modification(3_q / 2, 1_q / 2, += 1);
__dynamic_justice_test_rational_modification(1_q / 2, 3_q / 2, -= 1);
__dynamic_justice_test_rational_modification(3, 3_q / 2, *= 2);
__dynamic_justice_test_rational_modification(3_q / 14_q, 3_q / 2, /= 7);

} // namespace dynamic_justice::numeric::__testing