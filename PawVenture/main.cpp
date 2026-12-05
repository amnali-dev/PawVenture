#include <SFML/Graphics.hpp>
#include <iostream>
#include "Globals.h"
#include "Game.h"

int main()
{
    sf::RenderWindow win(sf::VideoMode({ WIN_WIDTH,WIN_HEIGHT }), "Cat Runner");
    Game game(win);
    game.startGameLoop();
    return 0;
}
