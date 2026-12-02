# uMario_Jakowski
uMario C++ Game by Łukasz Jakowski, originally written with SDL2 and ported to
[EACP](https://github.com/eyalamirmusic/eacp) (window, input, graphics) and
[MakeASound](https://github.com/eyalamirmusic/MakeASound) (audio)

Author: Łukasz Jakowski

WWW: http://lukaszjakowski.pl
Email: jakowskidev@gmail.com

EXE and DLL - Download: http://lukaszjakowski.pl/DL/uMario.zip

YouTube video: https://www.youtube.com/watch?v=jya5He7KFsE


It is my first game made in C++.

Visual Studio 2012
SDL Tutorials which I have used:
http://lazyfoo.net/tutorials/SDL/index.php


My Google Play account: https://play.google.com/store/apps/dev?id=4635849298843013993


## Build Pre-requisites

CMake (3.31 or newer), Ninja and a C++20 compiler (on macOS, Xcode). Every
library (EACP, MakeASound and their dependencies) is fetched by CPM at configure
time; nothing else needs installing.

macOS (brew):

    $ brew install cmake ninja

## Building and running

    $ cmake --preset release
    $ cmake --build --preset release
    $ cd build/release && ./uMario

Use the `debug` preset for a debug build.
