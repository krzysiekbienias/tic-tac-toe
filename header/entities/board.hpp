#pragma once

#include <entities/cell.hpp>
#include <enums/symbol.hpp>
#include <stdexcept>
#include <vector>


using std::vector;


class Board{
    private:
    int size_;
        vector<vector<Cell>> grid_;
        void validatePosition(int row, int col) const;
    
    public:
        Board(int size):size_(size),grid_(size, vector<Cell>(size)){
            if(size_<3){
                throw std::invalid_argument("Board size must be at least 3");
            }
        };
        
        Cell getCell(int row,int col) const;
        void printBoard();
        void placeSymbol(int row, int col, Symbol symbol);

        bool isFull()const; 

        bool isCellEmpty(int row, int col) const;

        int getSize()const {
            return size_;
        }
        


};

