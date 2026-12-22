#include "entities/board.hpp"
#include <iostream>
#include "enums/symbol.hpp"
#include "exceptions/invalid_move_exception.hpp"

void Board::printBoard(){
    for (int i=0;i<size_;++i){
        for(int j=0;j<size_;++j){
            Symbol current_symbol=grid_[i][j].getSymbol();
            char char_sym=getDisplayChar(current_symbol);
            std::cout<<" "<<char_sym<< " ";
        }
        std::cout<<'\n';
    } 
}

//this is private method
void Board::validatePosition(int row, int col) const{
    if(row<0 || row >=size_ || col<0 || col>=size_){
        throw InvalidMoveException("Invalid Position");
    }
}



Cell Board:: getCell(int row,int col) const{
    validatePosition(row, col);
    return grid_[row][col];
}
//tu np nie mozesz dac const bo zmienia pole klasy wiec nie jest statyczne
void Board::placeSymbol(int row, int col, Symbol sym){
    validatePosition(row,col);
    if(!grid_[row][col].isEmpty()){
        throw InvalidMoveException("Cell already occupied");
    }
    grid_[row][col].setSymbol(sym);
    }

bool Board::isFull()const{
    for (int i = 0; i < size_; i++) {
        for (int j = 0; j < size_; j++){
            if(grid_[i][j].isEmpty()){
                return false;//jak jeszcze jakis mamy eempty to nie nie jest full
            }
        }
        
    }
    return true;
}

// bool Board::isCellEmpty(int row, int col) const;