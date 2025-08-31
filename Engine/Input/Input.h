#pragma once

#include <SDL.h>
#include <unordered_map>
#include <functional>

/*
TODO: Add more
List of important keys:
-	W A S D = Move
-	E = interact
-	Q = Spell
-	Tab = Inventory
-	F = Potion
-	ESC = Pause
-	SPACE = Jump
*/

class Input
{
public:
	Input(const std::function<void()> on_quit_callback);

	// Call every frame to poll SDL events
	void update();

	// Keyboard queries
	bool is_key_down(SDL_Scancode key) const;		// Pressed this frame
	bool is_key_pressed(SDL_Scancode key) const;	// Currently held down
	bool is_key_released(SDL_Scancode key) const;	// Released this frame

	// Mouse queries
	int get_mouse_X() const;
	int get_mouse_Y() const;
	bool is_mouse_button_down(Uint8 button) const;
	bool is_mouse_button_pressed(Uint8 button) const;
	bool is_mouse_button_released(Uint8 button) const;

private:
	const Uint8* _keyboard_state;
	std::unordered_map<SDL_Scancode, bool> _key_down_UM;
	std::unordered_map<SDL_Scancode, bool> _key_released_UM;

	Uint32 _mouse_state;
	Uint32 _mouse_down;
	Uint32 _mouse_released;
	int _mouse_X, _mouse_Y;

	std::function<void()> _on_quit;

	void reset();
};
