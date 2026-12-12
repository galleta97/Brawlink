// ==============================================================================
// Archivo: src/data/Profiles/Profiles.h
// Perfiles de jugador y su progreso (nivel máximo desbloqueado).
// ==============================================================================
#pragma once
#include <map>
#include <string>

// Perfiles y progreso (RF-001, RF-009).
// Se guardan en la tabla perfil de brawlink.db (SQLite), en la carpeta de datos.
std::string dataDir();   // %APPDATA%\Brawlink en Windows, ./data en otros sistemas

// Mapa nombre -> nivel máximo. load()/save() leen y escriben la tabla perfil (Storage.cpp).
class Profiles {
public:
    void load();
    void save() const;
    bool exists(const std::string& name) const { return levels_.count(name) > 0; }
    void create(const std::string& name) { if (!exists(name)) { levels_[name] = 1; save(); } }
    int levelMax(const std::string& name) const { auto it = levels_.find(name); return it == levels_.end() ? 1 : it->second; }
    void unlock(const std::string& name, int level) { if (level > levelMax(name)) { levels_[name] = level; save(); } }
private:
    std::map<std::string, int> levels_;
};
