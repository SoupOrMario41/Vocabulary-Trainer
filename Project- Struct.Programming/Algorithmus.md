# Algorithmus – Adaptiver Vokabeltrainer

## Erster Entwurf

Dieses Diagramm zeigt den geplanten Ablauf.
Die Funktionen sind noch nicht vollständig implementiert.

```mermaid
flowchart TD
    A["Vokabeln und Lernstände aus CSV laden"] --> B["Anzahl gewünschter Fragen eingeben"]
    B --> C["Fällige Vokabeln nach Priorität auswählen"]
    C --> D{"Vokabeln ausgewählt?"}

    D -->|Nein| E["Meldung anzeigen"]
    D -->|Ja| F["Nächste Vokabel abfragen"]

    F --> G["Antwort prüfen und Lernstand aktualisieren"]
    G --> H{"Weitere ausgewählte Vokabeln?"}

    H -->|Ja| F
    H -->|Nein| I["Ergebnis anzeigen und Lernstände speichern"]
```

## Geplante Auswahlregel

- Nur fällige Vokabeln berücksichtigen.
- Am längsten überfällige Wörter zuerst auswählen.
- Bei gleicher Fälligkeit Wörter mit mehr Fehlern bevorzugen.
- Höchstens die gewünschte Anzahl auswählen.
- Jede Vokabel pro Lerneinheit höchstens einmal abfragen.

## Lernstand aktualisieren

- Richtige Antwort: Lernstufe erhöhen, bis zur maximalen Stufe.
- Falsche Antwort: Lernstufe auf 0 setzen.
- Aus der neuen Lernstufe die nächste Fälligkeit berechnen.

## Noch zu klären

- Welche Wiederholungsabstände gehören zu den Lernstufen?
- Wie werden ungültige Eingaben und Dateifehler behandelt?
- Ist die geplante Lernplanung als Projektschwerpunkt ausreichend?