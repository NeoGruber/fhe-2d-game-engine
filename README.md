# vc-abgabe-neo-gruber
---

## Dokumentation

Die projektspezifischen Richtlinien und Strukturen sind im `documentation/`-Ordner abgelegt:

- [Code Style Guide](documentation/codestyle.md)  
  Enthält alle Konventionen zur Formatierung und Strukturierung von C++-Code in diesem Projekt.

- [Projektstruktur](documentation/structure.md)  
  Beschreibt den Aufbau des Verzeichnisses, die Funktion jedes Ordners sowie die Organisation des Codes.

---

## Build

Das Projekt verwendet [CMake](https://cmake.org) als Build-System. Zum Kompilieren:

```bash
mkdir build
cd build
cmake ..
make
