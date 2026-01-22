## 🎧 Nouveau chat — Hardware-lib : Architecture audio (MAX98357A + SD + UiIntent)

### Contexte général

Nous travaillons sur une librairie embarquée **hardware-lib** (PlatformIO / Arduino / ESP32), déjà structurée autour de **CommonUI** et d’une architecture propre basée sur des **UiIntent**.

La gestion des **LEDs animées (anneau / ruban)** a été entièrement refactorisée selon les principes suivants :

- Séparation stricte entre :
  - **Intent (UiIntent)** — ce que le système veut exprimer
  - **Theme** — mapping intent → rendu
  - **Engine** — orchestration non bloquante
  - **Hardware** — drivers concrets
- Aucune logique métier dans le rendu
- Aucun rendu dans le code métier
- Animations non bloquantes
- Matériel configuré à la compilation (pins en template)
- Intégration via `IIndicator` et `CompositeIndicator`
- Architecture extensible, testable et réutilisable

---

### 🎯 Objectif de ce chat

Concevoir et intégrer **la gestion audio** dans `hardware-lib`, en respectant **exactement la même philosophie que pour les LEDs**.

L’audio devra être piloté par les **mêmes UiIntent**, via une architecture parallèle et cohérente.

---

### 🔊 Matériel audio à intégrer

#### 1️⃣ Audio simple (déjà existant)
- Buzzer passif (GPIO)
- Sons simples (bip, tick, erreur)
- Déjà intégré via :
  - `PassiveBuzzer`
  - `BuzzerIndicator`
  - `SoundTheme`

#### 2️⃣ Audio avancé (nouvel objectif)
- **Amplificateur I2S : MAX98357A**
- **Haut-parleur**
- **Lecteur de carte SD**
- Lecture de :
  - musiques (WAV / MP3 si possible)
  - SFX courts (tick, explosion, victoire, etc.)

---

### 🧠 Contraintes architecturales (obligatoires)

- **Même modèle conceptuel que les LEDs**
  ```
  UiIntent
     ↓
  AudioTheme
     ↓
  AudioEngine
     ↓
  Hardware Audio (Buzzer / MAX98357A / SD)
  ```
- Audio **non bloquant**
- Aucun `delay()` dans le moteur
- Aucun accès direct au hardware depuis le code métier
- Pins hardware passées **par template** quand applicable
- Séparation claire entre :
  - audio critique (buzzer)
  - audio UX (musique / SFX)
- Possibilité de :
  - superposer des sons (SFX sur musique)
  - interrompre / prioriser
  - synchroniser avec les LEDs via UiIntent

---

### 📁 Arborescence cible (indicative)

```text
Hardware/src
├── audio
│   ├── buzzer
│   │   ├── PassiveBuzzer.h
│   │   └── BuzzerDriver.h
│   │
│   ├── i2s
│   │   ├── Max98357a.h
│   │   ├── AudioPlayer.h
│   │   └── AudioBuffer.h
│   │
│   ├── sd
│   │   ├── SdCard.h
│   │   └── AudioFile.h
│   │
│   └── effects
│       ├── IAudioEffect.h
│       ├── BeepEffect.h
│       └── SfxEffect.h
│
└── ui
    └── audio
        ├── AudioEngine.h
        ├── AudioIndicator.h
        └── themes
            ├── IAudioTheme.h
            └── DefaultAudioTheme.h
```

---

### 🧩 Résultats attendus

À la fin de ce travail, on doit pouvoir :

- Piloter **LED + audio** avec les **mêmes UiIntent**
- Avoir :
  - un voyant LED animé
  - un buzzer simple
  - une sortie audio riche (MAX98357A + SD)
- Sans duplication de logique
- Sans dépendance croisée
- Avec une architecture claire et maintenable

---

### 🚀 Point de départ du nouveau chat

👉 Commencer par :

1. Clarifier les **concepts audio** (équivalents de Animation / Overlay / Theme)
2. Définir le **AudioEngine minimal**
3. Intégrer **MAX98357A + SD** comme backend matériel
4. Proposer un **AudioTheme** aligné avec `DefaultUiTheme` (LED)
