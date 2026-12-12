# BRAWLINK

Juego de acción 2D tipo *stickman* para Windows, hecho en **C++17** con **raylib 5.5** y base de datos **SQLite 3**.
Proyecto del curso Desarrollo de Software (UTP) · Responsable: Renzo Antholveg Matos · Versión **1.0** (11/12/2026).

Este README explica **qué es cada cosa, de dónde sale, para qué sirve, cómo se une con lo demás y en qué parte del código se llama**.

---

## Índice

1. [Cómo compilar y jugar](#1-cómo-compilar-y-jugar)
2. [Controles](#2-controles)
3. [Niveles y jefe final](#3-niveles-y-jefe-final)
4. [Tecnologías: qué son, de dónde salen y para qué se usan](#4-tecnologías-qué-son-de-dónde-salen-y-para-qué-se-usan)
5. [Estructura de carpetas](#5-estructura-de-carpetas)
6. [Arquitectura: cómo se une todo](#6-arquitectura-cómo-se-une-todo)
7. [Recorrido del código: desde `main()` hasta guardar una partida](#7-recorrido-del-código-desde-main-hasta-guardar-una-partida)
8. [Módulo por módulo: qué hace, quién lo llama y qué llama](#8-módulo-por-módulo-qué-hace-quién-lo-llama-y-qué-llama)
9. [Base de datos SQLite](#9-base-de-datos-sqlite)
10. [Cómo funcionan las mecánicas principales](#10-cómo-funcionan-las-mecánicas-principales)
11. [Funciones de raylib que usa el juego](#11-funciones-de-raylib-que-usa-el-juego)
12. [Scripts `.bat`](#12-scripts-bat)
13. [Documentación del proyecto](#13-documentación-del-proyecto)

---

## 1. Cómo compilar y jugar

**Requisitos (solo la primera vez):**

```bat
winget install Kitware.CMake
winget install BrechtSanders.WinLibs.POSIX.UCRT
```

Después de instalarlos, cierra y vuelve a abrir la terminal.

| Quiero… | Hago doble clic en… |
|---|---|
| Compilar y jugar | `compilar_y_ejecutar.bat` (la primera vez descarga raylib y tarda 3–5 min) |
| Jugar sin compilar | `jugar.bat` |

**A mano (dentro de `Codigo/`):**

```bat
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build --target BRAWLINK
build\BRAWLINK.exe
```

**Opciones de línea de comandos** (se leen en `src/main.cpp`):

| Opción | Qué hace |
|---|---|
| `--level N` | Entra directo al nivel N (1 a 4) |
| `--profile NOMBRE` | Entra con ese perfil sin pasar por el login |
| `--scene menu\|ranking\|controls` | Abre directamente esa pantalla |
| `--demo` | El personaje juega solo (autopiloto para presentar o probar) |
| `--shots CARPETA` | Guarda capturas de pantalla cada pocos segundos |
| `--quit-after S` | Cierra el juego después de S segundos |

Ejemplo: `BRAWLINK.exe --level 4 --profile Renzo` va directo al jefe final.

**Demo automática:** doble clic en `demo.bat`, elegir el nivel (1 a 4) y el personaje juega solo. Equivale a `BRAWLINK.exe --level N --demo` (como invitado, no guarda). Con `--profile Renzo` la victoria se guarda en la base de datos. Cómo funciona: ver [sección 10](#10-cómo-funcionan-las-mecánicas-principales), *Modo demo*.

---

## 2. Controles

Solo teclado (el soporte de mando se retiró en la versión 1.0).

| Acción | Tecla |
|---|---|
| Moverse | A / D o flechas |
| Correr | Doble toque A / D |
| Saltar | Espacio |
| Agacharse (esquiva balas) | S |
| Puñetazo / atacar con arma | J |
| Patada | K |
| Bloquear | L (mantener) |
| Recoger / soltar arma | E |
| Tiempo bala | Shift (mantener) |
| Pausa | Esc o P |
| Mostrar FPS | F3 |
| Pantalla completa | F11 |

La tabla está en `src/core/Input/Input.cpp` (arreglo `BINDS`).

---

## 3. Niveles y jefe final

Se definen en `src/game/Level/Level.cpp`, función `makeLevel(int id)`.

| Nivel | Escenario | Enemigos | Arma que aparece |
|---|---|---|---|
| 1 | El callejón | Matones y un pesado | Bate |
| 2 | La azotea | Entran los pistoleros | Pistola (12 balas) |
| 3 | El dojo | Entran los pesados (rompen el bloqueo) | Katana |
| 4 | Jefe final | **Kage** | Katana |

Cada nivel tiene **3 oleadas** (el 4 solo al jefe). Al empezar cada oleada nueva el jugador recupera **+20 de vida**.

**Kage (`Enemy::bossAI()` en `src/game/Enemy/Enemy.cpp`)** tiene 1000 de vida y 3 fases:

| Fase | Vida | Qué hace |
|---|---|---|
| 1 | > 66 % | Ráfagas de 3 puñetazos; bloquea golpes de frente (45 %); esquiva saltando hacia atrás si lo atacas de cerca |
| 2 | 66 %–33 % | Saca la katana: combo de 2 cortes, embestidas, lanza 3 kunais a distancia, se teletransporta cada 6–8 s; bloquea 55 % |
| 3 | < 33 % | Más rápido: combo de 3 cortes, clones de sombra cada 6 s (máx. 4), kunais más seguidos, teletransporte cada 3,5–5 s; bloquea 65 % |

---

## 4. Tecnologías: qué son, de dónde salen y para qué se usan

| Tecnología | Qué es | De dónde sale | Para qué la usamos | Dónde aparece en el código |
|---|---|---|---|---|
| **C++17** | Lenguaje de programación | Estándar ISO; lo compila GCC (MinGW) | Todo el juego: clases, herencia (`Fighter` → `Player` / `Enemy`), `std::vector`, `std::map`, lambdas | Todos los `.cpp` / `.h` |
| **raylib 5.5** | Librería en C para hacer juegos | github.com/raysan5/raylib (licencia zlib). La **descarga CMake** al compilar | Ventana, dibujo 2D, cámara, texto, teclado y audio | `#include <raylib.h>` en casi todos los archivos |
| **GLFW** | Librería de ventanas y teclado | Viene **dentro** de raylib | Crear la ventana y leer el teclado | Indirecto: `InitWindow()`, `IsKeyDown()` |
| **OpenGL** | API de la tarjeta gráfica | Viene con Windows / el driver de video; raylib la usa | Dibujar en pantalla | Indirecto: `DrawLineEx()`, `DrawTexturePro()` |
| **miniaudio** | Librería de audio | Viene **dentro** de raylib | Reproducir los sonidos | Indirecto: `InitAudioDevice()`, `PlaySound()` |
| **CMake 4.4 + FetchContent** | Sistema de compilación | cmake.org (instalado con winget) | Descargar raylib y SQLite, armar el proyecto y compilar | `Codigo/CMakeLists.txt` |
| **MinGW-w64 · GCC 16 (WinLibs)** | Compilador de C++ para Windows | winlibs.com (instalado con winget) | Convertir el código en `BRAWLINK.exe` | Lo llama CMake |
| **SQLite 3** | Base de datos relacional en un solo archivo, sin servidor | sqlite.org (dominio público). La **descarga CMake** al compilar (`sqlite3.c` + `sqlite3.h`) y se compila dentro del `.exe` | Guardar perfiles, niveles y partidas en `brawlink.db` | `#include <sqlite3.h>` en `src/data/Storage/Storage.cpp` |
| **`std::filesystem`** | Biblioteca estándar de C++17 | Viene con el compilador | Crear la carpeta de datos `%APPDATA%\Brawlink` | `dataDir()` en `src/data/Storage/Storage.cpp` |
| **Barlow Condensed** | Tipografía | Google Fonts (licencia SIL OFL) | Títulos, menús y HUD | `Codigo/assets/fonts/`, cargadas en `Assets::load()` |
| **Git + GitHub** | Control de versiones | git-scm.com / github.com | Guardar el historial y publicar el proyecto | `subir_a_github.bat`, este repositorio |
| **VS Code** | Editor | code.visualstudio.com | Escribir el código | — |

> No usamos imágenes ni archivos de sonido: los personajes se **dibujan con líneas y círculos** y los sonidos se **generan con código** (ver sección 10).

---

## 5. Estructura de carpetas

```
Brawlink/
├─ README.md                 este archivo
├─ compilar_y_ejecutar.bat   compila y abre el juego
├─ jugar.bat                 abre el último .exe compilado
├─ Documentacion/            presentación (PPT) y documento AV2
└─ Codigo/
   ├─ CMakeLists.txt         cómo se compila (descarga raylib y SQLite)
   ├─ assets/fonts/          3 fuentes Barlow Condensed
   └─ src/                   una carpeta por clase (.h y .cpp juntos)
      ├─ main.cpp            punto de entrada
      ├─ core/               MOTOR
      │  ├─ Game/            bucle principal y objetos compartidos
      │  ├─ Scene/           clase base de pantallas + pila de escenas
      │  ├─ Input/           teclado → acciones
      │  ├─ Assets/          fuentes, sonidos sintetizados, ayudas de dibujo
      │  └─ Config/          constantes y paleta de colores
      ├─ game/               LÓGICA DEL JUEGO
      │  ├─ Fighter/         base de jugador y enemigos (física)
      │  ├─ Player/          jugador: movimiento, ataques, armas
      │  ├─ Enemy/           enemigos e IA (incluye al jefe Kage)
      │  ├─ Stickman/        esqueleto, animaciones y dibujo del personaje
      │  ├─ World/           plataformas, balas, efectos y ragdolls
      │  ├─ Level/           definición de los 4 niveles y fondos
      │  ├─ BulletTime/      tiempo bala
      │  ├─ ComboSystem/     combos y multiplicador
      │  ├─ MatchValidator/  anti-trampa
      │  └─ Hud/             vida, furia, puntaje, combo, barra del jefe
      ├─ scenes/             PANTALLAS
      │  ├─ Scenes/          declaración de todas las escenas
      │  ├─ MenuScenes/      login, menú, ranking, controles, pausa, resultado
      │  └─ LevelScene/      la escena del nivel (donde se juega)
      └─ data/               DATOS
         ├─ Profiles/        perfiles (nivel máximo)
         ├─ Ranking/         ranking de partidas
         └─ Storage/         conexión a SQLite (brawlink.db)
```

---

## 6. Arquitectura: cómo se une todo

```
            Jugador (teclado)
                   │
                   ▼
┌─────────────────────── BRAWLINK.exe (C++17) ───────────────────────┐
│                                                                    │
│  2. NÚCLEO (core/)                                                 │
│     Game ──► Input (teclas → acciones)                             │
│      │  └──► SceneManager (pila de escenas)                        │
│      │  └──► Assets (fuentes + sonidos)                            │
│      ▼                                                             │
│  1. PRESENTACIÓN (scenes/ + Hud)                                   │
│     Login · Menú · Nivel · Pausa · Resultado · Ranking · Controles │
│      │                                                             │
│      ▼                                                             │
│  3. LÓGICA (game/)                                                 │
│     Player · Enemy · Fighter · Stickman · World · Level            │
│     BulletTime · ComboSystem · MatchValidator                      │
│      │                                                             │
│      ▼                                                             │
│  4. DATOS (data/)                                                  │
│     Profiles · Ranking · Storage ──► SQLite ──► brawlink.db        │
└───────────────┬────────────────────────────────────────────────────┘
                │ dibuja, lee teclado, reproduce sonido
                ▼
        raylib 5.5 (GLFW · OpenGL · miniaudio)
                │
                ▼
        Windows (ventana · GPU · audio · teclado)
```

**Regla de dependencias:** cada capa solo usa a la de abajo. Las escenas usan la lógica; la lógica no sabe nada de las escenas; los datos no saben nada del juego.

**Cómo se conectan las piezas al compilar** (`Codigo/CMakeLists.txt`):

1. `FetchContent_Declare(raylib … GIT_TAG 5.5)` descarga raylib desde GitHub.
2. `FetchContent_Declare(sqlite3 URL https://www.sqlite.org/…/sqlite-amalgamation-….zip)` descarga SQLite y `add_library(sqlite3 STATIC sqlite3.c)` la compila como librería de C.
3. `add_library(brawlink_core …)` compila `game/`, `data/` y `Assets` como librería y la **enlaza con raylib y SQLite** (`target_link_libraries(brawlink_core PUBLIC raylib sqlite3)`).
4. `add_executable(BRAWLINK …)` compila `main.cpp`, `Game`, `Input` y `scenes/`, y se **enlaza con `brawlink_core`**.
5. Al terminar, copia `assets/` junto al `.exe`.

---

## 7. Recorrido del código: desde `main()` hasta guardar una partida

| Paso | Qué pasa | Dónde |
|---|---|---|
| 1 | Se leen las opciones (`--level`, `--demo`…) | `main()` en `src/main.cpp` |
| 2 | Se abre la ventana 1280×720, el audio y se fijan 60 FPS | `main()`: `InitWindow()`, `InitAudioDevice()`, `SetTargetFPS(60)` |
| 3 | Se crea `Game`: carga fuentes, sonidos, perfiles y ranking. La primera consulta abre `brawlink.db` y crea las tablas si no existen | `Game::Game()` → `Assets::load()`, `Profiles::load()`, `Ranking::load()` → `db()` → `sqlite3_open()` |
| 4 | Arranca el bucle principal | `Game::run()` |
| 5 | En cada vuelta: leer teclado | `Game::run()` → `Input::poll()` |
| 6 | Actualizar la escena activa a paso fijo de 1/60 s | `Game::run()` → `scenes_.top()->update(STEP)` |
| 7 | Dibujar todas las escenas de la pila en una textura y escalarla | `Game::run()` → `scenes_.drawAll()` → `DrawTexturePro()` |
| 8 | La primera escena es el login; al entrar se crea el perfil | `LoginScene::enter()` → `Profiles::create()` → `Profiles::save()` |
| 9 | El menú abre el nivel | `MenuScene::update()` → `g_.scenes().change(std::make_unique<LevelScene>(g_, nivel))` |
| 10 | El nivel se arma | `LevelScene::LevelScene()` → `makeLevel(id)`; `LevelScene::onEnter()` → `Backdrop::build()` |
| 11 | En cada paso del nivel | `LevelScene::update()` → `BulletTime::update()`, `Player::update()`, `Enemy::update()`, `resolvePlayerAttacks()`, `updateBullets()`, cámara y oleadas |
| 12 | Al ganar o perder | `LevelScene::finish()` → `MatchValidator::valid()` → `Profiles::unlock()` y `Ranking::add()` → `ResultScene` |
| 13 | Se guarda en la base de datos | `Profiles::save()` (UPSERT en `perfil`) y `Ranking::add()` (INSERT en `partida`) en `src/data/Storage/Storage.cpp` |

---

## 8. Módulo por módulo: qué hace, quién lo llama y qué llama

### Núcleo (`src/core/`)

| Clase / archivo | Para qué sirve | Quién la llama | Qué llama |
|---|---|---|---|
| `main.cpp` · `main()` | Punto de entrada; prepara raylib y crea `Game` | Windows al abrir el `.exe` | `InitWindow`, `InitAudioDevice`, `Game::run()` |
| `Game/Game` · `Game::run()` | Bucle de 60 FPS con paso fijo; guarda `Input`, `SceneManager`, `Assets`, `Profiles`, `Ranking` y la sesión (`player`, `guest`) | `main()` | `Input::poll()`, `Scene::update()`, `SceneManager::drawAll()` |
| `Scene/Scene.h` · `Scene` | Clase base de todas las pantallas (`update()`, `draw()`) | `Game::run()` | — |
| `Scene/Scene.h` · `SceneManager` | Pila de escenas: `change()` reemplaza, `push()` apila (pausa), `pop()` vuelve | Las escenas con `g_.scenes()` | `onEnter()` / `onExit()` |
| `Input/Input` | Traduce teclas a acciones (`Act::Jump`, `Act::Punch`…); detecta la carrera por doble toque | `Game::run()` (`poll`), escenas y `Player::update()` (`held`, `pressed`) | `IsKeyDown`, `IsKeyPressed`, `GetCharPressed` |
| `Assets/Assets` | Carga las 3 fuentes, **genera los 14 sonidos** con `synth()` y da ayudas de dibujo (`text`, `skewRect`, `starburst`, `upper`) | `Game::Game()` (`load`); todo lo que dibuja o suena (`play`) | `LoadFontEx`, `LoadSoundFromWave`, `PlaySound`, `DrawTextEx` |
| `Config/Config.h` | Constantes (`W`, `H`, `GRAVITY`, `STEP`, `MAX_RAGDOLLS`…) y la paleta de colores `pal::` | Casi todos los archivos | — |

### Lógica (`src/game/`)

| Clase / archivo | Para qué sirve | Quién la llama | Qué llama |
|---|---|---|---|
| `Fighter/Fighter.h` | Base de jugador y enemigos: posición, vida, **gravedad y plataformas** (`physics()`), animación (`animate()`) | Herencia: `Player` y `Enemy` | `lerpRig()`, `buildPose()`, `worldPose()` |
| `Player/Player` | Movimiento, salto, carrera, bloqueo, ataques (`startAttack()`), disparo (`fire()`), recibir daño (`takeHit()`), dibujo con estelas | `LevelScene::update()` y `draw()`; `Enemy::tryHit()` y `updateBullets()` llaman a `takeHit()` | `Input`, `World`, `drawPose()`, `drawWeapon()`, `Assets::play()` |
| `Enemy/Enemy` | 5 tipos (matón, pistolero, pesado, clon, Kage); **máquina de estados**; IA `meleeAI()`, `gunnerAI()`, `bossAI()`; `takeHit()` | `LevelScene::update()`, `draw()`, `resolvePlayerAttacks()`, `updateBullets()` | `Player::takeHit()`, `World` (balas, clones, efectos), `Assets::play()` |
| `Stickman/Stickman` | Esqueleto de 11 puntos (`Pose`), ángulos (`Rig`), **animaciones** `rigs::walk()`, `rigs::punch()`…, dibujo (`drawPose()`, `drawScarf()`, `drawWeapon()`) | `Fighter::animate()`, `Player::draw()`, `Enemy::draw()`, `Ragdoll::draw()`, menús | `DrawLineEx`, `DrawCircleV` |
| `World/World` | Datos compartidos del nivel: plataformas, balas, armas en el suelo, **efectos** (`Effects`), **ragdolls** (`Ragdoll`), temblor, *hit-stop*, turnos de ataque | `LevelScene`, `Player`, `Enemy` | `starburst()`, `drawPose()` |
| `Level/Level` | `makeLevel(id)` define cada nivel; `Backdrop` dibuja el fondo con **paralaje** | `LevelScene::LevelScene()`, `onEnter()`, `draw()` | `DrawRectangle`, `DrawCircle`… |
| `BulletTime/BulletTime.h` | Barra de furia y cámara lenta (mundo 25 %, jugador 60 %) | `LevelScene::update()` y `draw()` | — |
| `ComboSystem/ComboSystem.h` | Contador de golpes y multiplicador de puntaje | `LevelScene::resolvePlayerAttacks()`, `updateBullets()`, `update()` | — |
| `MatchValidator/MatchValidator.h` | Anti-trampa: puntaje ≤ máximo teórico y tiempo ≥ mínimo | `LevelScene::finish()` | — |
| `Hud/Hud` | Vida, furia, puntaje, combo, arma, oleada y barra del jefe | `LevelScene::update()` y `draw()` | `skewRect()`, `text()` |

### Pantallas (`src/scenes/`)

| Escena | Para qué sirve | Cómo se llega | A dónde va |
|---|---|---|---|
| `LoginScene` | Escribir el perfil o entrar como invitado | Primera escena (`Game::run()`) | `MenuScene` |
| `MenuScene` | Nueva partida, continuar, ranking, controles, cerrar sesión, salir | Desde login, resultado o pausa | `LevelScene`, `RankingScene`, `ControlsScene`, `LoginScene` |
| `LevelScene` | **Donde se juega**: oleadas, combate, cámara, HUD, resultado | Menú o resultado (siguiente nivel / repetir) | `PauseScene` (encima), `ResultScene` |
| `PauseScene` | Continuar, reiniciar o volver al menú | `Esc` dentro del nivel (`push`) | `pop()` al nivel, `LevelScene` o `MenuScene` |
| `ResultScene` | Victoria o derrota con puntaje, combo y tiempo | `LevelScene::finish()` | Siguiente nivel, repetir, ranking o menú |
| `RankingScene` | Top 10 global o semanal | Menú o resultado del nivel 4 | Menú |
| `ControlsScene` | Tabla de teclas | Menú | Menú |

### Datos (`src/data/`)

| Archivo | Para qué sirve | Quién lo llama |
|---|---|---|
| `Profiles/Profiles.h` | Mapa nombre → nivel máximo; `create()`, `unlock()`, `levelMax()` | `Game::Game()`, `LoginScene::enter()`, `LevelScene::finish()`, `Game::levelMax()` |
| `Ranking/Ranking.h` | Lista de partidas; `add()`, `top(n, semanal)` | `LevelScene::finish()`, `RankingScene::draw()` |
| `Storage/Storage.cpp` | Conexión a SQLite (`db()`), esquema SQL, consultas parametrizadas y migración de los `.txt` antiguos; implementa `load()`, `save()` y `add()`; `dataDir()` | Las clases anteriores |

---

## 9. Base de datos SQLite

El juego guarda todo en una **base de datos relacional SQLite**, en un solo archivo:

```
C:\Users\<usuario>\AppData\Roaming\Brawlink\brawlink.db
```

SQLite no necesita servidor ni instalación: CMake descarga su código (`sqlite3.c`) y se compila **dentro** de `BRAWLINK.exe`. La base se crea sola la primera vez que se abre el juego.

### Diagrama entidad-relación

```
┌──────────────────────┐        ┌──────────────────────────┐        ┌──────────────────────┐
│ perfil               │        │ partida                  │        │ nivel (catálogo)     │
├──────────────────────┤        ├──────────────────────────┤        ├──────────────────────┤
│ PK id_perfil INTEGER │1      N│ PK id_partida INTEGER    │N      1│ PK id_nivel INTEGER  │
│ UQ nombre    TEXT    │───────<│ FK id_perfil  INTEGER    │>───────│    nombre       TEXT │
│ FK nivel_max INTEGER │        │ FK id_nivel   INTEGER    │        │    puntaje_max  INT  │
│    creado    TEXT    │        │    combo_max  INTEGER    │        │    segundos_min INT  │
└──────────────────────┘        │    segundos   INTEGER    │        └──────────────────────┘
                                │    puntaje    INTEGER    │
                                │    fecha      INTEGER    │
                                └──────────────────────────┘
VIEW vw_ranking = partida ⋈ perfil ⋈ nivel, ordenada por nivel y puntaje
```

| Tabla | Qué guarda | Relaciones |
|---|---|---|
| `perfil` | Cada jugador y el nivel máximo que desbloqueó | 1 perfil → N partidas; `nivel_max` apunta a `nivel` |
| `nivel` | Los 4 niveles con sus límites anti-trampa (`puntaje_max`, `segundos_min`) | 1 nivel → N partidas |
| `partida` | Cada victoria válida: combo máximo, segundos, puntaje y fecha | `id_perfil` → `perfil`, `id_nivel` → `nivel` (con `ON DELETE CASCADE`) |
| `vw_ranking` (vista) | El ranking listo para leer con nombres de jugador y nivel | Une las 3 tablas |

Además hay un índice `idx_partida_ranking (id_nivel, puntaje DESC)` y las claves foráneas están activas (`PRAGMA foreign_keys = ON`).

### Código de conexión (`src/data/Storage/Storage.cpp`)

```cpp
#include <sqlite3.h>

// Una sola conexión para todo el juego: se abre al primer uso y se cierra al salir.
struct Connection {
    sqlite3* h = nullptr;
    Connection() {
        std::string path = (fs::path(dataDir()) / "brawlink.db").string();
        if (sqlite3_open(path.c_str(), &h) != SQLITE_OK) { sqlite3_close(h); h = nullptr; return; }
        sqlite3_exec(h, SCHEMA, nullptr, nullptr, &err);   // CREATE TABLE IF NOT EXISTS ...
        migrateTxt(h);                                     // importa perfiles.txt / ranking.txt una vez
    }
    ~Connection() { if (h) sqlite3_close(h); }
};
sqlite3* db() { static Connection c; return c.h; }

// Guardar una partida: consulta preparada con parámetros (?1 ... ?6), nunca texto armado a mano.
Stmt st(h, "INSERT INTO partida(id_perfil, id_nivel, combo_max, segundos, puntaje, fecha) "
           "SELECT id_perfil, ?2, ?3, ?4, ?5, ?6 FROM perfil WHERE nombre = ?1");
st.text(1, e.player).integer(2, e.level).integer(3, e.comboMax)
  .integer(4, e.seconds).integer(5, e.score).integer(6, e.when).run();
```

- `Stmt` envuelve `sqlite3_prepare_v2`, `sqlite3_bind_*`, `sqlite3_step` y `sqlite3_finalize`.
- `Profiles::save()` hace un **UPSERT** (`INSERT … ON CONFLICT(nombre) DO UPDATE`) dentro de una transacción.
- `Ranking::load()` lee las partidas con un **JOIN** entre `partida` y `perfil`.
- Si la base no se puede abrir, el juego sigue funcionando, solo que no guarda.

### Cuándo se lee y se guarda

| Momento | Función | Tabla |
|---|---|---|
| Se abre el juego | `Game::Game()` → `Profiles::load()` / `Ranking::load()` → `SELECT` | perfil, partida |
| Se crea un perfil nuevo | `LoginScene::enter()` → `Profiles::create()` → `save()` → UPSERT | perfil |
| Se gana un nivel | `LevelScene::finish()` → `Profiles::unlock()` → `save()` → UPSERT | perfil |
| Se gana un nivel con partida válida | `LevelScene::finish()` → `Ranking::add()` → INSERT | partida |

El modo invitado no guarda nada. Las partidas que no pasan `MatchValidator` (puntaje imposible o tiempo demasiado corto) tampoco.

### Ver la base de datos

Abrir `brawlink.db` con **DB Browser for SQLite** (gratis) y ejecutar, por ejemplo:

```sql
SELECT * FROM vw_ranking;
SELECT nombre, nivel_max FROM perfil;
```

### Migración desde la versión anterior

Las versiones anteriores guardaban en `perfiles.txt` y `ranking.txt`. Al abrir el juego, si la base está vacía y esos archivos existen, `migrateTxt()` los copia a SQLite en una sola transacción. Los `.txt` no se borran.

---

## 10. Cómo funcionan las mecánicas principales

| Mecánica | Cómo funciona | Dónde está |
|---|---|---|
| **Bucle de paso fijo** | Acumula el tiempo real y ejecuta la lógica en pasos de 1/60 s; así el juego se comporta igual en cualquier PC | `Game::run()` |
| **Animación procedural** | Cada pose es un conjunto de ángulos (`Rig`); `lerpRig()` mezcla la pose actual con la siguiente y `buildPose()` calcula los 11 puntos | `Stickman.cpp`, `Fighter::animate()` |
| **Física propia** | Gravedad (2100 px/s²), fricción y aterrizaje sobre plataformas | `Fighter::physics()` |
| **Golpes** | Rectángulo del golpe (*hitbox*) contra el del cuerpo (*hurtbox*) con `CheckCollisionRecs()`; solo en la ventana activa `[a0, a1]` y un golpe por enemigo por ataque | `LevelScene::resolvePlayerAttacks()`, `Player::startAttack()` |
| **Sensación de impacto** | Chispa y tinta (`Effects`), sonido, congelado breve (*hit-stop*) y temblor de cámara (`shake`) | `resolvePlayerAttacks()`, `World` |
| **Combos** | Cada golpe suma 1; se reinicia tras 1,5 s sin golpear o al recibir daño; multiplicador = 1 + combo/10 | `ComboSystem.h` |
| **Tiempo bala** | Shift + furia > 0: el mundo usa `dt × 0,25` y el jugador `dt × 0,6`; capa azul y texto X0.25 | `BulletTime.h`, `LevelScene::update()` y `draw()` |
| **IA** | Máquina de estados: patrullar → perseguir → preparar → atacar → recuperarse; máximo 2 enemigos atacando a la vez (`attackTokens`) | `Enemy.cpp` |
| **Ragdoll** | 11 puntos con integración de Verlet unidos por distancias; máximo 6 en pantalla, se congelan a los 3 s | `Ragdoll` en `World.cpp` |
| **Cámara** | Sigue al jugador con retraso suave y mira hacia adelante; `Camera2D` + `BeginMode2D()` | `LevelScene::update()` y `draw()` |
| **Paralaje** | Los edificios lejanos se mueven al 22 % de la cámara y los medios al 55 % | `Backdrop::drawFar()` |
| **Sonidos** | `synth()` genera cada sonido muestra por muestra (onda seno + ruido + caída exponencial) y `LoadSoundFromWave()` lo convierte; `play()` varía el tono ±8 % | `Assets.cpp` |
| **Anti-trampa** | Una partida solo entra al ranking si su puntaje y su duración son posibles | `MatchValidator.h`, `LevelScene::finish()` |

---

### Modo demo (autopiloto)

No es un video: es el mismo juego con un "piloto automático" que aprieta **teclas virtuales**.

| Pieza | Dónde | Qué hace |
|---|---|---|
| Opción `--demo` | `main()` en `src/main.cpp` | Pone `opt.autoplay = true` |
| Teclado virtual | `Input::setVirtual()`, `virtualSet()`, `virtualRun()` en `src/core/Input/Input.h` | Si está activo, el juego lee estas teclas falsas en vez del teclado real |
| Activación | `LevelScene::LevelScene()` → `g_.input().setVirtual(g_.options().autoplay)` | Enciende el modo virtual al entrar al nivel; `finish()` lo apaga |
| Decisiones | `LevelScene::autopilot(dt)` en `src/scenes/LevelScene/LevelScene.cpp`, llamada al inicio de `LevelScene::update()` | 60 veces por segundo decide qué "tecla" apretar |

Reglas de `autopilot()`:
1. Si no tiene arma y hay una cerca, camina hacia ella y la recoge.
2. Busca al enemigo más cercano y camina hacia él; si está lejos, corre.
3. Si viene una bala: activa el tiempo bala y se agacha.
4. Si el enemigo está en una plataforma alta: salta.
5. Si el enemigo prepara un golpe: a veces bloquea. Contra Kage bloquea y solo ataca cuando el jefe está recuperándose o aturdido.
6. En rango: golpe, golpe, golpe, patada (cada 0,17 s), formando combos.

Mientras corre aparece "DEMO AUTOMÁTICA" abajo a la izquierda. El mismo modo, con `--shots` y `--quit-after`, se usa en `probar_y_capturar.bat` y `probar_bd.bat` para probar los niveles solos y sacar capturas.

---

## 11. Funciones de raylib que usa el juego

| Uso | Funciones | Dónde |
|---|---|---|
| Ventana | `InitWindow`, `SetTargetFPS`, `SetConfigFlags`, `ToggleBorderlessWindowed`, `WindowShouldClose` | `main.cpp`, `Game.cpp` |
| Escalado | `LoadRenderTexture`, `BeginTextureMode`, `DrawTexturePro` | `Game::run()` |
| Dibujo 2D | `DrawLineEx`, `DrawCircleV`, `DrawRectangle`, `DrawTriangle`, `DrawRectangleGradientV`, `DrawRing` | `Stickman.cpp`, `Level.cpp`, `Hud.cpp`, escenas |
| Texto | `LoadFontEx`, `DrawTextEx`, `DrawTextPro`, `MeasureTextEx` | `Assets.cpp`, escenas |
| Teclado | `IsKeyDown`, `IsKeyPressed`, `IsKeyPressedRepeat`, `GetCharPressed` | `Input.cpp` |
| Audio | `InitAudioDevice`, `LoadSoundFromWave`, `PlaySound`, `SetSoundPitch`, `SetSoundVolume` | `main.cpp`, `Assets.cpp` |
| Cámara | `Camera2D`, `BeginMode2D`, `EndMode2D` | `LevelScene::draw()` |
| Colisiones | `CheckCollisionRecs`, `CheckCollisionPointRec` | `LevelScene.cpp`, `Enemy.cpp` |
| Azar | `GetRandomValue`, `SetRandomSeed` | IA, efectos, fondos |

---

## 12. Scripts `.bat`

| Script | Qué hace |
|---|---|
| `compilar_y_ejecutar.bat` | Busca CMake y el compilador, compila con CMake + MinGW y abre el juego; deja el detalle en `build_log.txt` |
| `jugar.bat` | Abre `Codigo\build\BRAWLINK.exe` sin compilar |
| `demo.bat` | Pregunta el nivel (1 a 4) y abre la demo automática (`--level N --demo`) |
| `probar_bd.bat` | Compila, juega el nivel 1 en modo demo, abre el ranking y copia `brawlink.db` a `capturas\datos\` para revisarla |

---

## 13. Documentación del proyecto

En la carpeta `Documentacion/`:

- **BRAWLINK_Presentacion.pptx**: 10 diapositivas, una por punto del examen: 1 arquitectura, 2 base de datos relacional (SQLite), 3 vistas terminadas, 4 código de conexión a la BD, 5 conexión entre stacks, 6 diagramas de flujo, 7 solución en vivo, 8 stack tecnológico, 9 sprints y 10 bugs y stoppers.
- **AV2_Renzo_Antholveg.docx**: documento completo del proyecto (caso, requerimientos, arquitectura, datos, sprints, código, GitHub, seguridad, bugs y conclusiones).
