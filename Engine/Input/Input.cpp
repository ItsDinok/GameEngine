#include "Input.h"

Input::Input(const std::function<void()> on_quit_callback)
{
	_on_quit = on_quit_callback;
	_keyboard_state = SDL_GetKeyboardState(nullptr);
}

// This polls the events and checks what is occurring
void Input::update()
{
	// Reset local states
	reset();

	// Get current snapshot of each frame
	_mouse_state = SDL_GetMouseState(&_mouse_X, &_mouse_Y);

	// Process events for frame-specific down/released
	SDL_Event e;
	while(SDL_PollEvent(&e))
	{
		switch(e.type)
		{
			case SDL_QUIT:
				_on_quit();
				break;

			case SDL_KEYDOWN:
				_key_down_UM[e.key.keysym.scancode] = true;
				_key_released_UM[e.key.keysym.scancode] = false;
				break;

			case SDL_KEYUP:
				_key_released_UM[e.key.keysym.scancode] = true;
				_key_down_UM[e.key.keysym.scancode] = false;
				break;

			case SDL_MOUSEBUTTONDOWN:
				_mouse_down |= SDL_BUTTON(e.button.button);
				_mouse_released &= ~SDL_BUTTON(e.button.button);
				break;

			case SDL_MOUSEBUTTONUP:
				_mouse_released |= SDL_BUTTON(e.button.button);
				_mouse_down &= ~SDL_BUTTON(e.button.button);
				break;

			case SDL_MOUSEMOTION:
				_mouse_X = e.motion.x;
				_mouse_Y = e.motion.y;
		}
	}
}

bool Input::is_key_down(SDL_Scancode key) const
{
	auto it = _key_down_UM.find(key);
	return it != _key_down_UM.end() && it->second;
}

bool Input::is_key_pressed(SDL_Scancode key) const
{
	// SDL provides current snapshot of keyboard state
	return _keyboard_state[key];
}

bool Input::is_key_released(SDL_Scancode key) const
{
	auto it = _key_released_UM.find(key);
	return it != _key_released_UM.end() && it->second;
}

int Input::get_mouse_X() const
{
	return _mouse_X;
}

int Input::get_mouse_Y() const
{
	return _mouse_Y;
}

bool Input::is_mouse_button_down(Uint8 button) const
{
	return (_mouse_down & SDL_BUTTON(button)) != 0;
}

bool Input::is_mouse_button_pressed(Uint8 button) const
{
	return (_mouse_state & SDL_BUTTON(button)) != 0;
}

bool Input::is_mouse_button_released(Uint8 button) const
{
	return (_mouse_released & SDL_BUTTON(button)) != 0;
}

void Input::reset()
{
	_key_down_UM.clear();
	_key_released_UM.clear();
	_mouse_down = 0;
	_mouse_released = 0;
}
