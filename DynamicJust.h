#include <algorithm>
#include <array>
#include <cassert>
#include <cctype>
#include <cmath>
#include <concepts>
#include <numeric>
#include <cstdint>
#include <string>
#include <type_traits>
#include <unordered_map>

// #include <iostream>
// #include <iomanip>

template <typename Argument, typename Target>
concept constructs = std::constructible_from<Target, Argument>;

template <typename An, size_t unique_notes_per_octave = 12>
concept Array = !std::constructible_from<std::string, An> && requires(An array, size_t index) {
	requires(unique_notes_per_octave > 0);
	requires(unique_notes_per_octave == std::tuple_size_v<std::remove_cvref_t<An>>);
	array[index];
	array.begin();
	array.end();
};

template <size_t unique_notes_per_octave = 12>
	requires(unique_notes_per_octave > 0)
using tuning_t = std::array<double, unique_notes_per_octave>;

template <size_t unique_notes_per_octave = 12>
	requires(unique_notes_per_octave > 0)
constexpr double equal_temperament_ratio = std::pow(2.0, 1.0 / unique_notes_per_octave);

template <size_t unique_notes_per_octave = 12>
	requires(unique_notes_per_octave > 0)
class note_id
{
public:
	constexpr note_id(size_t id = 0) noexcept : id_{id % unique_notes_per_octave} {}
	constexpr operator size_t() const noexcept { return id_; }
	constexpr bool operator==(const note_id &) const noexcept = default;
	constexpr note_id operator-(const note_id &other) const noexcept
	{
		return unique_notes_per_octave + id_ - other.id_;
	};

private:
	size_t id_;
};

template <size_t unique_notes_per_octave = 12>
	requires(unique_notes_per_octave > 0)
struct note_info
{
	note_id<unique_notes_per_octave> input{0}, closest_tet{0};
	double frequency{440.0};
	size_t count{0};
	constexpr operator bool() const noexcept { return count > 0; }
};

template <size_t unique_notes_per_octave = 12>
	requires(unique_notes_per_octave > 0)
constexpr double get_output_frequency(const Array<unique_notes_per_octave> auto &complexity,
									  const Array<unique_notes_per_octave> auto &polyphonic_tuning,
									  const Array<unique_notes_per_octave> auto &monophonic_tuning,
									  const Array<unique_notes_per_octave> auto &notes,
									  note_id<unique_notes_per_octave> input)
{
	if (notes[input])
		return notes[input].frequency;
	const auto argmin = std::min_element(notes.begin(), notes.end(),
										 [input, &complexity](const auto &lhs, const auto &rhs)
										 {
											 return !rhs || (lhs && std::less{}(complexity[input - lhs.input], complexity[input - rhs.input]));
										 });
	if (!*argmin)
		return monophonic_tuning[input];
	return argmin->frequency * polyphonic_tuning[input - argmin->input];
}

template <size_t unique_notes_per_octave = 12>
	requires(unique_notes_per_octave > 0)
class active_notes_state
{
public:
	constexpr active_notes_state(Array<unique_notes_per_octave> auto &&complexity,
								 Array<unique_notes_per_octave> auto &&polyphonic_tuning,
								 Array<unique_notes_per_octave> auto &&monophonic_tuning, double middle_A_frequency_hz = 440.0) noexcept
		: middle_A_frequency_hz_{middle_A_frequency_hz}, complexity_{std::forward<decltype(complexity)>(complexity)},
		  polyphonic_tuning_{std::forward<decltype(polyphonic_tuning)>(polyphonic_tuning)},
		  monophonic_tuning_{std::forward<decltype(monophonic_tuning)>(monophonic_tuning)},
		  active_notes_{[this]
						{
							decltype(active_notes_) default_notes;
							std::array<int, unique_notes_per_octave> indices;
							std::iota(indices.begin(), indices.end(), 0);
							std::transform(monophonic_tuning_.begin(), monophonic_tuning_.end(), indices.begin(),
										   default_notes.begin(), [this](auto tuning_ratio, auto index)
										   { return note_info<unique_notes_per_octave>{
												 .input = index,
												 .closest_tet = index,
												 .frequency = middle_A_frequency_hz_ * tuning_ratio,
												 .count = 0,
											 }; });
							return default_notes;
						}()} {}

