[![CI](https://github.com/teremuhamblin/VLX-16S/actions/workflows/ci.yml/badge.svg)](https://github.com/teremuhamblin/VLX-16S/actions/workflows/ci.yml)
[![Docs](https://github.com/teremuhamblin/VLX-16S/actions/workflows/docs.yml/badge.svg)](https://github.com/teremuhamblin/VLX-16S/actions/workflows/docs.yml)
[![Lint](https://github.com/teremuhamblin/VLX-16S/actions/workflows/lint.yml/badge.svg)](https://github.com/teremuhamblin/VLX-16S/actions/workflows/lint.yml)
[![CodeQL](https://github.com/teremuhamblin/VLX-16S/actions/workflows/codeql.yml/badge.svg)](https://github.com/teremuhamblin/VLX-16S/actions/workflows/codeql.yml)

<div align="center">

# 🪖 VLX‑16S

### Tactical ECU Simulator — simulateur de calculateur moteur en C++17

---

[![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C.svg)](https://en.cppreference.com/w/cpp/17)
[![CMake](https://img.shields.io/badge/CMake-3.16%2B-064F8C.svg)](https://cmake.org/)
[![Licence MPL-2.0](https://img.shields.io/badge/licence-MPL--2.0-blue.svg)](LICENSE)
[![Documentation en français](https://img.shields.io/badge/docs-fran%C3%A7ais-0055A4.svg)](Docs/README.md)
[![Dernier commit](https://img.shields.io/github/last-commit/teremuhamblin/VLX-16S?color=556B2F)](https://github.com/teremuhamblin/VLX-16S/commits/main)

---

**[🚀 Démarrage rapide](#-démarrage-rapide)** ·
**[🧱 Architecture](#-architecture)** ·
**[📚 Documentation](Docs/README.md)** ·
**[🗺️ Roadmap](ROADMAP.md)** ·
**[🤝 Contribuer](.github/CONTRIBUTING.md)**

</div>

> [!WARNING]
> VLX‑16S est un **simulateur logiciel à but pédagogique**. Il ne pilote aucun véhicule réel, ne se connecte à aucun bus CAN physique et ne doit jamais être utilisé pour modifier un calculateur de série.

## 🧠 Le projet

VLX‑16S modélise, en C++17 modulaire, la boucle de contrôle d'un calculateur moteur (ECU) :

- **Modèle moteur** : régime, charge, température de liquide de refroidissement.
- **Logique ECU** : temps d'injection, avance à l'allumage, ventilateur, modes de fonctionnement.
- **Modes de sécurité** : ralenti (`Idle`), normal (`Normal`), dégradé thermique (`LimpHome`), rupteur (`RevLimit`).
- **Interfaces propres** : capteurs et actionneurs derrière des interfaces abstraites, testables unitairement.

## 🚀 Démarrage rapide

Prérequis : un compilateur C++17 (GCC, Clang ou MSVC) et CMake ≥ 3.16.

```bash
git clone https://github.com/teremuhamblin/VLX-16S.git
cd VLX-16S
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure   # tests unitaires
./build/A-scr/vlx16s                          # simulation 30 s
```

Sortie (extrait) :

```text
VLX-16S - Tactical Engine Control Simulator
t(s)   rpm    thr   coolant  inj(ms)  adv  mode
  0.0  850.0   0.0    20.0      1.8  12.7  0
  5.0  600.0   0.6    21.0      8.8   8.9  1
 28.0  813.5   0.2    28.6      4.1  11.5  1
```

## 🧱 Architecture

```mermaid
flowchart LR
    S[📡 Sensors] -->|SensorData| ECU[🧠 ECU]
    ECU -->|ActuatorCommand| A[⚙️ Actuators]
    A --> E[🔥 Engine]
    E -->|EngineState| S
```

| Dossier | Rôle |
|---|---|
| `Include/vlx16s/` | En-têtes publics : types, interfaces, classes (`#include "vlx16s/vlx16s.hpp"`) |
| `A-scr/` | Implémentations C++ (`core/`, `io/`) et exécutable de démonstration |
| `Tests/` | Tests unitaires exécutés par CTest |
| `Docs/` | Documentation technique et guides |
| `Assets/` | Identité visuelle : logos, charte graphique |
| `Python-interface/` | Emplacement réservé à la future interface Python |
| `.github/` | CI, templates, gouvernance du projet |

## ⚙️ Modes ECU

| Mode | Condition | Comportement |
|---|---|---|
| `Idle` | Papillon < 2 % | Injection de ralenti régulée |
| `Normal` | Fonctionnement nominal | Injection et avance calculées |
| `LimpHome` | Liquide > 110 °C | Injection plafonnée, ventilateur forcé |
| `RevLimit` | Régime > 7 000 tr/min | Coupure d'injection |

## 📚 Documentation

- [Index de la documentation](Docs/README.md) · [Conception](Docs/conception/README.md) · [Moteur](Docs/moteur/moteur.md)
- [Changelog](CHANGELOG.md) · [Roadmap](ROADMAP.md)
- [Sécurité](.github/SECURITY.md) · [Support](.github/SUPPORT.md)

## 🤝 Contributions

Les contributions sont bienvenues : voir [CONTRIBUTING.md](.github/CONTRIBUTING.md) et le [code de conduite](.github/CODE_OF_CONDUCT.md). Ouvrez une issue ou une discussion avant tout changement important.

## 📜 Licence

Ce projet est distribué sous licence [Mozilla Public License 2.0](LICENSE).

---

<div align="center">

**🪖 VLX‑16S** — simuler, comprendre, maîtriser. ⭐ Une étoile fait toujours plaisir !

</div>


---

## 🎖️ Écosystème Défense

Ce dépôt fait partie de l’écosystème défense de **teremuhamblin**, articulé autour de [WebERA](https://github.com/teremuhamblin/WebERA) — voir aussi [docs/ECOSYSTEME-DEFENSE.md](https://github.com/teremuhamblin/WebERA/blob/main/docs/ECOSYSTEME-DEFENSE.md).

- 🛡️ [WebERA](https://github.com/teremuhamblin/WebERA) — cyberdéfense moderne : prévenir, détecter, répondre
- 🎯 [LTactic](https://github.com/teremuhamblin/LTactic)
- 🧠 [MantraLab](https://github.com/teremuhamblin/MantraLab)
- 🐆 [ServalFR](https://github.com/teremuhamblin/ServalFR)
- 🔵 [BLUETeam](https://github.com/teremuhamblin/BLUETeam)
- 🚀 [VLX-16S](https://github.com/teremuhamblin/VLX-16S)
- 🛰️ [TRPP13](https://github.com/teremuhamblin/TRPP13)
- 🏛️ [LegionUHD](https://github.com/teremuhamblin/LegionUHD)
- ⚙️ [VxWorks](https://github.com/teremuhamblin/VxWorks)
- 🔐 [zero-trust](https://github.com/teremuhamblin/zero-trust)

## 🔁 Reproductibilité des builds

- Configurer le build hors source (`cmake -S . -B build`) et ne jamais versionner le répertoire de build.
- Épingler le type de build (`CMAKE_BUILD_TYPE`) dans chaque rapport de test : un échec en Debug peut disparaître en Release et inversement.
- Exécuter la suite de tests sous AddressSanitizer et UndefinedBehaviorSanitizer avant toute release, le modèle moteur manipulant des états numériques bornés.
- Consigner compilateur, version et options dans le rapport de simulation pour rendre un résultat comparable d'une machine à l'autre.
