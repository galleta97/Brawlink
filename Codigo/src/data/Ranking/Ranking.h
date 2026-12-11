// ==============================================================================
// Archivo: src/data/Ranking/Ranking.h
// Ranking local de partidas ganadas (global y semanal).
// ==============================================================================
#pragma once
#include <ctime>
#include <string>
#include <vector>

// Ranking local (RF-010). Solo entran victorias válidas de perfiles registrados (como vw_ranking).
// Se guarda en ranking.txt (formato jugador|nivel|combo|segundos|puntaje|fecha).
// Una partida del ranking: jugador, nivel, combo máximo, duración, puntaje y fecha.
struct RankEntry {
    std::string player;
    int level = 1, comboMax = 0, seconds = 0;
    long long score = 0;
    std::time_t when = 0;
};

// Lista de partidas; top() devuelve las mejores, de siempre o solo de esta semana.
class Ranking {
public:
    void load();
    void add(const RankEntry& e);
    std::vector<RankEntry> top(size_t n, bool weekly) const;   // semanal: desde el lunes de esta semana
private:
    void save() const;
    std::vector<RankEntry> entries_;
};
