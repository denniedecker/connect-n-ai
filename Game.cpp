// Game.cpp

#include "provided.h"
#include "support.h"
#include <iostream>
#include <cstdlib>
using namespace std;

class GameImpl
{
  public:
    GameImpl(int nColumns, int nLevels, int N, Player* red, Player* black);
    bool completed(int& winner) const;
    bool takeTurn();
    void play();
    int checkerAt(int c, int r) const;
    ~GameImpl();
private:
    Scaffold* m_board;
    Player* m_Red;
    Player* m_Black;
    int m_N;
    int m_turn;
    int m_prev;
};

GameImpl::GameImpl(int nColumns, int nLevels, int N, Player* red, Player* black) : m_Red(red), m_Black(black), m_turn(RED), m_prev(BLACK)
{
    if (N <= 0) {
        cerr << "Bad N input" << endl;
        exit(1);
    }
    m_N = N;
    m_board = new Scaffold(nColumns, nLevels);
}

bool GameImpl::completed(int& winner) const
{
    if (dub(*m_board, BLACK, m_N)) { //checks for black win
        winner = BLACK;
        return true;
    }
    if(dub(*m_board, RED, m_N)) { //checks for red win
        winner = RED;
        return true;
    }
    if(m_board->numberEmpty() == 0) {
        winner = TIE_GAME;
        return true;
    }
    else {
        return false;
    }
    
}

bool GameImpl::takeTurn()
{
    int col;
    if (completed(m_turn)) return false;
    else {
        if (m_turn == RED) {
            col = m_Red->chooseMove(*m_board, m_N, RED);
            m_board->makeMove(col, RED);
            m_turn = BLACK;
            m_prev = RED;
            return true;
        }
        else {
            col = m_Black->chooseMove(*m_board, m_N, BLACK);
            m_board->makeMove(col, BLACK);
            m_turn = RED;
            m_prev = BLACK;
            return true;
        }
    }
}

void GameImpl::play()
{
    int stopper = 0;
    do {
        m_board->display();
        if (m_turn == RED) {
            cout << m_Red->name() << "'s turn" << endl; }
        else {
            cout << m_Black->name() << "'s turn" << endl;
        }
        cout << m_board->numberEmpty() << " spaces left" << endl;
        takeTurn();
        stopper++;
        if (!m_Red->isInteractive() && !
            m_Black->isInteractive() && stopper >= 3) { //stop for computer only games
                cout << "Press enter to continue: ";
                cin.ignore(1000, '\n');
                stopper = 0;
            
        }
        
    }
    while (!completed(m_prev));
    
    m_board->display();
    if (m_prev == RED) {
        cout << m_Red->name() << " wins!" << endl;
    }
    else if (m_prev == BLACK) {
        cout << m_Black->name() << " wins!" << endl;
    }
    else {
        cout << "Tie game!" << endl;
    }
    
    
}

int GameImpl::checkerAt(int c, int r) const
{
    return m_board->checkerAt(c, r);
}


GameImpl::~GameImpl() { //dynamically allocated, so must be deleted
    delete m_board;
}

//******************** Game functions **************************************

//  These functions simply delegate to GameImpl's functions.  You should not
//  change any of the code from here to the end of this file.

Game::Game(int nColumns, int nLevels, int N, Player* red, Player* black)
{
    m_impl = new GameImpl(nColumns, nLevels, N, red, black);
}
 
Game::~Game()
{
    delete m_impl;
}
 
bool Game::completed(int& winner) const
{
    return m_impl->completed(winner);
}

bool Game::takeTurn()
{
    return m_impl->takeTurn();
}

void Game::play()
{
    m_impl->play();
}
 
int Game::checkerAt(int c, int r) const
{
    return m_impl->checkerAt(c, r);
}
