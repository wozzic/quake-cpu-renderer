#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <iostream>

int main(int argc, char* argv[])
{
	if (!SDL_Init(SDL_INIT_VIDEO))
	{
		std::cout << SDL_GetError() << '\n';
		return 1;
	}

	std::cout << SDL_VERSION << '\n';
	std::cout << SDL_GetVersion() << '\n';

	const int kRenderHeight{ 480 };
	const int kRenderWidth{ 640 };

	SDL_Window* window{ SDL_CreateWindow("quake-cpu-renderer", kRenderWidth, kRenderHeight, 0) };

	if (window == nullptr)
	{
		std::cout << SDL_GetError() << '\n';
		SDL_Quit();
		return 1;
	}

	// begin event-polling loop
	bool running{ true };
	SDL_Event event{};

	while (running)
	{
		// inner loop to manage inputs/events from the user until the queue is exhausted
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT || (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE))
				running = false;
		}
	}

	SDL_DestroyWindow(window);

	SDL_Quit();
	return 0;
}