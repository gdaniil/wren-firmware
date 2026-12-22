#include <gtest/gtest.h>

#include "src/wren/home/HomeState.h"

TEST(HomeState, SortRowsSkipPinnedAndContinueBooks) {
  const uint16_t skipped[] = {1, 2, 3};
  EXPECT_EQ(wren::home::sortRowFor(0, skipped, 3, 5), 0);
  EXPECT_EQ(wren::home::sortRowFor(1, skipped, 3, 5), 4);
  EXPECT_EQ(wren::home::sortRowFor(2, skipped, 3, 5), wren::home::NO_BOOK);
  EXPECT_EQ(wren::home::sortRowFor(2, nullptr, 0, 5), 2);
}

TEST(HomeState, FocusAndScrollClamp) {
  EXPECT_EQ(wren::home::moveFocus(0, -1, 0, 4), 3);
  EXPECT_EQ(wren::home::moveFocus(3, 1, 0, 4), 0);
  EXPECT_EQ(wren::home::moveFocus(-1, -1, -1, 4), 3);
  EXPECT_EQ(wren::home::moveFocus(3, 1, -1, 4), -1);
  EXPECT_EQ(wren::home::moveFocus(1, -1, -1, 4), 0);
  EXPECT_EQ(wren::home::moveFocus(-1, 1, -1, 0), -1);
}

// X3 portrait: card 232, list from 284, rows 112, 620 px for the focused item.
TEST(HomeState, ColumnScrollRevealsFocus) {
  using wren::home::revealScroll;
  EXPECT_EQ(revealScroll(0, 0, 232, 620, 2000, 232), 0);
  EXPECT_EQ(revealScroll(0, 508, 620, 620, 2000, 232), 0);      // third row already fits
  EXPECT_EQ(revealScroll(0, 620, 732, 620, 2000, 232), 112);    // fourth row moves the column, card included
  EXPECT_EQ(revealScroll(112, 396, 508, 620, 2000, 232), 112);  // going back up stays put while visible
  EXPECT_EQ(revealScroll(560, 244, 396, 620, 2000, 232), 244);  // first row brings the section line
  EXPECT_EQ(revealScroll(560, 0, 232, 620, 2000, 232), 0);
  EXPECT_EQ(revealScroll(0, 1888, 2000, 620, 2000, 232), 1380);  // wrap to the last row
  EXPECT_EQ(revealScroll(500, 0, 40, 620, 300, 0), 0);           // short list never scrolls
  EXPECT_EQ(revealScroll(0, 732, 844, 620, 2000, 232), 232);     // an 8 px sliver of card goes too
}

TEST(HomeState, RowsInViewCountPartialRows) {
  auto range = wren::home::rowsInView(0, 632, 284, 112, 42);
  EXPECT_EQ(range.first, 0);
  EXPECT_EQ(range.end, 4);
  range = wren::home::rowsInView(400, 632, 284, 112, 42);
  EXPECT_EQ(range.first, 1);
  EXPECT_EQ(range.end, 7);
  range = wren::home::rowsInView(0, 632, 40, 112, 2);
  EXPECT_EQ(range.end, 2);
  range = wren::home::rowsInView(0, 632, 40, 112, 0);
  EXPECT_EQ(range.first, 0);
  EXPECT_EQ(range.end, 0);
}

TEST(HomeState, ScreenAndPresentationChoices) {
  using wren::home::ScreenState;
  EXPECT_EQ(wren::home::screenState(true, 0, false), ScreenState::Scanning);
  EXPECT_EQ(wren::home::screenState(false, 0, false), ScreenState::Empty);
  EXPECT_EQ(wren::home::screenState(false, 0, true), ScreenState::Search);
  EXPECT_EQ(wren::home::screenState(false, 1, false), ScreenState::Library);
  EXPECT_EQ(wren::home::titleHash(""), 2166136261u);
  EXPECT_LT(wren::home::coverPattern("book"), 5u);
  EXPECT_FALSE(wren::home::useSmallTabFont(92, 100));
  EXPECT_TRUE(wren::home::useSmallTabFont(93, 100));
}