	constexpr const note_info<unique_notes_per_octave> &update_active_note_played(note_id<unique_notes_per_octave> input) noexcept
	{
		const auto output_frequency = get_output_frequency(
			complexity_, polyphonic_tuning_, monophonic_tuning_, active_notes_, input);
		const note_id<unique_notes_per_octave> closest_tet =
			static_cast<size_t>(0.5 + std::log(output_frequency / middle_A_frequency_hz_) * unique_notes_per_octave);
		return active_notes_[input] = note_info<unique_notes_per_octave>{
				   .input = input,
				   .closest_tet = closest_tet,
				   .frequency = output_frequency,
				   .count = active_notes_[input].count + 1,
			   };
	}
	constexpr note_id<unique_notes_per_octave> update_active_note_released(note_id<unique_notes_per_octave> input) noexcept
	{
		if (active_notes_[input])
			--(active_notes_[input].count);
		return active_notes_[input].closest_tet;
	}

private:
	const double middle_A_frequency_hz_;
	const std::array<double, unique_notes_per_octave> complexity_;
	const std::array<double, unique_notes_per_octave> polyphonic_tuning_;
	const std::array<double, unique_notes_per_octave> monophonic_tuning_;
	std::array<note_info<unique_notes_per_octave>, unique_notes_per_octave> active_notes_;
};

struct Meantone_Tuning
{
	static constexpr auto unique_notes_per_octave = 12;
	using tuning_type = tuning_t<unique_notes_per_octave>;
	static consteval tuning_type generate_meantone(double generator) noexcept
	{
		static constexpr auto circle_of_fifths = []
		{
			// a fifth is 7 semitones; 7*7 = 49 = 1 (mod 12)
			constexpr auto fifth_inverse = 7;
			std::array<uint8_t, unique_notes_per_octave> fifths;
			std::ranges::iota(fifths, 0);
			for (auto &entry : fifths)
				entry = (entry * fifth_inverse) % unique_notes_per_octave;
			return fifths;
		}();
		tuning_type tuning;
		std::transform(circle_of_fifths.begin(), circle_of_fifths.end(), tuning.begin(),
					   [generator](auto semitones)
					   {
						   auto ratio = std::pow(generator, semitones);
						   while (ratio < 1)
							   ratio *= 2;
						   while (ratio >= 2)
							   ratio /= 2;
						   return ratio;
					   });
		return tuning;
	}
};

struct Tuning_Registry : public Meantone_Tuning
{
	static constexpr tuning_type _5_limit_just_intonation =
		{1, 16.0 / 15, 9.0 / 8, 6.0 / 5, 5.0 / 4, 4.0 / 3, 64.0 / 45, 3.0 / 2, 8.0 / 5, 5.0 / 3, 9.0 / 5, 15.0 / 8};
	static constexpr tuning_type _7_limit_just_intonation =
		{1, 16.0 / 15, 9.0 / 8, 6.0 / 5, 5.0 / 4, 4.0 / 3, 7.0 / 5, 3.0 / 2, 8.0 / 5, 5.0 / 3, 7.0 / 4, 15.0 / 8};
	static constexpr tuning_type _12_tone_equal_temperament = generate_meantone(std::pow(2, 1.0 / 12));
	static constexpr tuning_type pythagorean_tuning = generate_meantone(3.0 / 2);
	static constexpr tuning_type quarter_meantone_tuning = generate_meantone(3.0 / 2 * std::pow(81.0 / 80, -1.0 / 4));
	static constexpr tuning_type third_meantone_tuning = generate_meantone(3.0 / 2 * std::pow(81.0 / 80, -1.0 / 3));
	static constexpr tuning_type half_meantone_tuning = generate_meantone(3.0 / 2 * std::pow(81.0 / 80, -1.0 / 2));
};

