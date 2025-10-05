# Projektstruktur

## Root-Verzeichnis

- `assets/`  
  Enthält alle externen Ressourcen wie Texturen, Schriftarten, Sounds usw.

- `bin/`  
  Ausgabeordner für kompilierte Binärdateien (Debug/Release-Builds).

- `documentation/`  
  Enthält projektbezogene Dokumente wie Codestyle, Projektbeschreibung, Screenshots, etc.

- `src/`  
  Hauptquellcode des Projekts (Details siehe unten).

- `.clang-format`  
  Konfigurationsdatei für automatisches C++-Codeformatieren (kompatibel mit ClangFormat).

- `.gitignore`  
  Gibt Dateien und Ordner an, die von Git ignoriert werden sollen.

- `CMakeLists.txt`  
  Haupt-Build-Skript für das Projekt, steuert CMake-Konfiguration und Kompilierung.

- `README.md`  
  Projektbeschreibung, Hinweise zur Nutzung und Installation.

---

## `src/` – Quellcode

- `core/`  
  Enthält grundlegende Datentypen, mathematische Hilfsfunktionen, Vektoren, AABBs, Logging usw.

- `data/`  
  Datenmanagement, z. B. Speicherformate, Ladefunktionen, Konfigurationsparser.

- `game/`  
  Steuerung des Spiels und der Spielzustände.

- `graphics/`  
  Grafiksysteme auf Basis von SFML, z. B. `WindowSystem`, Rendering-Funktionen.

- `gui/`  
  Benutzeroberflächenelemente, Input Steuerung usw.

- `logic/`  
  Spiellogik

- `main.cpp`  
  Einstiegspunkt des Programms. Initialisiert und startet das Spiel.
