namespace dynamic_justice::tuning::__testing {

consteval bool __get_output_frequency() {
  constexpr std::array complexity = {1.0, 5.0, 3.0, 2.0, 4.0};
  constexpr std::array poly = {1.0, 9.0 / 8.0, 5.0 / 4.0, 3.0 / 2.0, 5.0 / 3.0};
  {
    constexpr std::array<note_info<5>, 5> notes{{{0}, {1}, {2}, {3}, {4}}};
    constexpr auto root = notes[0].frequency;
    static_assert(root * poly[0] ==
                  get_output_frequency<5>(complexity, poly, poly, notes, 0));
    static_assert(root * poly[1] ==
                  get_output_frequency<5>(complexity, poly, poly, notes, 1));
    static_assert(root * poly[2] ==
                  get_output_frequency<5>(complexity, poly, poly, notes, 2));
    static_assert(root * poly[3] ==
                  get_output_frequency<5>(complexity, poly, poly, notes, 3));
    static_assert(root * poly[4] ==
                  get_output_frequency<5>(complexity, poly, poly, notes, 4));
  }
  {
    constexpr std::array<note_info<5>, 5> notes{
        {{0}, {1, 1, 1}, {2}, {3}, {4}}};
    constexpr auto root = notes[1].frequency;
    static_assert(root * poly[4] ==
                  get_output_frequency<5>(complexity, poly, poly, notes, 0));
    static_assert(root * poly[0] ==
                  get_output_frequency<5>(complexity, poly, poly, notes, 1));
    static_assert(root * poly[1] ==
                  get_output_frequency<5>(complexity, poly, poly, notes, 2));
    static_assert(root * poly[2] ==
                  get_output_frequency<5>(complexity, poly, poly, notes, 3));
    static_assert(root * poly[3] ==
                  get_output_frequency<5>(complexity, poly, poly, notes, 4));
  }
  {
    constexpr std::array<note_info<5>, 5> notes{
        {{0}, {1, 17, 1}, {2, 13, 1}, {3}, {4}}};
    constexpr auto root1 = notes[1].frequency;
    constexpr auto root2 = notes[2].frequency;
    static_assert(root2 * poly[3] ==
                  get_output_frequency<5>(complexity, poly, poly, notes, 0));
    static_assert(root1 * poly[0] ==
                  get_output_frequency<5>(complexity, poly, poly, notes, 1));
    static_assert(root2 * poly[0] ==
                  get_output_frequency<5>(complexity, poly, poly, notes, 2));
    static_assert(root1 * poly[2] ==
                  get_output_frequency<5>(complexity, poly, poly, notes, 3));
    static_assert(root1 * poly[3] ==
                  get_output_frequency<5>(complexity, poly, poly, notes, 4));
  }

  return true;
}
static_assert(__get_output_frequency());

} // namespace dynamic_justice::tuning::__testing