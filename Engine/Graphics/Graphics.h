#pragma once
#include <SDL.h>
#include <SDL_ttf.h>
#include <string>
#include <iostream>
#include <unordered_map>

class Graphics
{
public:
	Graphics(int width, int height);
	~Graphics();

	void begin_frame();
	void end_frame();

	void draw_text(
		const std::string& message, int x, int y);

	SDL_Renderer* get_SDL_renderer()
	{
		return _renderer;
	}

private:
	SDL_Window* _window;
	SDL_Renderer* _renderer;
	TTF_Font* _font;

	std::unordered_map<std::string, SDL_Texture*> _text_cache;
};
