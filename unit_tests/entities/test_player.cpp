#include "entities/player.hpp"
#include <gtest/gtest.h>

TEST(Player, StoresNameAndSymbol) {
    const Player player("Alice", Symbol::X);
    EXPECT_EQ(player.getName(), "Alice");
    EXPECT_EQ(player.getSymbol(), Symbol::X);
}

TEST(Player, SecondPlayerWithO) {
    const Player player("Bob", Symbol::O);
    EXPECT_EQ(player.getName(), "Bob");
    EXPECT_EQ(player.getSymbol(), Symbol::O);
}

TEST(Player, ThrowsOnEmptySymbol) {
    EXPECT_THROW(Player("Bob", Symbol::EMPTY), std::invalid_argument);
}

TEST(Player, ToStringContainsNameAndSymbol) {
    Player x("Alice", Symbol::X);
    Player o("Bob", Symbol::O);
    EXPECT_EQ(x.toString(), "Alice (X )");
    EXPECT_EQ(o.toString(), "Bob (O )");
}
