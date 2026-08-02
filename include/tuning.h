#ifndef __dynamic_justice_tuning
#define __dynamic_justice_tuning
#include "include/tuning_types.h"
#include <algorithm>
namespace dynamic_justice::tuning {
__dynamic_justice_edo_template() constexpr double get_output_frequency(
    const ArrayOf<double, unique_notes_per_octave> auto &complexity,
    const ArrayOf<double, unique_notes_per_octave> auto &polyphonic_tuning,
    const ArrayOf<double, unique_notes_per_octave> auto &monophonic_tuning,
    const IterableArrayOf<note_info<unique_notes_per_octave>,
                          unique_notes_per_octave> auto &notes,
    note_id<unique_notes_per_octave> input) {
  if (notes[input])
    return notes[input].frequency;
  const auto argmin = std::min_element(
      notes.begin(), notes.end(),
      [input, &complexity](const auto &lhs, const auto &rhs) {
        return !rhs || (lhs && std::less{}(complexity[input - lhs.input],
                                           complexity[input - rhs.input]));
      });
  if (!*argmin)
    return notes[0].frequency * monophonic_tuning[input];
  return argmin->frequency * polyphonic_tuning[input - argmin->input];
}
} // namespace dynamic_justice::tuning
#include "testing/tuning.h"
#endif // __dynamic_justice_tuning