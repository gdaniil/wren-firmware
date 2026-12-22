#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>

namespace wren::home {

constexpr uint16_t NO_BOOK = UINT16_MAX;

// Skipped RecentDesc rows are sorted and unique. This maps the unpinned
// portion of the list to a sort row without reading the index for each skip.
inline uint16_t sortRowFor(uint16_t row, const uint16_t* skipped, size_t skippedCount, uint16_t indexCount) {
  uint32_t result = row;
  for (size_t i = 0; i < skippedCount; ++i) {
    if (skipped[i] <= result) ++result;
  }
  return result < indexCount ? static_cast<uint16_t>(result) : NO_BOOK;
}

enum class ScreenState { Scanning, Empty, Library, Search };

inline ScreenState screenState(bool scanning, uint16_t bookCount, bool searching) {
  if (scanning) return ScreenState::Scanning;
  if (searching) return ScreenState::Search;
  return bookCount == 0 ? ScreenState::Empty : ScreenState::Library;
}

// One step through [first, itemCount), wrapping at both ends. first is -1 when the continue card can take focus.
inline int moveFocus(int focus, int delta, int first, int itemCount) {
  const int span = itemCount - first;
  if (span <= 0) return first;
  return first + ((focus - first + delta) % span + span) % span;
}

// The home column (card, section line, rows) scrolls in pixels. It moves as little as it takes to show
// [top, bottom) of the focused item. A card left as a thin sliver is scrolled out.
inline int revealScroll(int scroll, int top, int bottom, int viewHeight, int contentHeight, int cardHeight) {
  constexpr int MIN_CARD_SLIVER = 24;
  const int limit = std::max(0, contentHeight - viewHeight);
  scroll = std::min(std::max(scroll, bottom - viewHeight), top);
  scroll = std::max(0, std::min(scroll, limit));
  const int sliver = cardHeight - scroll;
  if (sliver > 0 && sliver < MIN_CARD_SLIVER && cardHeight <= limit) scroll = cardHeight;
  return scroll;
}

// Rows [first, end) that show at least one pixel. listTop is where row 0 starts in the column.
struct RowRange {
  int first;
  int end;
};
inline RowRange rowsInView(int scroll, int viewHeight, int listTop, int rowHeight, int rowCount) {
  const int first = std::min(rowCount, std::max(0, scroll - listTop) / rowHeight);
  const int end = std::min(rowCount, (std::max(0, scroll + viewHeight - listTop) + rowHeight - 1) / rowHeight);
  return {first, std::max(first, end)};
}

inline uint32_t titleHash(const char* title) {
  uint32_t hash = 2166136261u;
  while (*title) {
    hash = (hash ^ static_cast<uint8_t>(*title++)) * 16777619u;
  }
  return hash;
}

inline unsigned coverPattern(const char* title) { return titleHash(title) % 5; }
inline bool useSmallTabFont(int labelWidth, int cellWidth) { return labelWidth > cellWidth - 8; }

}  // namespace wren::home
