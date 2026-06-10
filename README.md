# uMario_Jakowski
uMario C++/SDL2 Game by Łukasz Jakowski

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

FreeBSD:

    $ pkg install cmake ninja sdl2 sdl2_image sdl2_mixer

macOS (brew):

    $ brew install cmake ninja sdl2 sdl2_image sdl2_mixer

## Building and running

    $ cmake --preset release
    $ cmake --build --preset release
    $ cd build/release && ./uMario

Use the `debug` preset for a debug build.
