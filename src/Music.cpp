#include "Music.h"
#include "Core.h"
#include <MakeASound/MSampler/MSampler.h>
#include <MakeASound/MSampler/Player.h>
#include <ResEmbed/ResEmbed.h>

#include <cstdio>
#include <string>

namespace MS = MakeASound;
namespace MSampler = MakeASound::MSampler;

namespace
{
// What the old SDL_mixer setup opened at; the device is asked for it, and the
// Player prepares the mixer for whatever rate the device ends up running.
constexpr int preferredSampleRate = 44100;

// SDL_mixer's full volume, which the game's 0..100 volume is a fraction of.
constexpr float sdlMaxVolume = 128.f;

float toGain(int volume)
{
    return (float) volume / sdlMaxVolume;
}

MSampler::SamplePtr loadSample(const std::string& fileName)
{
    auto res = ResEmbed::get(fileName + ".ogg", "Sounds");
    auto sample = MSampler::loadOggVorbis(res.data(), (std::size_t) res.getSize());

    if (sample == nullptr)
    {
        std::fprintf(stderr, "Music: could not load %s.ogg\n", fileName.c_str());
    }

    return sample;
}

MSampler::MixerOptions mixerOptions()
{
    auto options = MSampler::MixerOptions {};

    // SDL_mixer's 8 channels, and like Mix_PlayChannel(-1) a sound played with
    // all of them busy is dropped rather than cutting one off.
    options.numSoundVoices = 8;
    options.stealing = MSampler::VoiceStealing::None;
    return options;
}

MS::Error startPlayer(MSampler::Player& player)
{
#ifdef __EMSCRIPTEN__
    // Workaround for MakeASound on the web: miniaudio's Web Audio backend describes
    // its one output device with 0 channels (meaning "any count"), which MakeASound
    // reads as a device with no outputs, so start() answers NO_DEVICES_FOUND. Ask
    // for that device in stereo explicitly. Remove once MakeASound counts it.
    auto& devices = player.getDevices();
    auto device = devices.getDefaultOutputDevice();

    if (device.outputChannels == 0)
    {
        device.outputChannels = 2;

        auto config = devices.getDefaultOutputConfig();
        config.output = MS::StreamParameters(device, false);
        config.sampleRate = preferredSampleRate;
        return player.start(config);
    }
#endif

    return player.start(preferredSampleRate);
}
} // namespace

struct Music::Impl
{
    Impl()
    {
        // ----- Order must match the eMusic enum (skipping mNOTHING)
        static const char* const musicFiles[] = {"overworld",
                                                 "overworld-fast",
                                                 "underground",
                                                 "underground-fast",
                                                 "underwater",
                                                 "underwater-fast",
                                                 "castle",
                                                 "castle-fast",
                                                 "lowtime",
                                                 "starmusic",
                                                 "starmusic-fast",
                                                 "scorering"};

        for (const char* fileName: musicFiles)
        {
            music.add(loadSample(fileName));
        }

        // ----- Order must match the eChunk enum ("shrink" doubles as cPIPE)
        static const char* const chunkFiles[] = {
            "coin",        "blockbreak",     "blockhit",    "boom",         "bowserfall",
            "bridgebreak", "bulletbill",     "death",       "fire",         "fireball",
            "gameover",    "intermission",   "jump",        "jumpbig",      "levelend",
            "lowtime",     "mushroomappear", "mushroomeat", "oneup",        "pause",
            "shrink",      "rainboom",       "shot",        "shrink",       "stomp",
            "swim",        "vine",           "castleend",   "princessmusic"};

        for (const char* fileName: chunkFiles)
        {
            chunk.add(loadSample(fileName));
        }

        // A failure leaves the game running, silently.
        auto error = startPlayer(player);

        if (error != MS::Error::NoError)
        {
            std::fprintf(stderr,
                         "Music: could not open the audio device: %s\n",
                         MS::getErrorMessage(error).c_str());
        }
    }

    const MSampler::SamplePtr& getMusic(eMusic musicID) const
    {
        return music[(int) musicID - 1];
    }

    MSampler::Mixer& mixer() { return player.getMixer(); }

    MS::Vector<MSampler::SamplePtr> music;
    MS::Vector<MSampler::SamplePtr> chunk;

    // Last, so it is destroyed first: its stream stops before the samples go
    // (they are message-thread pointers the mixer shares, so the order is safe
    // either way).
    MSampler::Player player {mixerOptions()};
};

Music::Music()
    : impl(std::make_unique<Impl>())
{
    setVolume(100);
}

Music::~Music() = default;

void Music::changeMusic(bool musicByLevel, bool forceChange)
{
    eMusic eNew = currentMusic;

    if (musicByLevel)
    {
        if (CCore::getMap().getInEvent() && CCore::getMap().getEvent().inEvent)
        {
            eNew = eMusic::mNOTHING;
            playChunk(eChunk::cINTERMISSION);
        }
        else
        {
            switch (CCore::getMap().getLevelType())
            {
                case 0:
                case 4:
                    eNew = CCore::getMap().getMapTime() > 90 ? eMusic::mOVERWORLD
                                                             : eMusic::mOVERWORLDFAST;
                    break;
                case 1:
                    eNew = CCore::getMap().getMapTime() > 90 ? eMusic::mUNDERWORLD
                                                             : eMusic::mUNDERWORLDFAST;
                    break;
                case 2:
                    eNew = CCore::getMap().getMapTime() > 90 ? eMusic::mUNDERWATER
                                                             : eMusic::mUNDERWATERFAST;
                    break;
                case 3:
                    eNew = CCore::getMap().getMapTime() > 90 ? eMusic::mCASTLE
                                                             : eMusic::mCASTLEFAST;
                    break;
                case 100:
                    eNew = eMusic::mNOTHING;
                    playChunk(eChunk::cINTERMISSION);
                    CCore::getMap().setLevelType(0);
                    break;
                default:
                    eNew = eMusic::mNOTHING;
                    break;
            }
        }
    }

    if (currentMusic != eNew || forceChange)
    {
        stopMusic();
        currentMusic = eNew;
        playMusic();
    }
}

void Music::playMusic()
{
    if (currentMusic != eMusic::mNOTHING)
    {
        impl->mixer().playMusic(impl->getMusic(currentMusic), true);
        musicStopped = false;
    }
    else
    {
        stopMusic();
    }
}

void Music::playMusic(eMusic musicID)
{
    if (musicID != eMusic::mNOTHING)
    {
        impl->mixer().playMusic(impl->getMusic(musicID), true);
        musicStopped = false;
        currentMusic = musicID;
    }
    else
    {
        stopMusic();
        currentMusic = eMusic::mNOTHING;
    }
}

void Music::stopMusic()
{
    if (!musicStopped)
    {
        impl->mixer().stopMusic();
        musicStopped = true;
    }
}

void Music::pauseMusic()
{
    if (impl->mixer().isMusicPaused())
    {
        impl->mixer().resumeMusic();
        musicStopped = false;
    }
    else
    {
        impl->mixer().pauseMusic();
        musicStopped = true;
    }
}

void Music::playChunk(eChunk chunkID)
{
    impl->mixer().play(impl->chunk[(int) chunkID], toGain(volume));
}

int Music::getVolume()
{
    return volume;
}

void Music::setVolume(int volumeToUse)
{
    volume = volumeToUse;
    impl->mixer().setMusicVolume(toGain(volumeToUse));
}
