#include "audio.h"
#include "raylib.h"

static Music musica = {0};
static Sound somPulo = {0};
static bool audioInicializado = false;
static bool musicaTocando = false;

bool InicializarAudio(void)
{
    if (audioInicializado)
    {
        return true;
    }

    InitAudioDevice();
    if (!IsAudioDeviceReady())
    {
        TraceLog(LOG_ERROR, "Nao foi possivel inicializar o dispositivo de audio.");
        return false;
    }
    audioInicializado = true;

    musica = LoadMusicStream("assets/music/time_for_adventure.mp3");
    somPulo = LoadSound("assets/sounds/jump.wav");

    if (!IsMusicValid(musica) || !IsSoundValid(somPulo))
    {
        if (!IsMusicValid(musica))
            TraceLog(LOG_ERROR, "Falha ao carregar assets/music/time_for_adventure.mp3");
        if (!IsSoundValid(somPulo))
            TraceLog(LOG_ERROR, "Falha ao carregar assets/sounds/jump.wav");
        EncerrarAudio();
        return false;
    }

    musica.looping = true;
    SetMusicVolume(musica, 0.08f);
    SetSoundVolume(somPulo, 0.10f);
    return true;
}

void IniciarMusica(void)
{
    if (!audioInicializado) return;
    StopMusicStream(musica);
    PlayMusicStream(musica);
    musicaTocando = true;
}

void PararMusica(void)
{
    if (!audioInicializado) return;
    StopMusicStream(musica);
    musicaTocando = false;
}

void AtualizarAudio(void)
{
    if (audioInicializado && musicaTocando)
    {
        UpdateMusicStream(musica);
    }
}

void TocarSomPulo(void)
{
    if (audioInicializado)
    {
        PlaySound(somPulo);
    }
}

void EncerrarAudio(void)
{
    if (!audioInicializado)
    {
        return;
    }

    if (IsSoundValid(somPulo))
    {
        UnloadSound(somPulo);
    }
    if (IsMusicValid(musica))
    {
        UnloadMusicStream(musica);
    }

    musicaTocando = false;
    somPulo = (Sound){0};
    musica = (Music){0};
    CloseAudioDevice();
    audioInicializado = false;
}
