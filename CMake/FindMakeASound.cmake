include(CPM)

# Fetched after eacp (see the root CMakeLists.txt), which brings Miro and
# ea_data_structures along. CPM keys on the package name, so MakeASound finds all
# three already populated and reuses them rather than adding a second copy under
# a different tag.
#
# The game needs the device library (audio output) and MSampler (sample playback)
# with its Ogg Vorbis loader (the sounds are .ogg), and nothing else: no plugin
# core, hosting, validator, apps, examples or tests, and no MIDI.
#
# Configure with -D CPM_MakeASound_SOURCE=<path> to build a local checkout
# instead of this one.
CPMAddPackage(
        NAME MakeASound
        GITHUB_REPOSITORY eyalamirmusic/MakeASound
        GIT_TAG develop
        OPTIONS
        "MAKEASOUND_BUILD_ALL OFF"
        "MAKEASOUND_BUILD_APPS OFF"
        "MAKEASOUND_BUILD_TESTS OFF"
        "MAKEASOUND_BUILD_EXAMPLES OFF"
        "MAKEASOUND_BUILD_PLUGIN OFF"
        "MAKEASOUND_BUILD_HOSTING OFF"
        "MAKEASOUND_BUILD_VALIDATOR OFF"
        "MAKEASOUND_BUILD_STRESSOR OFF"
        "MAKEASOUND_BUILD_AAX OFF"
        "MAKEASOUND_BUILD_CLAP OFF"
        "MAKEASOUND_INSTALL_PLUGINS OFF"
        "MAKEASOUND_BUILD_DEVICES ON"
        "MAKEASOUND_BUILD_MSAMPLER ON"
        "MAKEASOUND_BUILD_OGG_VORBIS ON"
        "MAKEASOUND_MIDI_BACKEND Null")
