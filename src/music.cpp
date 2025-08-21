#define MINIAUDIO_IMPLEMENTATION
#include <miniaudio.h>
#include "h/global.h"

bool music_act = false;

ma_engine engine;
ma_sound music;

void mus_play(const char* filename)
{
    if (music_act) {
        ma_sound_uninit(&music);
        music_act = false;
    }
    if (ma_sound_init_from_file(&engine, filename, 0, NULL, NULL, &music) == MA_SUCCESS) 
    {
        ma_sound_start(&music);
        music_act = true;
    }
}

void mus_play_loop(const char* filename)
{
    if (music_act) {
        ma_sound_uninit(&music);
        music_act = false;
    }
    if (ma_sound_init_from_file(&engine, filename, 0x02, NULL, NULL, &music) == MA_SUCCESS)
    {
        ma_sound_is_looping(&music);
        ma_sound_start(&music);
        music_act = true;
    }
}

void mus_menu()
{
    mus_stop();
    int w = losowanie(1, 5);
    std::string filename = std::string("music/home") + std::to_string(w) + ".wav";
    mus_play_loop(filename.c_str());
}

void mus_battle()
{
    mus_stop();
    int w = losowanie(1, 5);
    std::string filename = std::string("music/bat") + std::to_string(w) + ".wav";
    mus_play_loop(filename.c_str());
}

void mus_stop() {
    if (music_act) {
        ma_sound_uninit(&music);
        music_act = false;
    }
}