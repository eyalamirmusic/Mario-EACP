#pragma once

// Vector2 is now an alias for Point<int>; the type lives in Point.h. This shim
// keeps existing #include "Vector2.h" lines working.
#include "Point.h"
