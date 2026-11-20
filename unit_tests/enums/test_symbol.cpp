#include "enums/symbol.hpp"
#include <gtest/gtest.h>

TEST(Symbol, DisplayChar) {
    EXPECT_EQ(getDisplayChar(Symbol::X), 'X');
    EXPECT_EQ(getDisplayChar(Symbol::O), 'O');
    EXPECT_EQ(getDisplayChar(Symbol::EMPTY), '_');
}
