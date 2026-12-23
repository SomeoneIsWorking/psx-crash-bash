#pragma once

#include <cstdint>
#include <span>
#include <string_view>

class Core;

namespace crashbash::save {

// One of a module's own strings, replaced where it lies.
struct Rewording {
  std::uint32_t address = 0;
  std::string_view retail;
  std::string_view words; // no longer than `retail`
};

// A module's one-language text table made to show another string.
struct Redirection {
  std::uint32_t table = 0;
  std::uint32_t text = 0;
};

constexpr bool rewordingsFit(std::span<const Rewording> texts) {
  for (const Rewording &text : texts) {
    if (text.words.size() > text.retail.size()) {
      return false;
    }
  }
  return true;
}

// Writes each string over the retail one. The caller has just loaded the authenticated module that holds them; a string
// that is not retail's is reported and left.
void rewordTexts(Core &core, std::span<const Rewording> texts);

void redirectTexts(Core &core, std::span<const Redirection> texts);

} // namespace crashbash::save
