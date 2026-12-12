// ==============================================================================
// Archivo: src/data/Storage/Storage.cpp
// Base de datos del juego: SQLite 3 en %APPDATA%\Brawlink\brawlink.db.
// Tablas: perfil, nivel y partida, más la vista vw_ranking.
// Todas las consultas son parametrizadas (sqlite3_bind_*), nunca se arma SQL con texto.
// Si existen perfiles.txt y ranking.txt de la versión anterior, se migran una sola vez.
// ==============================================================================
#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <raylib.h>     // TraceLog: avisos en consola
#include <sqlite3.h>    // API en C de SQLite (la descarga CMake)
#include "data/Profiles/Profiles.h"
#include "data/Ranking/Ranking.h"

namespace fs = std::filesystem;

// Devuelve la carpeta de datos (%APPDATA%\Brawlink en Windows) y la crea si no existe.
std::string dataDir() {
    fs::path dir;
    if (const char* app = std::getenv("APPDATA")) dir = fs::path(app) / "Brawlink";
    else dir = fs::path("data");
    std::error_code ec;
    fs::create_directories(dir, ec);
    return dir.string();
}

namespace {

// Esquema de la base de datos. Se ejecuta al abrir el juego; IF NOT EXISTS evita duplicar.
const char* SCHEMA = R"SQL(
PRAGMA foreign_keys = ON;

CREATE TABLE IF NOT EXISTS nivel (
    id_nivel      INTEGER PRIMARY KEY,
    nombre        TEXT    NOT NULL,
    puntaje_max   INTEGER NOT NULL,
    segundos_min  INTEGER NOT NULL
);

CREATE TABLE IF NOT EXISTS perfil (
    id_perfil  INTEGER PRIMARY KEY AUTOINCREMENT,
    nombre     TEXT    NOT NULL UNIQUE,
    nivel_max  INTEGER NOT NULL DEFAULT 1 REFERENCES nivel(id_nivel),
    creado     TEXT    NOT NULL DEFAULT (datetime('now', 'localtime'))
);

CREATE TABLE IF NOT EXISTS partida (
    id_partida  INTEGER PRIMARY KEY AUTOINCREMENT,
    id_perfil   INTEGER NOT NULL REFERENCES perfil(id_perfil) ON DELETE CASCADE,
    id_nivel    INTEGER NOT NULL REFERENCES nivel(id_nivel),
    combo_max   INTEGER NOT NULL,
    segundos    INTEGER NOT NULL,
    puntaje     INTEGER NOT NULL,
    fecha       INTEGER NOT NULL
);

CREATE INDEX IF NOT EXISTS idx_partida_ranking ON partida(id_nivel, puntaje DESC);

INSERT OR IGNORE INTO nivel VALUES
    (1, 'El callejón', 60000, 20),
    (2, 'La azotea', 110000, 25),
    (3, 'El dojo', 150000, 30),
    (4, 'Jefe final Kage', 300000, 35);

CREATE VIEW IF NOT EXISTS vw_ranking AS
    SELECT p.nombre AS jugador, n.nombre AS nivel, pa.puntaje, pa.combo_max, pa.segundos,
           datetime(pa.fecha, 'unixepoch', 'localtime') AS fecha
    FROM partida pa
    JOIN perfil p ON p.id_perfil = pa.id_perfil
    JOIN nivel  n ON n.id_nivel  = pa.id_nivel
    ORDER BY pa.id_nivel DESC, pa.puntaje DESC;
)SQL";

