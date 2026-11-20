#pragma once
#include "enums/symbol.hpp"

class Cell{
    private:
        Symbol symbol_;
    public:
        explicit Cell(Symbol symbol = Symbol::EMPTY):symbol_(symbol){}

        Symbol getSymbol() const { return symbol_; }
        void setSymbol(Symbol symbol) { symbol_ = symbol; }
        bool isEmpty() const { return symbol_ == Symbol::EMPTY; }
};
