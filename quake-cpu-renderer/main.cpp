#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <iostream>

int main(int argc, char* argv[])
{
	if (!SDL_Init(SDL_INIT_VIDEO))
	{
		std::cout << SDL_GetError();
		return 1;
	}

	std::cout << SDL_VERSION << '\n';
	std::cout << SDL_GetVersion() << '\n';

	SDL_Quit();
	return 0;
}