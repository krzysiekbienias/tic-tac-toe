#pragma once

enum class Symbol{
    X,
    O,
    EMPTY
};
//pamietaj ze enum nie moze miec metod, stand alone dlatego ponizej


inline char getDisplayChar(Symbol symbol){
    switch (symbol){
        case Symbol::X: return 'X';
        case Symbol::O: return 'O';
        case Symbol::EMPTY: return '_';
    }
    return '?';
}