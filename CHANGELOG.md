# 📝 Changelog — VLX‑16S

Toutes les modifications notables de **VLX‑16S** sont documentées ici.
Format inspiré de [Keep a Changelog](https://keepachangelog.com/fr/1.1.0/), versionnage [SemVer](https://semver.org/lang/fr/).

## [Non publié]

### ✨ Amélioré

- Refonte professionnelle du dépôt : README vitrine, badges, diagramme d'architecture.
- En-têtes publics unifiés sous `Include/vlx16s/` (`#include "vlx16s/vlx16s.hpp"`) ; suppression des en-têtes dupliqués dans `A-scr/`.
- `CMakeLists.txt` racine avec bibliothèque `vlx16s_core` et intégration CTest.
- Workflows GitHub Actions réparés : CI CMake multi-OS, CodeQL C++, lint cppcheck, documentation, release, revue de dépendances.

### Ajouté

- Tests unitaires `Tests/test_ecu.cpp` : modes ECU, rupteur, mode dégradé thermique, bornes moteur, capteurs/actionneurs.
- `.editorconfig`, `.gitattributes`, `CODEOWNERS`, `CODE_OF_CONDUCT.md`, modèle de pull request.
- Licence Mozilla Public License 2.0 (`LICENSE`).

### Corrigé

- Includes cassés des en-têtes publics (`vlx16s/Types.hpp` introuvable).
- Workflows qui appelaient des outils absents du dépôt (pytest, flake8, `make docs`, `make release`).
- Roadmap et changelog alignés sur l'état réel du code.

## [0.1.0] - 2026-12-29

### Ajouté

- Prototype du simulateur : modèle moteur, logique ECU (injection, allumage, modes Idle/Normal/LimpHome/RevLimit), capteurs et actionneurs simulés.
- Exécutable de démonstration affichant 30 secondes de simulation.
- Documentation, identité visuelle et gouvernance GitHub initiales.
