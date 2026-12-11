# BRAWLINK

Juego de acción 2D tipo *stickman* para Windows, hecho en **C++17** con **raylib 5.5**.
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
9. [Guardado de datos (no hay base de datos)](#9-guardado-de-datos-no-hay-base-de-datos)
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
| **CMake 4.4 + FetchContent** | Sistema de compilación | cmake.org (instalado con winget) | Descargar raylib, armar el proyecto y compilar | `Codigo/CMakeLists.txt` |
| **MinGW-w64 · GCC 16 (WinLibs)** | Compilador de C++ para Windows | winlibs.com (instalado con winget) | Convertir el código en `BRAWLINK.exe` | Lo llama CMake |
| **`std::filesystem` y `std::fstream`** | Biblioteca estándar de C++17 | Viene con el compilador | Crear la carpeta de datos y leer/escribir `perfiles.txt` y `ranking.txt` | `src/data/Storage/Storage.cpp` |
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
   ├─ CMakeLists.txt         cómo se compila (descarga raylib)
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
         └─ Storage/         lectura y escritura de los .txt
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
│     Profiles · Ranking · Storage ──► perfiles.txt / ranking.txt    │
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
2. `add_library(brawlink_core …)` compila `game/`, `data/` y `Assets` como librería y la **enlaza con raylib** (`target_link_libraries(brawlink_core PUBLIC raylib)`).
3. `add_executable(BRAWLINK …)` compila `main.cpp`, `Game`, `Input` y `scenes/`, y se **enlaza con `brawlink_core`**.
4. Al terminar, copia `assets/` junto al `.exe`.

---

## 7. Recorrido del código: desde `main()` hasta guardar una partida

| Paso | Qué pasa | Dónde |
|---|---|---|
| 1 | Se leen las opciones (`--level`, `--demo`…) | `main()` en `src/main.cpp` |
| 2 | Se abre la ventana 1280×720, el audio y se fijan 60 FPS | `main()`: `InitWindow()`, `InitAudioDevice()`, `SetTargetFPS(60)` |
| 3 | Se crea `Game`: carga fuentes, sonidos, perfiles y ranking | `Game::Game()` → `Assets::load()`, `Profiles::load()`, `Ranking::load()` |
| 4 | Arranca el bucle principal | `Game::run()` |
| 5 | En cada vuelta: leer teclado | `Game::run()` → `Input::poll()` |
| 6 | Actualizar la escena activa a paso fijo de 1/60 s | `Game::run()` → `scenes_.top()->update(STEP)` |
| 7 | Dibujar todas las escenas de la pila en una textura y escalarla | `Game::run()` → `scenes_.drawAll()` → `DrawTexturePro()` |
| 8 | La primera escena es el login; al entrar se crea el perfil | `LoginScene::enter()` → `Profiles::create()` → `Profiles::save()` |
| 9 | El menú abre el nivel | `MenuScene::update()` → `g_.scenes().change(std::make_unique<LevelScene>(g_, nivel))` |
| 10 | El nivel se arma | `LevelScene::LevelScene()` → `makeLevel(id)`; `LevelScene::onEnter()` → `Backdrop::build()` |
| 11 | En cada paso del nivel | `LevelScene::update()` → `BulletTime::update()`, `Player::update()`, `Enemy::update()`, `resolvePlayerAttacks()`, `updateBullets()`, cámara y oleadas |
| 12 | Al ganar o perder | `LevelScene::finish()` → `MatchValidator::valid()` → `Profiles::unlock()` y `Ranking::add()` → `ResultScene` |
| 13 | Se escriben los archivos | `Profiles::save()` y `Ranking::save()` en `src/data/Storage/Storage.cpp` |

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
| `Storage/Storage.cpp` | Implementa `load()` y `save()` de ambos con archivos de texto; `dataDir()` | Las clases anteriores |

---

## 9. Guardado de datos (no hay base de datos)

El juego **no usa base de datos**. Todo se guarda en archivos de texto en:

```
C:\Users\<usuario>\AppData\Roaming\Brawlink\
├─ perfiles.txt     nombre|nivel_max
└─ ranking.txt      jugador|nivel|combo_max|segundos|puntaje|fecha
```

Ejemplo:

```
perfiles.txt   →  Renzo|4
ranking.txt    →  Renzo|2|7|34|12277|1797025142
```

**Relación:** `ranking.jugador` = `perfiles.nombre` → 1 perfil tiene N partidas. El invitado no se guarda.

**Cómo se lee y escribe** (`src/data/Storage/Storage.cpp`):

```cpp
std::string dataDir() {                       // crea %APPDATA%\Brawlink si no existe
    fs::path dir = fs::path(std::getenv("APPDATA")) / "Brawlink";
    fs::create_directories(dir);
    return dir.string();
}
void Profiles::load() {                       // lee "nombre|nivel" línea por línea
    std::ifstream in(profilesPath());
    while (std::getline(in, line)) { auto bar = line.find('|'); ... }
}
void Ranking::save() const {                  // reescribe todo el archivo
    std::ofstream out(rankingPath(), std::ios::trunc);
    for (const auto& e : entries_) out << e.player << '|' << e.level << ... << '\n';
}
```

**Cuándo se guarda:**

| Momento | Función | Archivo |
|---|---|---|
| Se crea un perfil nuevo | `LoginScene::enter()` → `Profiles::create()` → `save()` | perfiles.txt |
| Se gana un nivel | `LevelScene::finish()` → `Profiles::unlock()` → `save()` | perfiles.txt |
| Se gana un nivel con partida válida | `LevelScene::finish()` → `Ranking::add()` → `save()` | ranking.txt |

¿Por qué no una base de datos? El juego es local y sin internet y solo guarda dos tipos de dato; dos archivos de texto bastan y no hace falta instalar nada. Si en el futuro se agregan logros o configuración por perfil, se puede migrar a SQLite reemplazando solo `Storage.cpp`.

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

---

## 13. Documentación del proyecto

En la carpeta `Documentacion/`:

- **BRAWLINK_Presentacion.pptx**: arquitectura, estructura de guardado, vistas, código de almacenamiento, conexión entre stacks, diagramas de flujo, demo, stack tecnológico, sprints y bugs.
- **AV2_Renzo_Antholveg.docx**: documento completo del proyecto (caso, requerimientos, arquitectura, datos, sprints, código, GitHub, seguridad, bugs y conclusiones).
