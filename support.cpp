//
//  support.cpp
//  project3
//
//  Created by Dennie Decker on 5/18/25.
//

#include <stdio.h>
#include "support.h"

bool dub(const Scaffold& board, int winner, int N) {
    for (int c = 1; c <= board.cols(); c++ ) {
        for(int l = 1; l <= board.levels(); l++) {
            if(board.checkerAt(c, l) == winner) {
                if(verticalWin(board, winner, c, l, N)) return true;
                if(horizontalWin(board, winner, c, l, N)) return true;
                if (diagonalWin(board, winner, c, l, N)) return true; //not super efficient...
                
            }
            
        }
    }
    return false;
    //goes strictly from left to right and bottom to top, so should only have ot look left at up (and in the case of diagnol, down
    //for efficiency, each win function only checks within N-1 levels/columns in it's area
}

bool verticalWin(const Scaffold& board, int winner, int c, int l, int N)  { //checking vertical, so move levels
    int counter = 1; //bc we know we have one in a row
    int lev = board.levels();
    if (l + (N-1) > lev) { //start low so there is a chance of vertical win
        return false;
    }
    for (int i = 1; l+i <= lev; i++) {
        if (board.checkerAt(c, l+i) == winner) {
            counter++;
            if (counter == N) {
                return true;
            }
        }
        else {
            break;
        }
    }
    
    return false;
}

bool horizontalWin(const Scaffold& board, int winner, int c, int l, int N) { //checking horizontal, so move columns not levels
    int counter = 1; //bc we know we have one in a row
    int col = board.cols();
    if (c + (N-1) > col) { //must have a chance of reaching N
        return false;
    }
    for (int i = 1; c+i <= col; i++) {
        if(board.checkerAt(c+i, l) == winner) {
            counter++;
            if (counter == N) {
                return true;
            }
        }
        else {
            break;
        }
    }
    return false;
    
}

bool diagonalWin(const Scaffold& board, int winner, int c, int l, int N)  { //check diagonal, move columns and check up and down
    int counter = 1; //bc we know we have one in a row
    int col = board.cols();
    int lev = board.levels();
    if (c + (N-1) > col) { //must have a chance of reaching N
        return false;
    }
    for (int i = 1; c+i <= col && l+i <= lev; i++) {
        if(board.checkerAt(c+i, l + i) == winner) {
            counter++;
            if (counter == N) {
                return true;
            }
            else {
                break;
            }
        }
    }
    counter = 1; //reset and check diagonal down;
    for (int i = 1; c+i <= col && l-i > 0; i++) {
        if(board.checkerAt(c+i, l - i) == winner) {
            counter++;
            if (counter == N) {
                return true;
            }
        }
        else {
            break;
        }
    }
    
    return false;
}

