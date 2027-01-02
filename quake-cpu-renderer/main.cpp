#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <utility>

bool isQuitEvent(const SDL_Event& event)
{
	return (event.type == SDL_EVENT_QUIT || (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE));
}

// drawing a line between two points
void drawLine(std::vector<uint32_t>& pixels, int startingX, int startingY, int endX, int endY, const int kRenderWidth)
{
	if (std::abs(endX - startingX) > std::abs(endY - startingY))
	{
		if (startingX > endX)
		{
			std::swap(startingX, endX);
			std::swap(startingY, endY);
		}
		
		double slope = (static_cast<double>(endY) - static_cast<double>(startingY)) / (static_cast<double>(endX) - static_cast<double>(startingX));

		double row = startingY;
		for (int i{ startingX }; i <= endX; i++)
		{
			pixels[(static_cast<int>(row) * kRenderWidth) + i] = 0x00FFFFFF;
			row += slope;
		}
	}
	else
	{
		if (startingY > endY)
		{
			std::swap(startingX, endX);
			std::swap(startingY, endY);
		}

		double slope = (static_cast<double>(endX) - static_cast<double>(startingX)) / (static_cast<double>(endY) - static_cast<double>(startingY));

		double column = startingX;
		for (int i{ startingY }; i <= endY; i++)
		{
			pixels[(i * kRenderWidth) + static_cast<int>(column)] = 0x00FFFFFF;
			column += slope;
		}
	}
}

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
	const int kWindowHeight{ 960 };
	const int kWindowWidth{ 1280 };

	SDL_Window* window{ SDL_CreateWindow("quake-cpu-renderer", kWindowWidth, kWindowHeight, SDL_WINDOW_RESIZABLE) };
	if (window == nullptr)
	{
		std::cout << SDL_GetError() << '\n';
		SDL_Quit();
		return 1;
	}

	SDL_Renderer* renderer{ SDL_CreateRenderer(window, nullptr) };
	if (renderer == nullptr)
	{
		std::cout << SDL_GetError() << '\n';
		SDL_DestroyWindow(window);
		SDL_Quit();
		return 1;
	}

	SDL_Texture* texture{ SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_STREAMING, kRenderWidth, kRenderHeight) };
	if (texture == nullptr)
	{
		std::cout << SDL_GetError() << '\n';
		SDL_DestroyRenderer(renderer);
		SDL_DestroyWindow(window);
		SDL_Quit();
		return 1;
	}

	SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);

	std::vector<uint32_t> pixels(kRenderWidth * kRenderHeight, 0x00000000);
	double shift{};
	const int kStepsPerSecond{ 30 };
	uint64_t lastUpdated{ SDL_GetTicksNS() };
	int frameAccumulator{};
	double secondsAccumulator{};
	int fps{};

	SDL_Event event{};
	bool running{ true };

	while (running)
	{
		while (SDL_PollEvent(&event)) {
			if (isQuitEvent(event))
				running = false;
			// TODO: create HandleEvent() and have it here in the else branch
		}

		uint64_t curTime{ SDL_GetTicksNS() };
		double deltaTimeSeconds{ (curTime - lastUpdated) / 1'000'000'000.0 };
		shift += deltaTimeSeconds * kStepsPerSecond;
		
		// animating the gradient to slide left and then reset at maximum blueness
		for (int i{ 0 }; i < pixels.size(); i++)
		{
			int x{ i % kRenderWidth };
			//int y{ i / kRenderWidth }; -- UNUSED

			pixels[i] = (((x * 255) / (kRenderWidth - 1)) + static_cast<int>(shift));
			pixels[i] %= 256;
		}

		drawLine(pixels, 0, kRenderHeight - 1, kRenderWidth / 2, 0, kRenderWidth);
		drawLine(pixels, kRenderWidth - 1, kRenderHeight - 1, kRenderWidth / 2, 0, kRenderWidth);
		drawLine(pixels, 0, kRenderHeight - 1, kRenderWidth - 1, kRenderHeight - 1, kRenderWidth);

		frameAccumulator++;
		secondsAccumulator += deltaTimeSeconds;
		
		if (secondsAccumulator >= 0.5)
		{
			fps = frameAccumulator / secondsAccumulator;

			secondsAccumulator = 0;
			frameAccumulator = 0;
		}

		lastUpdated = curTime;

		// the literal 4 in UpdateTexture is part of the pitch argument, which is how many bytes there are in a row.
		// my pixel representation has 4 bytes per pixel so for the full row it's 4 * width
		SDL_UpdateTexture(texture, nullptr, pixels.data(), 4 * kRenderWidth);
		SDL_RenderTexture(renderer, texture, nullptr, nullptr);
		SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
		SDL_RenderDebugTextFormat(renderer, 0, 0, "FPS: %d", fps);
		SDL_RenderPresent(renderer);
	}

	SDL_DestroyTexture(texture);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);

	SDL_Quit();
	return 0;
}