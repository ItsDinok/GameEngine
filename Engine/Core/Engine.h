#pragma once

#include <SDL.h>
#include "Scene.h"
#include "../Graphics/Graphics.h"
#include "../Input/Input.h"
#include "../Audio/Audio.h"

class Engine
{
public:
	Engine();
	~Engine();

	void init();		// Initialise SDL, subsystems, etc
	void run();			// Main game loop
	void shutdown();	// cleanup

private:
	// Attributes
	bool _running;

	// Objects
	Scene* _current_scene;
	Graphics* _graphics;
	Input*	_input;
	Audio*	_audio;

	// Methods
	void poll_keys_pressed(std::vector<std::string>& pressed);	
	std::string DEBUG_show_keys_pressed(std::vector<std::string>& pressed);
};
