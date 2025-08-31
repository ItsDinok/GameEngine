#pragma once

#include <SDL_mixer.h>
#include <SDL.h>
#include <string>
#include <unordered_map>
#include "Util/AudioAssets.h"

class Audio
{
public:
	Audio();
	~Audio();

	bool init(int frequency = 44100, Uint16 format = MIX_DEFAULT_FORMAT,
			int channels = 2, int chunksize = 2048);
	void shutdown();

	void load_sound(const std::string& id);
	void load_music(const std::string& id);
	void play_sound(const std::string& id);
	void play_music(const std::string& id);
	void stop_music();

private:
	void load_all_sounds();

	std::unordered_map<std::string, Mix_Chunk*> _sounds;
	std::unordered_map<std::string, Mix_Music*> _music;
	const std::string _AUDIOPATH = "../Assets/Audio/";
};
