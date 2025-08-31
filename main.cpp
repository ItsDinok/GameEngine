#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <iostream>
#include "Core/Engine.h"

int main() {
	Engine engine;
	engine.run();

	SDL_Quit();
    return 0;
}
