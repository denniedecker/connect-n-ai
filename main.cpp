#include "provided.h"
#include <iostream>
#include <string>

int main()
{
    std::string name;
    std::cout << "What's your name? ";
    std::getline(std::cin, name);

    HumanPlayer human(name.empty() ? "Player" : name);
    SmartPlayer computer("Computer");

    // The smart player is RED and moves first.
    Game game(4, 4, 3, &computer, &human);
    game.play();

    return 0;
}
