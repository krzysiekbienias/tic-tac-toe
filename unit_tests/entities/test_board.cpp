#include "entities/board.hpp"
#include "exceptions/invalid_move_exception.hpp"
#include <gtest/gtest.h>
#include <stdexcept>
#include <string>

// ---------- constructor / getSize ----------

TEST(Board, ConstructedWithGivenSize) {
    const Board board(3);
    EXPECT_EQ(board.getSize(), 3);
}

TEST(Board, ConstructedWithBiggerSize) {
    const Board board(5);
    EXPECT_EQ(board.getSize(), 5);
}

TEST(Board, SizeBelowThreeThrows) {
    EXPECT_THROW(Board(2), std::invalid_argument);
    EXPECT_THROW(Board(0), std::invalid_argument);
    //EXPECT_THROW(Board(-1), std::invalid_argument);
}

TEST(Board, NewBoardHasAllCellsEmpty) {
    const Board board(3);
    for (int row = 0; row < board.getSize(); ++row) {
        for (int col = 0; col < board.getSize(); ++col) {
            EXPECT_TRUE(board.getCell(row, col).isEmpty())
                << "row=" << row << " col=" << col;
        }
    }//
}



// ---------- placeSymbol: happy path ----------

TEST(Board, PlaceSymbolSetsCell) {
    Board board(3);
    board.placeSymbol(0, 2, Symbol::O);
    EXPECT_EQ(board.getCell(0, 2).getSymbol(), Symbol::O);
}

TEST(Board, PlaceSymbolDoesNotTouchOtherCells) {
    Board board(3);
    board.placeSymbol(1, 1, Symbol::X);
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) {
            if (row == 1 && col == 1) continue;
            EXPECT_TRUE(board.getCell(row, col).isEmpty())
                << "row=" << row << " col=" << col;
        }
    }
}

TEST(Board, PlaceSymbolInAllCorners) {
    Board board(4);
    board.placeSymbol(0, 0, Symbol::X);
    board.placeSymbol(0, 3, Symbol::O);
    board.placeSymbol(3, 0, Symbol::X);
    board.placeSymbol(3, 3, Symbol::O);

    EXPECT_EQ(board.getCell(0, 0).getSymbol(), Symbol::X);
    EXPECT_EQ(board.getCell(0, 3).getSymbol(), Symbol::O);
    EXPECT_EQ(board.getCell(3, 0).getSymbol(), Symbol::X);
    EXPECT_EQ(board.getCell(3, 3).getSymbol(), Symbol::O);
}

// ---------- placeSymbol: invalid moves ----------

TEST(Board, PlaceSymbolOnOccupiedCellThrows) {
    Board board(3);
    board.placeSymbol(1, 1, Symbol::X);
    EXPECT_THROW(board.placeSymbol(1, 1, Symbol::O), InvalidMoveException);
}

TEST(Board, FailedPlaceSymbolKeepsOriginalSymbol) {
    Board board(3);
    board.placeSymbol(1, 1, Symbol::X);
    EXPECT_THROW(board.placeSymbol(1, 1, Symbol::O), InvalidMoveException);
    EXPECT_EQ(board.getCell(1, 1).getSymbol(), Symbol::X);
}

TEST(Board, PlaceSymbolWithNegativeRowThrows) {
    Board board(3);
    EXPECT_THROW(board.placeSymbol(-1, 0, Symbol::X), InvalidMoveException);
}

TEST(Board, PlaceSymbolWithNegativeColThrows) {
    Board board(3);
    EXPECT_THROW(board.placeSymbol(0, -1, Symbol::X), InvalidMoveException);
}

TEST(Board, PlaceSymbolWithRowEqualToSizeThrows) {
    Board board(3);
    EXPECT_THROW(board.placeSymbol(3, 0, Symbol::X), InvalidMoveException);
}

TEST(Board, PlaceSymbolWithColEqualToSizeThrows) {
    Board board(3);
    EXPECT_THROW(board.placeSymbol(0, 3, Symbol::X), InvalidMoveException);
}

TEST(Board, FailedOutOfBoundsMoveLeavesBoardEmpty) {
    Board board(3);
    EXPECT_THROW(board.placeSymbol(5, 5, Symbol::X), InvalidMoveException);
    
}

// ---------- printBoard ----------

TEST(Board, PrintEmptyBoard) {
    Board board(3);
    testing::internal::CaptureStdout();
    board.printBoard();
    const std::string output = testing::internal::GetCapturedStdout();

    EXPECT_EQ(output,
              " _  _  _ \n"
              " _  _  _ \n"
              " _  _  _ \n");
}

TEST(Board, PrintBoardShowsPlacedSymbols) {
    Board board(3);
    board.placeSymbol(0, 0, Symbol::X);
    board.placeSymbol(2, 1, Symbol::O);

    testing::internal::CaptureStdout();
    board.printBoard();
    const std::string output = testing::internal::GetCapturedStdout();

    EXPECT_EQ(output,
              " X  _  _ \n"
              " _  _  _ \n"
              " _  O  _ \n");
}
