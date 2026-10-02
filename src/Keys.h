#pragma once

#include <eacp/Graphics/Graphics/Keyboard.h>

#include <cstdint>
#include <string>

// Keys are EACP KeyCode values throughout: GameInput reports them, the
// bindings in Game::GameState store them, and CCore matches on them.

// A binding with no key, left behind when another binding takes its key.
// KeyCode::A is 0, so 0 cannot serve as "none".
constexpr uint16_t unboundKey = eacp::Graphics::KeyCode::Unknown;

// The label the options and loading menus show for a key.
std::string keyName(uint16_t keyCode);
