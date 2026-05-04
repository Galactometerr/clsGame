#include "audio.h"
#include <SDL3_mixer/SDL_mixer.h>
#include <stdexcept>
#include <filesystem>
#include <fstream>
#include <algorithm>

Audio::Audio() {
    // init audio
    if (!SDL_Init(SDL_INIT_AUDIO)) {
        std::string msg{"Audio::Audio() SDL_Init() failed: "};
        throw std::runtime_error(msg + SDL_GetError());
    }

    // open audio device
    SDL_AudioSpec spec{.format = SDL_AUDIO_F32, .channels = 2, .freq = 48000};
    device = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec);
    if (device == 0) {
        SDL_Quit();
        throw std::runtime_error(SDL_GetError());
    }
    if (!MIX_Init()) {
        SDL_CloseAudioDevice(device);
        SDL_Quit();
        throw std::runtime_error(SDL_GetError());
    }
    mixer = MIX_CreateMixerDevice(device, &spec);
    background_music = MIX_CreateTrack(mixer);
}

Audio::~Audio() {
    MIX_DestroyMixer(mixer);
    SDL_CloseAudioDevice(device);
    MIX_Quit();
    SDL_Quit();
}

void Audio::load_sounds(const std::unordered_map<std::string, std::string>& sound_files) {
    for (const auto& [sound_name, filename] : sound_files) {
        auto path = std::filesystem::current_path() / "assets" / filename;
        std::ifstream input(path);
        if (!input) {
            throw std::runtime_error("Could not open: " + path.string());
        }
        MIX_Audio* effect = MIX_LoadAudio(mixer, reinterpret_cast<const char *>(path.u8string().c_str()), true);
        if (!effect) {
            std::string msg{SDL_GetError()};
            throw std::runtime_error(msg + "\nUnable to load sound from: " + path.string());
        }
        sounds[sound_name] = effect;
    }
}

void Audio::play_sounds(const std::string &sound_name, bool loop_forever_in_background) {
    auto sound = sounds.find(sound_name);
    if (sound == sounds.end()) {
        throw std::runtime_error("Could not find sound: " + sound_name);
    }
    if (loop_forever_in_background) {
        SDL_PropertiesID props = SDL_CreateProperties();
        SDL_SetNumberProperty(props, MIX_PROP_PLAY_LOOPS_NUMBER, -1);
        MIX_SetTrackAudio(background_music, sound->second);
        if (!MIX_PlayTrack(background_music, props)) {
            std::string msg{SDL_GetError()};
            throw std::runtime_error(msg + "\nUnable to play sound from: " + sound_name);
        }
    } else {
        if (!MIX_PlayAudio(mixer, sound->second)) {
            std::string msg{SDL_GetError()};
            throw std::runtime_error(msg + "\nUnable to play sound from: " + sound_name);
        }
    }
}

void Audio::play_background(const std::string& sound_name, bool loop) {
    auto sound = sounds.find(sound_name);
    if (sound == sounds.end()) {
        throw std::runtime_error("Could not find sound: " + sound_name);
    }

    SDL_PropertiesID props = SDL_CreateProperties();
    SDL_SetNumberProperty(props, MIX_PROP_PLAY_LOOPS_NUMBER, loop ? -1 : 0);
    MIX_SetTrackAudio(background_music, sound->second);

    if (!MIX_PlayTrack(background_music, props)) {
        std::string msg{SDL_GetError()};
        throw std::runtime_error(msg + "\nUnable to play sound from: " + sound_name);
    }
}

void Audio::stop_background(Sint64 fade_out_frames) {
    if (!MIX_StopTrack(background_music, fade_out_frames)) {
        std::string msg{SDL_GetError()};
        throw std::runtime_error(msg + "\nUnable to stop background track");
    }
}