// Consulta preparada: se libera sola al salir del bloque.
struct Stmt {
    sqlite3_stmt* s = nullptr;
    Stmt(sqlite3* h, const char* sql) {
        if (h && sqlite3_prepare_v2(h, sql, -1, &s, nullptr) != SQLITE_OK)
            TraceLog(LOG_WARNING, "BRAWLINK BD: %s", sqlite3_errmsg(h));
    }
    ~Stmt() { sqlite3_finalize(s); }
    bool ok() const { return s != nullptr; }
    Stmt& text(int i, const std::string& v) { sqlite3_bind_text(s, i, v.c_str(), -1, SQLITE_TRANSIENT); return *this; }
    Stmt& integer(int i, long long v) { sqlite3_bind_int64(s, i, v); return *this; }
    bool row() { return sqlite3_step(s) == SQLITE_ROW; }                 // avanza a la siguiente fila
    bool run() { int r = sqlite3_step(s); return r == SQLITE_DONE || r == SQLITE_ROW; }
    std::string col(int i) const { auto* t = sqlite3_column_text(s, i); return t ? reinterpret_cast<const char*>(t) : ""; }
    long long num(int i) const { return sqlite3_column_int64(s, i); }
};

// Inserta un perfil o actualiza su nivel máximo (UPSERT).
void upsertProfile(sqlite3* h, const std::string& name, int level, bool keepMax) {
    Stmt st(h, keepMax
        ? "INSERT INTO perfil(nombre, nivel_max) VALUES(?1, ?2) "
          "ON CONFLICT(nombre) DO UPDATE SET nivel_max = MAX(nivel_max, excluded.nivel_max)"
        : "INSERT INTO perfil(nombre, nivel_max) VALUES(?1, ?2) "
          "ON CONFLICT(nombre) DO UPDATE SET nivel_max = excluded.nivel_max");
    if (st.ok()) st.text(1, name).integer(2, std::clamp(level, 1, 4)).run();
}

// Inserta una partida; el perfil se busca por nombre (si no existe, se crea).
void insertMatch(sqlite3* h, const RankEntry& e) {
    upsertProfile(h, e.player, 1, true);
    Stmt st(h, "INSERT INTO partida(id_perfil, id_nivel, combo_max, segundos, puntaje, fecha) "
               "SELECT id_perfil, ?2, ?3, ?4, ?5, ?6 FROM perfil WHERE nombre = ?1");
    if (st.ok())
        st.text(1, e.player).integer(2, std::clamp(e.level, 1, 4)).integer(3, e.comboMax)
          .integer(4, e.seconds).integer(5, e.score).integer(6, static_cast<long long>(e.when)).run();
}

// Lee una línea del ranking.txt de la versión anterior: jugador|nivel|combo|segundos|puntaje|fecha
bool parseRankLine(const std::string& line, RankEntry& e) {
    std::stringstream ss(line);
    std::string f;
    if (!std::getline(ss, e.player, '|') || e.player.empty()) return false;
    long long v[5];
    for (long long& x : v) {
        if (!std::getline(ss, f, '|')) return false;
        x = std::atoll(f.c_str());
    }
    e.level = static_cast<int>(v[0]); e.comboMax = static_cast<int>(v[1]); e.seconds = static_cast<int>(v[2]);
    e.score = v[3]; e.when = static_cast<std::time_t>(v[4]);
    return true;
}

// Migración única: si la BD está vacía y existen los .txt de la versión anterior, los copia.
void migrateTxt(sqlite3* h) {
    Stmt c(h, "SELECT (SELECT COUNT(*) FROM perfil) + (SELECT COUNT(*) FROM partida)");
    if (!c.ok() || !c.row() || c.num(0) > 0) return;
    fs::path dir(dataDir());
    std::ifstream pin(dir / "perfiles.txt"), rin(dir / "ranking.txt");
    if (!pin && !rin) return;
    sqlite3_exec(h, "BEGIN", nullptr, nullptr, nullptr);
    std::string line;
    while (pin && std::getline(pin, line)) {
        auto bar = line.find('|');
        if (bar != std::string::npos && bar > 0) upsertProfile(h, line.substr(0, bar), std::atoi(line.c_str() + bar + 1), true);
    }
    RankEntry e;
    while (rin && std::getline(rin, line))
        if (parseRankLine(line, e)) insertMatch(h, e);
    sqlite3_exec(h, "COMMIT", nullptr, nullptr, nullptr);
    TraceLog(LOG_INFO, "BRAWLINK BD: datos migrados de perfiles.txt y ranking.txt a brawlink.db");
}