class MIDI_Dynamic_Just_Intonation final : private Tuning_Registry
{
public:
	using midi_note_id = note_id<128>; // little bit of terminology abuse here
	static constexpr auto middle_A_midi_note_id = 69;
	static const std::unordered_map<std::string, const tuning_type *> tuning_registry;

	constexpr const note_info<unique_notes_per_octave> &play_note(midi_note_id input) noexcept
	{
		return tuning_.update_active_note_played(size_t{input} - middle_A_midi_note_id);
	}
	constexpr note_id<unique_notes_per_octave> release_note(midi_note_id input) noexcept
	{
		return tuning_.update_active_note_released(size_t{input} - middle_A_midi_note_id);
	}

	constexpr MIDI_Dynamic_Just_Intonation(Array<unique_notes_per_octave> auto &&polyphonic_tuning,
										   Array<unique_notes_per_octave> auto &&monophonic_tuning, double middle_A_frequency_hz = 440.0) noexcept
		: tuning_{get_complexity(polyphonic_tuning), polyphonic_tuning, monophonic_tuning, middle_A_frequency_hz} {}

	constexpr MIDI_Dynamic_Just_Intonation(constructs<std::string> auto &&polyphonic_tuning,
										   constructs<std::string> auto &&monophonic_tuning, double middle_A_frequency_hz = 440.0) noexcept
		: MIDI_Dynamic_Just_Intonation{get_tuning(std::forward<decltype(polyphonic_tuning)>(polyphonic_tuning)),
									   get_tuning(std::forward<decltype(monophonic_tuning)>(monophonic_tuning)),
									   middle_A_frequency_hz} {}

private:
	static /*constexpr*/ const tuning_type &get_tuning(constructs<std::string> auto &&tuning) noexcept
	{
		std::erase_if(tuning, [](auto c)
					  { return !std::isalnum(c); });
		std::transform(tuning.begin(), tuning.end(), tuning.begin(), ::tolower);
		return *tuning_registry.find(tuning)->second;
	}
	static constexpr std::array<double, unique_notes_per_octave>
	get_complexity(Array<unique_notes_per_octave> auto &&tuning) noexcept
	{
		static constexpr auto ratio_complexity = [](auto ratio)
		{
			// static_assert(ratio >= 1.0 && ratio < 2.0);
			static constexpr auto limit = 1e5;
			auto num = ratio;
			auto den = 2;
			for (; den < limit && num != static_cast<int>(num); ++den)
				num = ratio * den;
			return static_cast<int>(num) * (1 + 1.0 / limit) + den - 2;
		};
		std::array<double, unique_notes_per_octave> complexity;
		std::transform(tuning.begin(), tuning.end(), complexity.begin(), ratio_complexity);
		return complexity;
	}

	active_notes_state<unique_notes_per_octave> tuning_;
};

