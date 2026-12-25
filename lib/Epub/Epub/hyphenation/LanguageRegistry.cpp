#include "LanguageRegistry.h"

// Pattern licenses and copyright notices: licenses/hyphenation.txt.

#include <algorithm>
#include <array>

#include "HyphenationCommon.h"
#include "generated/hyph-en.trie.h"
#include "generated/hyph-ru.trie.h"
#include "generated/hyph-uk.trie.h"

namespace {

// Wren builds in only these languages. Words in other languages wrap without hyphens.
// English hyphenation patterns (3/3 minimum prefix/suffix length)
LanguageHyphenator englishHyphenator(en_patterns, isLatinLetter, 3, 3);
LanguageHyphenator russianHyphenator(ru_patterns, isCyrillicLetter);
LanguageHyphenator ukrainianHyphenator(uk_patterns, isCyrillicLetter);

using EntryArray = std::array<LanguageEntry, 3>;

const EntryArray& entries() {
  static const EntryArray kEntries = {{{"english", "en", &englishHyphenator},
                                       {"russian", "ru", &russianHyphenator},
                                       {"ukrainian", "uk", &ukrainianHyphenator}}};
  return kEntries;
}

}  // namespace

const LanguageHyphenator* getLanguageHyphenatorForPrimaryTag(const std::string& primaryTag) {
  const auto& allEntries = entries();
  const auto it = std::find_if(allEntries.begin(), allEntries.end(),
                               [&primaryTag](const LanguageEntry& entry) { return primaryTag == entry.primaryTag; });
  return (it != allEntries.end()) ? it->hyphenator : nullptr;
}
