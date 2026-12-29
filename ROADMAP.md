# 🗺️ Roadmap — VLX‑16S

État réel du projet et évolutions prévues. Une case n'est cochée que lorsque le code correspondant existe et est testé.

## ✅ Phase 1 — Prototype (v0.1.0)

- [x] Modèle moteur minimal (régime, charge, température)
- [x] Logique ECU : injection, avance à l'allumage, ventilateur
- [x] Modes Idle / Normal / LimpHome / RevLimit
- [x] Capteurs et actionneurs derrière des interfaces abstraites
- [x] Tests unitaires (CTest) et CI multi-OS
- [x] Documentation et identité visuelle

## 🔜 Phase 2 — Réalisme moteur

- [ ] Cartographies injection/allumage (tables régime × charge, interpolation)
- [ ] Capteurs étendus : lambda/AFR, cliquetis, pression d'admission
- [ ] Scénarios de simulation configurables (fichier de paramètres)
- [ ] Journalisation CSV des simulations

## 🔭 Phase 3 — Interface

- [ ] Interface Python (pilotage du simulateur, graphiques)
- [ ] Tableau de bord temps réel
- [ ] Bus CAN virtuel (messages simulés, journalisation)

## 💡 Idées futures

- Profils moteur multiples (essence, diesel)
- Mode dégradé capteurs (panne simulée, plausibilité)
- Export des cartographies

> [!NOTE]
> VLX‑16S reste un simulateur pédagogique : aucune connexion à un véhicule ou à un bus CAN réel n'est prévue.