// Conexión única a brawlink.db: se abre la primera vez que se usa y se cierra al salir del juego.
struct Connection {
    sqlite3* h = nullptr;
    Connection() {
        std::string path = (fs::path(dataDir()) / "brawlink.db").string();
        if (sqlite3_open(path.c_str(), &h) != SQLITE_OK) {
            TraceLog(LOG_WARNING, "BRAWLINK BD: no se pudo abrir %s: %s", path.c_str(), sqlite3_errmsg(h));
            sqlite3_close(h); h = nullptr; return;
        }
        char* err = nullptr;
        if (sqlite3_exec(h, SCHEMA, nullptr, nullptr, &err) != SQLITE_OK) {
            TraceLog(LOG_WARNING, "BRAWLINK BD: error al crear el esquema: %s", err ? err : "");
            sqlite3_free(err);
        }
        migrateTxt(h);
    }
    ~Connection() { if (h) sqlite3_close(h); }
};

sqlite3* db() {
    static Connection c;
    return c.h;
}

}  // namespace

// Lee todos los perfiles de la tabla perfil.
void Profiles::load() {
    levels_.clear();
    Stmt st(db(), "SELECT nombre, nivel_max FROM perfil ORDER BY nombre");
    while (st.ok() && st.row()) levels_[st.col(0)] = std::max(1, static_cast<int>(st.num(1)));
}

// Guarda todos los perfiles (crea los nuevos y actualiza el nivel máximo) en una transacción.
void Profiles::save() const {
    sqlite3* h = db();
    if (!h) return;
    sqlite3_exec(h, "BEGIN", nullptr, nullptr, nullptr);
    for (auto& [name, lvl] : levels_) upsertProfile(h, name, lvl, false);
    sqlite3_exec(h, "COMMIT", nullptr, nullptr, nullptr);
}

// Lee todas las partidas uniendo partida con perfil (JOIN) para obtener el nombre del jugador.
void Ranking::load() {
    entries_.clear();
    Stmt st(db(), "SELECT p.nombre, pa.id_nivel, pa.combo_max, pa.segundos, pa.puntaje, pa.fecha "
                  "FROM partida pa JOIN perfil p ON p.id_perfil = pa.id_perfil");
    while (st.ok() && st.row()) {
        RankEntry e;
        e.player = st.col(0);
        e.level = static_cast<int>(st.num(1));
        e.comboMax = static_cast<int>(st.num(2));
        e.seconds = static_cast<int>(st.num(3));
        e.score = st.num(4);
        e.when = static_cast<std::time_t>(st.num(5));
        entries_.push_back(e);
    }
}

// Agrega una partida válida: la guarda en memoria y la inserta en la tabla partida.
void Ranking::add(const RankEntry& e) {
    entries_.push_back(e);
    insertMatch(db(), e);
}

// Devuelve las n mejores partidas por puntaje; si weekly, solo las desde el lunes de esta semana.
std::vector<RankEntry> Ranking::top(size_t n, bool weekly) const {
    std::time_t now = std::time(nullptr);
    std::tm t = *std::localtime(&now);
    int sinceMonday = (t.tm_wday + 6) % 7;
    t.tm_hour = 0; t.tm_min = 0; t.tm_sec = 0; t.tm_mday -= sinceMonday;
    std::time_t monday = std::mktime(&t);

    std::vector<RankEntry> v;
    for (const auto& e : entries_)
        if (!weekly || e.when >= monday) v.push_back(e);
    // mayor nivel primero, luego mayor puntaje
    std::sort(v.begin(), v.end(), [](const RankEntry& a, const RankEntry& b) {
        return a.level != b.level ? a.level > b.level : a.score > b.score;
    });
    if (v.size() > n) v.resize(n);
    return v;
}
