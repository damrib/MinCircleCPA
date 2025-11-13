#include "gui.h"
#include "geometry.h"
#include "circle.h"
#include "droite.h"
#include <iostream>

int main()
{

	SDL_Init(SDL_INIT_VIDEO);
	gui::createWindow("Flash Cards", "1.0", "com.identifier.Flash_Cards");
	gui::createRenderer();

	while (!gui::exit)
	{
		SDL_Event event;
		while (SDL_PollEvent(&event)) {
			gui::processAppEvent(&event);
			gui::render();
		}

	}

	gui::destroyRenderer();
	gui::destroyWindow();
	SDL_Quit();

	return 0;
}