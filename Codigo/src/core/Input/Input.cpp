// ==============================================================================
// Archivo: src/core/Input/Input.cpp
// Implementación de Input: tabla de controles de teclado y lectura de la entrada.
// ==============================================================================
#include "core/Input/Input.h"
#include <algorithm>
#include <cmath>
#include <raylib.h>

namespace {
// Tabla de controles por defecto (guía, sección 1). RF-012 la cargaría desde la tabla configuracion.
struct Bind { Act act; int k1, k2; };
const Bind BINDS[] = {
    {Act::Left,    KEY_A,          KEY_LEFT},
    {Act::Right,   KEY_D,          KEY_RIGHT},
    {Act::Up,      KEY_W,          KEY_UP},
    {Act::Down,    KEY_S,          KEY_DOWN},
    {Act::Jump,    KEY_SPACE,      KEY_NULL},
    {Act::Punch,   KEY_J,          KEY_NULL},
    {Act::Kick,    KEY_K,          KEY_NULL},
    {Act::Block,   KEY_L,          KEY_NULL},
    {Act::Pickup,  KEY_E,          KEY_NULL},
    {Act::Bullet,  KEY_LEFT_SHIFT, KEY_RIGHT_SHIFT},
    {Act::Pause,   KEY_ESCAPE,     KEY_P},
    {Act::Confirm, KEY_ENTER,      KEY_SPACE},
    {Act::Back,    KEY_ESCAPE,     KEY_BACKSPACE},
};
}

// Lee el estado de todas las acciones desde el teclado.
// También detecta la carrera (doble toque) y el texto escrito (pantalla de perfil).
void Input::poll() {
    anyPressed_ = false;
    for (const Bind& b : BINDS) {
        size_t i = idx(b.act);
        bool h = IsKeyDown(b.k1) || (b.k2 != KEY_NULL && IsKeyDown(b.k2));
        bool p = IsKeyPressed(b.k1) || (b.k2 != KEY_NULL && IsKeyPressed(b.k2));
        held_[i] = h;
        if (p) { pressed_[i] = true; anyPressed_ = true; }
    }

    // Correr: doble toque A / D (o flechas)
    const double now = GetTime();
    if (IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT))  { if (now - lastTapL_ < 0.28) run_ = true; lastTapL_ = now; }
    if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) { if (now - lastTapR_ < 0.28) run_ = true; lastTapR_ = now; }
    if (!held_[idx(Act::Left)] && !held_[idx(Act::Right)]) run_ = false;

    for (int c = GetCharPressed(); c > 0; c = GetCharPressed())
        if (c < 128) typed_ += static_cast<char>(c);
    for (int k = GetKeyPressed(); k > 0; k = GetKeyPressed()) keys_.push_back(k);
    if (!keys_.empty()) anyPressed_ = true;
}

// Borra los 'recién presionado' después de usarlos en un paso de lógica, para que no se repitan.
void Input::consumePressed() {
    pressed_.fill(false);
    vPressed_.fill(false);
    typed_.clear();
    keys_.clear();
}

// Indica si una tecla concreta se presionó en este fotograma (uso en menús).
bool Input::keyPressed(int key) const {
    return std::find(keys_.begin(), keys_.end(), key) != keys_.end() || IsKeyPressedRepeat(key);
}
