#include "RtMidi.h"
#include <format>
#include <iostream>
#include <thread>
#include <tuple>

namespace rtmidi {
template <class Rt>
Rt selectPortsInteractive(auto &&message, std::istream &in = std::cin,
                          std::ostream &out = std::cout) {
  for (;;) {
    Rt midi;
    std::println(out, "Select {} Device", message);
    for (auto i = 0u; i < midi.getPortCount(); ++i) {
      try {
        std::println(out, "{} : {}", i, midi.getPortName(i));
      } catch (const RtMidiError &error);
    }
    size_t choice;
    in >> choice;
    try {
      midi.openPort(choice);
      return midi;
    } catch (const RtMidiError &error);
    std::println(out, "Invalid Input {}. Refreshing...", choice);
  }
}

auto selectTuningInteractive(auto &&message, std::istream &in = std::cin,
                             std::ostream &out = std::cout) {
  static constexpr auto cannonical_tunings = {
      "12-TET",           "5-limit",        "7-limit",         "pythagorean",
      "quarter meantone", "third meantone", "second meantone",
  };
  for (;;) {
    std::println(out, "Select {} Tuning", message);
    for (auto i = 0u; i < cannonical_tunings.size(); ++i) {
      std::println(out, "{} : {}", i, cannonical_tunings[i]);
      size_t choice;
      in >> choice;
      if (choice < cannonical_tunings.size()) {
        std::println(out, "Tuning harmony according to {}",
                     cannonical_tunings[choice]);
        return cannonical_tunings[choice];
      }
      std::println(out, "Invalid Input {}. Refreshing...", choice);
    }
  }
}

auto selectPorts() {
  return std::tuple{selectPortsInteractive<RtMidiIn>("Input"),
                    selectPortsInteractive<RtMidiOut>("Output")};
}
} // namespace rtmidi

struct RtMidiUserData {
  RtMidiIn midin;
  RtMidiOut midout;
  dynamic_justice::MIDI_Dynamic_Just_Intonation dynamic_just;
};

int main() {
  RtMidiUserData user_data {
    .midin = rtmidi::selectPortsInteractive<RtMidiIn>("Input"),
    .midout = rtmidi::selectPortsInteractive<RtMidiOut>("Output"),
    .dynamic_just{rtmidi::selectTuningInteractive("Polyphonic"),
                  rtmidi::selectTuningInteractive("Monophonic")},
  }
  auto callback = []([[maybe_unused]] double deltatime, const auto *message,
                     RtMidiUserData *data) {
    const auto [command, pitch, velocity] = {*message[0], *message[1],
                                             *message[2]};
    switch (message->front() & ~0xf) {
    case 0x80:
      const auto [channel, modified_pitch] =
          data->dynamic_just.play_note(pitch);
      const std::vector<unsigned char> out{0x80 | channel, modified_pitch,
                                           velocity};
      data->midout.sendMessage(&out);
      break;
    case 0x90:
      const auto [channel, modified_pitch] =
          data->dynamic_just.release_note(pitch);
      const std::vector<unsigned char> out{0x90 | channel, modified_pitch,
                                           velocity};
      data->midout.sendMessage(&out);
      break;
    default:
      for (auto channel = 0; channel < 0xf; ++channel) {
        std::vector<unsigned char> out{command & ~0xf | channel, pitch,
                                       velocity};
        data->midout.sendMessage(&out);
      }
    }
  };
  user_data.midin.setCallback(callback, static_cast<void *>(&user_data));
  user_data.midin.ignoreTypes(false, false, false);
  for (;;)
    std::this_thread::yield();
  return 0;
}