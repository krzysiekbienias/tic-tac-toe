#include "exceptions/invalid_move_exception.hpp"
#include <gtest/gtest.h>

#include <exception>
#include <string>
#include <type_traits>

TEST(InvalidMoveException, IsRuntimeError) {
    static_assert(std::is_base_of_v<std::runtime_error, InvalidMoveException>);
    static_assert(std::is_base_of_v<std::exception, InvalidMoveException>);
}

TEST(InvalidMoveException, IsNotImplicitlyConvertibleFromString) {
    static_assert(!std::is_convertible_v<std::string, InvalidMoveException>);
}

TEST(InvalidMoveException, StoresMessage) {
    const InvalidMoveException ex("Cell already occupied");
    EXPECT_STREQ(ex.what(), "Cell already occupied");
}

TEST(InvalidMoveException, StoresEmptyMessage) {
    const InvalidMoveException ex("");
    EXPECT_STREQ(ex.what(), "");
}

TEST(InvalidMoveException, CanBeThrownAndCaughtByOwnType) {
    EXPECT_THROW(throw InvalidMoveException("bad move"), InvalidMoveException);
}

TEST(InvalidMoveException, CanBeCaughtAsRuntimeError) {
    try {
        throw InvalidMoveException("out of range");
    } catch (const std::runtime_error& e) {
        EXPECT_STREQ(e.what(), "out of range");
        return;
    }
    FAIL() << "InvalidMoveException was not caught as std::runtime_error";
}

TEST(InvalidMoveException, CanBeCaughtAsStdException) {
    try {
        throw InvalidMoveException("generic");
    } catch (const std::exception& e) {
        EXPECT_STREQ(e.what(), "generic");
        return;
    }
    FAIL() << "InvalidMoveException was not caught as std::exception";
}

TEST(InvalidMoveException, CopyPreservesMessage) {
    const InvalidMoveException original("copied");
    const InvalidMoveException copy(original);
    EXPECT_STREQ(copy.what(), "copied");
}
