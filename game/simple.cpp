#include <SDL.h>
#include <iostream>

using namespace std;

#include "MediaManager.hpp"
#include "Game.hpp"
#include "MyGame.hpp"

MediaManager mm;

int main(int argc, char* args[]) {
    MyGame m;
    m.run();
    return 0;
}