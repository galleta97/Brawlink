// ==============================================================================
// Archivo: src/game/MatchValidator/MatchValidator.h
// Validación anti-trampa (RNF-001): comprueba que el puntaje y el tiempo de una
// partida sean posibles antes de guardarla en el ranking.
// ==============================================================================
#pragma once
// RNF-001: antes de guardar, la partida debe ser posible.
// Si falla, se marca como sospechosa y no entra al ranking.
struct MatchValidator {
    static bool valid(long long score, float seconds, long long maxTheoretical, float minSeconds) {
        return score >= 0 && score <= maxTheoretical && seconds >= minSeconds;
    }
};
