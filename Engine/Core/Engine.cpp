#include "Engine.h"

Engine::Engine()
{
	_input = new Input([this]() { _running = false; });
	_current_scene = new Scene();
	_graphics = new Graphics(500, 500);
	_audio = new Audio();
}

Engine::~Engine()
{
	delete _input;
	//delete _current_scene;
	delete _graphics;
	delete _input;
}

void Engine::run()
{
	_running = true;
	while (_running)
	{
		// Get input events
		_input->update();

		// Check which keys are being pressed
		// NOTE: Check the Input.h file for the list of important keys
		std::vector<std::string> pressed;
		poll_keys_pressed(pressed);	
		std::string debug_string = DEBUG_show_keys_pressed(pressed);

		_graphics->begin_frame();
		if (debug_string.size() > 0) _graphics->draw_text(debug_string, 100, 100);

		//_scene->draw(graphics);
		_graphics->end_frame();

		SDL_Delay(1); // Minimal sleep to avoid fucking CPU
	}
}

// Only the important keys needs to be considered
void Engine::poll_keys_pressed(std::vector<std::string>& pressed)
{
	// TODO: find a more elegant method for this
	if (_input->is_key_pressed(SDL_SCANCODE_W)) pressed.push_back("W");
	if (_input->is_key_pressed(SDL_SCANCODE_A)) pressed.push_back("A");
	if (_input->is_key_pressed(SDL_SCANCODE_S)) pressed.push_back("S");
	if (_input->is_key_pressed(SDL_SCANCODE_D)) pressed.push_back("D");
	if (_input->is_key_pressed(SDL_SCANCODE_E)) pressed.push_back("E");
	if (_input->is_key_pressed(SDL_SCANCODE_Q)) pressed.push_back("Q");
	if (_input->is_key_pressed(SDL_SCANCODE_F)) pressed.push_back("F");
	if (_input->is_key_pressed(SDL_SCANCODE_TAB)) pressed.push_back("TAB");
	if (_input->is_key_pressed(SDL_SCANCODE_ESCAPE)) pressed.push_back("ESC");
	if (_input->is_key_pressed(SDL_SCANCODE_SPACE)) 
	{
		pressed.push_back("SPACE");
		_audio->play_sound("jump");
	}
}

std::string Engine::DEBUG_show_keys_pressed(std::vector<std::string>& pressed)
{
	std::string to_return;
	for (size_t i = 0; i < pressed.size(); ++i)
	{
		to_return += pressed[i];
	}
	return to_return;
}
