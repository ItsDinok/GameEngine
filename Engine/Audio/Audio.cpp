#include "Audio.h"

Audio::Audio()
{
	init();
	load_all_sounds();
}

Audio::~Audio()
{
	// Free memory for sounds and music
	for (auto& [_, sfx] : _sounds)
	{
		Mix_FreeChunk(sfx);
	}
	for (auto& [_, mus] : _music)
	{
		Mix_FreeMusic(mus);
	}

	_sounds.clear();
	_music.clear();
	Mix_CloseAudio();
}

bool Audio::init(int frequency, Uint16 format, int channels, int chunksize)
{
	if (Mix_OpenAudio(frequency, format, channels, chunksize) < 0)
	{
		//SDL_log("Mix_OpenAudio error: %s", Mix_GetError());
		return false;
	}
	return true;
}

void Audio::load_sound(const std::string& id)
{
	std::string path = _AUDIOPATH + id + ".wav";
	Mix_Chunk* chunk = Mix_LoadWAV(path.c_str());
	if (chunk) _sounds[id] = chunk;
	else SDL_Log("Failed to load sound %s: %s", path.c_str(), Mix_GetError());
}

void Audio::load_music(const std::string& id)
{
	std::string path = _AUDIOPATH + id + ".ogg";
	Mix_Music* mus = Mix_LoadMUS(path.c_str());
	if (mus) _music[id] = mus;
	//else SDL_log("Failed to load music %s: %s", path.c_str(), Mix_GetError());
}

void Audio::play_sound(const std::string& id)
{
	if (_sounds.count(id)) Mix_PlayChannel(-1, _sounds[id], 0);
}

void Audio::play_music(const std::string& id)
{
	if (_music.count(id)) Mix_PlayMusic(_music[id], -1);
}

void Audio::stop_music()
{
	Mix_HaltMusic();
}

void Audio::load_all_sounds()
{
	for (auto& [id, is_music] : AUDIO_ASSETS)
	{
		if (is_music) load_music(id);
		else load_sound(id);
	}
}
