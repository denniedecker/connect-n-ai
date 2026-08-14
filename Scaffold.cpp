// Scaffold.cpp

#include "provided.h"
#include <cstdlib>
#include <iostream>
#include <utility>
#include <stack>
#include <vector>
using namespace std;

class ScaffoldImpl
{
  public:
    ScaffoldImpl(int nColumns, int nLevels);
    int cols() const;
    int levels() const;
    int numberEmpty() const;
    int checkerAt(int column, int level) const;
    void display() const;
    bool makeMove(int column, int color);
    int undoMove();
    ScaffoldImpl(const ScaffoldImpl& other);
private:
    int m_cols;
    int m_levs;
    int m_remaining;
    vector<vector<double>> m_grid;
    stack<int> moves; //push onto stack col them level, so when popped goes level col
    
};

ScaffoldImpl::ScaffoldImpl(int nColumns, int nLevels) : m_cols(nColumns),  m_levs(nLevels), m_remaining(nColumns*nLevels)
{
    if (nColumns <= 0 || nLevels <= 0) {
        cerr << "Scaffold created with bad size " << nColumns << " by "
             << nLevels << "!" << endl;
        exit(1);
    }
    m_grid.resize(nLevels);
    for (int l = 0; l < nLevels; l++)
        m_grid[l].resize(nColumns);

    for (int l = 0; l < nLevels; l++)
        for (int c = 0; c < nColumns; c++)
            m_grid[l][c] = -1;
    
}

ScaffoldImpl::ScaffoldImpl(const ScaffoldImpl& other) {
    if (this == &other) {
        return;
    }
    else {
        m_cols = other.m_cols;
        m_levs = other.m_levs;
        m_remaining = other.m_remaining;
        m_grid.resize(other.m_levs);
        for (int l = 0; l < m_levs; l++) {
            m_grid[l].resize(m_cols);
        }
        for (int l = 0; l < m_levs; l++)
            for (int c = 0; c < m_cols; c++)
                m_grid[l][c] = other.m_grid[l][c];
        
    }
    
    
}

int ScaffoldImpl::cols() const
{
    return m_cols;
}

int ScaffoldImpl::levels() const
{
    return m_levs;
}

int ScaffoldImpl::numberEmpty() const
{
    return m_remaining;
}

int ScaffoldImpl::checkerAt(int column, int level) const

{
    if (m_grid[level-1][column-1] == RED) return RED;
    if (m_grid[level-1][column-1] == BLACK) return BLACK;
    else return VACANT;
}

void ScaffoldImpl::display() const
{
    char placeholder;
    for (int l = m_levs - 1; l >= 0; l--) {
        for (int c = 0; c < m_cols; c++ ) {
            placeholder =  m_grid[l][c];
            switch(placeholder) {
                case RED:
                    cout << '|' << 'R';
                    break;
                case BLACK:
                    cout << '|' << 'B';
                    break;
                case VACANT:
                    cout << '|' << ' ';
                    break;
            }
            if (c == m_cols-1) {
                cout << '|'; //need that last |
            }
        }
        cout << endl;
        
    }
    for (int c = 0; c < m_cols; c++) {
        cout << '+' << '-';
    }
    cout << '+' << endl; //need the weird thing at the bottom
            
    
}

bool ScaffoldImpl::makeMove(int column, int color)
{
    if(column < 1 || column > m_cols) {
        return false; //checking for bad input
    }
    for (int l = 0; l < m_levs; l++) {
        if (m_grid[l][column-1] == VACANT) { //see if there is an open spot in the level
            if (color == RED) {
                m_grid[l][column-1] = RED;
            }
            if (color == BLACK) {
                m_grid[l][column-1] = BLACK;
            }
            moves.push(column-1);
            moves.push(l); //track the move
            m_remaining--;
            return true;
        }
    }
    return false;
}

int ScaffoldImpl::undoMove() //moves stored in stack. pop stack to undo move
{
    if (moves.empty()) {
        return 0;
    }
    int undoLev = moves.top();
    moves.pop(); // so we can get the col
    int undoCol = moves.top();
    moves.pop(); //remove the move
    m_grid[undoLev][undoCol] = VACANT;
    m_remaining++; //open space now
    return undoCol+1; //col number
    
}



//******************** Scaffold functions *******************************

//  These functions simply delegate to ScaffoldImpl's functions.  You should
//  not change any of the code from here to the end of this file.

Scaffold::Scaffold(int nColumns, int nLevels)
{
    m_impl = new ScaffoldImpl(nColumns, nLevels);
}
 
Scaffold::~Scaffold()
{
    delete m_impl;
}
 
Scaffold::Scaffold(const Scaffold& other)
{
    m_impl = new ScaffoldImpl(*other.m_impl);
}
 
Scaffold& Scaffold::operator=(const Scaffold& rhs)
{
    if (this != &rhs)
    {
        Scaffold temp(rhs);
        swap(m_impl, temp.m_impl);
    }
    return *this;
}
 
int Scaffold::cols() const
{
    return m_impl->cols();
}

int Scaffold::levels() const
{
    return m_impl->levels();
}

int Scaffold::numberEmpty() const
{
    return m_impl->numberEmpty();
}

int Scaffold::checkerAt(int column, int level) const
{
    return m_impl->checkerAt(column, level);
}
 
void Scaffold::display() const
{
    m_impl->display();
}
 
bool Scaffold::makeMove(int column, int color)
{
    return m_impl->makeMove(column, color);
}
 
int Scaffold::undoMove()
{
    return m_impl->undoMove();
}
