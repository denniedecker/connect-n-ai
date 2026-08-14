//
//  support.h
//  project3
//
//  Created by Dennie Decker on 5/18/25.
//

#include "provided.h"
#ifndef support_h
#define support_h

bool dub(const Scaffold& board, int winner, int N);
bool verticalWin(const Scaffold& board,int winner, int c, int l, int N);
bool horizontalWin(const Scaffold& board, int winner, int c, int l, int N);
bool diagonalWin(const Scaffold& board, int winner, int c, int l, int N);

#endif /* support_h */
