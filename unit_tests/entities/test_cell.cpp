#include "entities/cell.hpp"
#include <gtest/gtest.h>

TEST(Cell, DefaultIsEmpty) {
    const Cell cell;
    EXPECT_EQ(cell.getSymbol(), Symbol::EMPTY);
    EXPECT_TRUE(cell.isEmpty());
}

TEST(Cell, ConstructedWithSymbol) {
    const Cell cell(Symbol::X);
    EXPECT_EQ(cell.getSymbol(), Symbol::X);
    EXPECT_FALSE(cell.isEmpty());
}

TEST(Cell, SetSymbolChangesState) {
    Cell cell;
    cell.setSymbol(Symbol::O);
    EXPECT_EQ(cell.getSymbol(), Symbol::O);
    EXPECT_FALSE(cell.isEmpty());
}

TEST(Cell, SetSymbolBackToEmpty) {
    Cell cell(Symbol::X);
    cell.setSymbol(Symbol::EMPTY);
    EXPECT_TRUE(cell.isEmpty());
}
