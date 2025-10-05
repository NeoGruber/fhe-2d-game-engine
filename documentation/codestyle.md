# C++ Codestyle-Richtlinie

## Allgemein
- Verwende `#pragma once` als Include-Guard.
- Dateinamen im CamelCase-Format.
- `.hpp` für Header-Dateien, `.cpp` für Implementierungen.
- Keine ungenutzten Includes.
- Keine überflüssigen Leerzeilen.
- Eine Klasse pro Datei.

## Includes
- Reihenfolge:
    1. Standardbibliothek
    2. Third-Party Libraries (z. B. SFML)
    3. Projekteigene Includes
- Zwischen den Gruppen eine Leerzeile.
- In Headern keine Includes, wenn Forward-Declarations ausreichen.

## Namensräume
- Projektcode in passenden Namespace einbetten, z. B. `gfx`.
- Kein `using namespace` in Header-Dateien.
- Normale Einrückung innerhalb des Namespace verwenden.

## Klassen- und Struct-Aufbau
- `class` für Klassen mit Methoden verwenden.
- `struct` nur für Datencontainer ohne Methoden.
- Zugriffsspezifizierer klar trennen:
    - `public` Methoden zuerst
    - `private` Member zuletzt
    - Mehrere Zugriffsspezifizierer erlaubt für logische Gliederung
- Copy-Konstruktor und Copy-Zuweisung explizit löschen, wenn nicht erlaubt (z. B. Singleton).

## Formatierung

### Einrückung & Klammerstil
- 4 Leerzeichen pro Einrückung.
- Keine Tabs.
- Öffnende Klammer in der gleichen Zeile wie die Methode.

### Leerzeilen
- Eine Leerzeile zwischen Funktionen.
- Eine Leerzeile zwischen Funktionsgruppen im Header.

### Zeilenlänge
- Maximal 120 Zeichen pro Zeile.

## Benennung

### Dateinamen
- Kleinbuchstaben und Unterstriche (snake_case).
- `.hpp` für Header, `.cpp` für Implementierung.

### Typen
- CamelCase für Klassennamen, Structs, Enums, Methoden.

### Variablen & Parameter
- lowerCamelCase für Member-Variablen, Parameter und lokale Variablen.
- Private Member-Variablen mit Unterstrich am Ende.

## Funktionen
- Funktionsnamen im CamelCase.
- Parameter in lowerCamelCase.
- Kurze, klar getrennte Funktionen.

## Konstruktoren & Initialisierung
- Member über Initializer-Listen initialisieren.

## Kommentare
- Nur `//` Kommentare verwenden.
- Nur komplexe oder nicht triviale Logik kommentieren.
- Keine offensichtlichen Dinge kommentieren.

## Struktur und Design
- Pro Datei nur ein logisches Modul oder eine Klasse.
- Keine globale Zustände oder Singletons außer explizit begründet.
- Präferenz für konstante Werte und RAII statt manuellem Ressourcenhandling.

## Sonstiges
- Konstante Werte mit `constexpr` oder `const` markieren.
- Code soll lesbar und wartbar sein, nicht zu clever.
- Fokus auf Klarheit, Einfachheit und Konsistenz.
