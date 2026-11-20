#pragma once
#include <string>
#include <utility>
#include "enums/symbol.hpp"
#include <stdexcept>

class Player {
    private: 
        std::string name_;
        Symbol symbol_;

    public:
        Player(std::string name,Symbol symbol):name_(std::move(name)),symbol_(symbol){
            if (symbol_==Symbol::EMPTY){
                throw std::invalid_argument("Player cannot have EMPTY symbol");
            }
        }

        const std::string& getName() const { return name_; }
        Symbol getSymbol() const { return symbol_; }

        std::string toString(){
            return name_+" (" + getDisplayChar(symbol_)+" )";
        }
};
