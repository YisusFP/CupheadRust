#include "audio.h"
void audio_play_sfx_unlocked(AudioEngine*,const SoundClip*,float,bool){}SoundClip load_wav(const char*){return {};}void free_wav(SoundClip*){}void music_open_stream(AudioEngine*,const char*,float){}
void audio_lock(AudioEngine*){}void audio_unlock(AudioEngine*){}void audio_stop_clip(AudioEngine*,const SoundClip*){}void audio_stop_sfx(AudioEngine*){}
void audio_set_shoot_loop_unlocked(AudioEngine*,const SoundClip*,bool,float){}void music_close(AudioEngine*){}
