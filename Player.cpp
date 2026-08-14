// Player.cpp

#include "provided.h"
#include "support.h"
#include <set>
#include <string>
#include <iostream>
#include <climits>
using namespace std;

class HumanPlayerImpl
{
  public:
    HumanPlayerImpl(HumanPlayer* p);
    int chooseMove(const Scaffold& s, int N, int color);
    virtual bool isInteractive() const {return true;};
    virtual ~HumanPlayerImpl() {m_player = nullptr;};
  private:
    HumanPlayer* m_player;
};


class BadPlayerImpl
{
  public:
    int chooseMove(const Scaffold& s, int N, int color);
};

struct resCol {
    int res;
    int col;
    bool operator<(const resCol& other) const {
        return res < other.res;
    }
};

class SmartPlayerImpl
{
  public:
    int chooseMove(const Scaffold& s, int N, int color);
    int retrieveRating(Scaffold& s, int N);
    resCol determineBestComputerMove(Scaffold& s, int N, int color);
private:
    

};

bool isLegal(const Scaffold &s, int col);


HumanPlayerImpl::HumanPlayerImpl(HumanPlayer* p)
 : m_player(p)
{}

int HumanPlayerImpl::chooseMove(const Scaffold& s, int N, int color)
{
    if (s.numberEmpty() == 0) {
        return 0;
    }
    bool open = false;
    do {
        cout << "Enter a column number: ";
        cin >> N;
        if (N <= s.cols() && N > 0) {
            for (int l = 1; l <= s.levels(); l++) {
                if (s.checkerAt(N, l) == VACANT) {
                    open = true;
                    break;
                }
            }
        }
    }
    while(!open); //get input we can use
    
        return N;
}
    
    

int BadPlayerImpl::chooseMove(const Scaffold& s, int N, int color)
{
    for (int c = 1; c <= s.cols(); c++) { //start at bottom left most and work up and over
        for (int l = 1; l <= s.levels(); l++) {
            if (s.checkerAt(c, l) == VACANT) {
                return c;
            }
        }
    }
    return 0;
}

int SmartPlayerImpl::chooseMove(const Scaffold& s, int N, int color)
{
    Scaffold playOut(s);
    resCol move = determineBestComputerMove(playOut, N, color);
    return move.col;
    
}

resCol SmartPlayerImpl::determineBestComputerMove(Scaffold& playOut, int N, int color) {
    set<resCol> moves;
    for (int c = 1; c <= playOut.cols(); c++) {
        if(isLegal(playOut, c) && playOut.makeMove(c, color)) {
            int newRes = retrieveRating(playOut, N);
            if (newRes == 2)  { //no win, no tie
                resCol move;
                if (color == RED) {
                    move = determineBestComputerMove(playOut, N, BLACK);
                    newRes = move.res;
                }
                else {
                    move = determineBestComputerMove(playOut, N, RED);
                    newRes = move.res;
                }
            }
            playOut.undoMove();
            resCol move;
            move.res = newRes;
            move.col = c;
            moves.insert(move);
        }
    }
    if (color == RED) {
            return *moves.rbegin(); } //best for computer, max
        else {
            return *moves.begin(); } //best for human, min
    
}


int SmartPlayerImpl::retrieveRating(Scaffold& s, int N) { //rates the scaffold
        if (s.numberEmpty() == 0) {
            return 0;
        }
    if(dub(s, RED, N)) {
            return INT_MAX-(s.cols()*s.levels() - s.numberEmpty()); //computer, maximize
            
        }
    if (dub(s, BLACK, N)) { //human, minimize
            return -(INT_MAX - s.cols()*s.levels() - s.numberEmpty());
        }
        return 2; //still going
    }
                        


bool isLegal(const Scaffold &s, int col) { //checks to make sure this move is makeable
    for (int l = 1; l <= s.levels(); l++) {
        if (s.checkerAt(col, l) == VACANT) { //can make this move
            return true;
        }
    }
    return false;
}


//******************** Player derived class functions *************************

//  These functions simply delegate to the Impl classes' functions.  You should
//  not change any of the code from here to the end of this file.

HumanPlayer::HumanPlayer(string nm)
 : Player(nm)
{
    m_impl = new HumanPlayerImpl(this);
}
 
HumanPlayer::~HumanPlayer()
{
    delete m_impl;
}
 
int HumanPlayer::chooseMove(const Scaffold& s, int N, int color)
{
    return m_impl->chooseMove(s, N, color);
}

BadPlayer::BadPlayer(string nm)
 : Player(nm)
{
    m_impl = new BadPlayerImpl;
}
 
BadPlayer::~BadPlayer()
{
    delete m_impl;
}
 
int BadPlayer::chooseMove(const Scaffold& s, int N, int color)
{
    return m_impl->chooseMove(s, N, color);
}

SmartPlayer::SmartPlayer(string nm)
 : Player(nm)
{
    m_impl = new SmartPlayerImpl;
}
 
SmartPlayer::~SmartPlayer()
{
    delete m_impl;
}
 
int SmartPlayer::chooseMove(const Scaffold& s, int N, int color)
{
    return m_impl->chooseMove(s, N, color);
}