const std::unordered_map<std::string, const Tuning_Registry::tuning_type *>
	MIDI_Dynamic_Just_Intonation::tuning_registry = []
{
	std::unordered_map<std::string, const Tuning_Registry::tuning_type *> registry;
	using namespace std::literals;
	registry.emplace("equal"s, &Tuning_Registry::_12_tone_equal_temperament);
	registry.emplace("eq", &Tuning_Registry::_12_tone_equal_temperament);
	registry.emplace("12tet", &Tuning_Registry::_12_tone_equal_temperament);
	registry.emplace("12", &Tuning_Registry::_12_tone_equal_temperament);
	registry.emplace("meantone12", &Tuning_Registry::_12_tone_equal_temperament);
	registry.emplace("12meantone", &Tuning_Registry::_12_tone_equal_temperament);

	registry.emplace("5limit", &Tuning_Registry::_5_limit_just_intonation);
	registry.emplace("limit5", &Tuning_Registry::_5_limit_just_intonation);
	registry.emplace("just5", &Tuning_Registry::_5_limit_just_intonation);
	registry.emplace("5just", &Tuning_Registry::_5_limit_just_intonation);

	registry.emplace("7limit", &Tuning_Registry::_7_limit_just_intonation);
	registry.emplace("limit7", &Tuning_Registry::_7_limit_just_intonation);
	registry.emplace("just7", &Tuning_Registry::_7_limit_just_intonation);
	registry.emplace("7just", &Tuning_Registry::_7_limit_just_intonation);

	registry.emplace("pythagorean", &Tuning_Registry::pythagorean_tuning);
	registry.emplace("meantone5", &Tuning_Registry::pythagorean_tuning);
	registry.emplace("quintalmeantone", &Tuning_Registry::pythagorean_tuning);
	registry.emplace("fifthmeantone", &Tuning_Registry::pythagorean_tuning);

	registry.emplace("meantone4", &Tuning_Registry::quarter_meantone_tuning);
	registry.emplace("quartermeantone", &Tuning_Registry::quarter_meantone_tuning);
	registry.emplace("quartalmeantone", &Tuning_Registry::quarter_meantone_tuning);
	registry.emplace("fourthmeantone", &Tuning_Registry::quarter_meantone_tuning);
	registry.emplace("meantone", &Tuning_Registry::quarter_meantone_tuning);

	registry.emplace("meantone3", &Tuning_Registry::third_meantone_tuning);
	registry.emplace("thirdmeantone", &Tuning_Registry::third_meantone_tuning);

	registry.emplace("meantone2", &Tuning_Registry::half_meantone_tuning);
	registry.emplace("secondmeantone", &Tuning_Registry::half_meantone_tuning);
	return registry;
}();

constexpr void benedetti_start(MIDI_Dynamic_Just_Intonation &dynamic_justice)
{
	dynamic_justice.play_note(81);
}

constexpr void benedetti_loop(MIDI_Dynamic_Just_Intonation &dynamic_justice)
{
	dynamic_justice.play_note(69); // todo: transpose to E major
	dynamic_justice.play_note(76);

	dynamic_justice.release_note(81);
	dynamic_justice.play_note(83);

	dynamic_justice.release_note(69);
	dynamic_justice.release_note(76);
	dynamic_justice.play_note(74);
	dynamic_justice.play_note(78);

	dynamic_justice.release_note(83);
	dynamic_justice.play_note(81);

	dynamic_justice.release_note(74);
	dynamic_justice.release_note(78);
}

constexpr void benedetti_end(MIDI_Dynamic_Just_Intonation &dynamic_justice)
{
	dynamic_justice.release_note(69);
	dynamic_justice.release_note(74);
	dynamic_justice.release_note(76);
	dynamic_justice.release_note(78);
	dynamic_justice.release_note(81);
	dynamic_justice.release_note(83);
}

constexpr bool close(double a, double b)
{
	return std::abs(a - b) < std::abs(std::min(a, b)) * std::numeric_limits<double>::epsilon();
}

int main()
{
	using namespace std::literals;
	static constexpr auto num_iters = 100;
	MIDI_Dynamic_Just_Intonation dynamic_justice_direct{Tuning_Registry::_5_limit_just_intonation,
														Tuning_Registry::_12_tone_equal_temperament};
	// MIDI_Dynamic_Just_Intonation dynamic_justice{"5limit"s, "12tet"s};
	benedetti_start(dynamic_justice);
	for (auto i = 0; i < num_iters; ++i)
	{
		const auto info = dynamic_justice.play_note(MIDI_Dynamic_Just_Intonation::middle_A_midi_note_id);
		const auto midi = dynamic_justice.release_note(MIDI_Dynamic_Just_Intonation::middle_A_midi_note_id);
		assert(info.input == note_id<12>{});
		// std::cout << std::setprecision(20) << info.frequency << ' ' << 440.0 * std::pow(81.0/80, i) << std::endl;
		// assert(close(440.0 * std::pow(80.0/81, i), info.frequency));
		assert(info.closest_tet == midi);
		benedetti_loop(dynamic_justice);
	}
	benedetti_end(dynamic_justice);
	return 0;
}