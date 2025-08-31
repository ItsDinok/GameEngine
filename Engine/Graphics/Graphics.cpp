#include "Graphics.h"

Graphics::Graphics(int width, int height)
{
	// TODO: Bundle font with game
	const std::string FONTPATH = 
"C:\\Users\\markd\\AppData\\Local\\Microsoft\\Windows\\Fonts\\BlexMonoNerdFont-Regular.ttf";

	SDL_Init(SDL_INIT_VIDEO);
	TTF_Init();

	_window = SDL_CreateWindow(
		"Game",
		SDL_WINDOWPOS_CENTERED,
		SDL_WINDOWPOS_CENTERED,
		width, height,
		SDL_WINDOW_SHOWN
	);

	_renderer = SDL_CreateRenderer(_window, -1, SDL_RENDERER_ACCELERATED);
	_font = TTF_OpenFont(FONTPATH.c_str(), 24);
	if (!_font)
	{
		std::cerr << "Failed to load font: " << TTF_GetError() << std::endl;
	}
}

Graphics::~Graphics()
{
	SDL_DestroyRenderer(_renderer);
	SDL_DestroyWindow(_window);
	SDL_Quit();
}

void Graphics::begin_frame()
{
	SDL_SetRenderDrawColor(_renderer, 0, 0, 0, 255);
	SDL_RenderClear(_renderer);
}

void Graphics::end_frame()
{
	SDL_RenderPresent(_renderer);
}

void Graphics::draw_text(const std::string& message, int x, int y) 
{
	SDL_Color white = {255, 255, 255, 255};

	SDL_Surface* surface = TTF_RenderText_Solid(_font, message.c_str(), white);
	if (!surface)
	{
		SDL_Log("TTF_RenderText_Solid error: %s", TTF_GetError());
		return;
	}

	SDL_Texture* texture = SDL_CreateTextureFromSurface(_renderer, surface);
	SDL_FreeSurface(surface);

	if (!texture) {
		SDL_Log("SDL_CreateTextureFromSurface error: %s", SDL_GetError());
		return;
    }

	SDL_Rect dstRect = { x, y, 0, 0};
	SDL_QueryTexture(texture, NULL, NULL, &dstRect.w, &dstRect.h);
	
	SDL_RenderCopy(_renderer, texture, NULL, &dstRect);

	SDL_DestroyTexture(texture);
}
