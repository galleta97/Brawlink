// ==============================================================================
// Archivo: src/game/Level/Level.h
// Definición de los niveles (plataformas, oleadas, armas, puntaje máximo) y fondos con paralaje.
// ==============================================================================
#pragma once
#include <string>
#include <vector>
#include "game/Enemy/Enemy.h"
#include "game/World/World.h"

// Escenarios: callejón, azotea, dojo y el del jefe Kage.
enum class Theme { Callejon, Azotea, Dojo, Kage };

// Una oleada: qué tipos de enemigo y cuántos de cada uno.
struct WaveDef { std::vector<std::pair<EType, int>> enemies; };

// Definición de un nivel (guía 5.6). Los 4 niveles se definen en código, en makeLevel().
struct LevelDef {
    int id;
    std::string name;
    Theme theme;
    float width;
    std::vector<Plat> plats;
    std::vector<WaveDef> waves;
    std::vector<Pickup> pickups;
    long long maxScore;     // nivel.puntaje_max_teorico (RNF-001)
    float minSeconds;       // duración mínima posible
    WeaponKind unlocks;
};

LevelDef makeLevel(int id);
constexpr int LEVEL_COUNT = 4;   // 1 callejón · 2 azotea · 3 dojo · 4 jefe Kage
std::string levelName(int id);

// Fondo con paralaje por tema
class Backdrop {
public:
    void build(Theme t, float worldW);
    void drawFar(float camX, float time) const;       // espacio de pantalla
    void drawWorld(const std::vector<Plat>& plats, float camX) const;   // dentro de la cámara
private:
    struct Block { float x, w, h; Color c; bool sign; };
    Theme theme_ = Theme::Azotea;
    float worldW_ = 2560;
    std::vector<Block> far_, mid_;
};
