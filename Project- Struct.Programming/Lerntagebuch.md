# Lerntagebuch – Adaptiver Vokabeltrainer in C

**Projektziel:** Ein Konsolenprogramm soll Vokabeln abfragen und anhand von Lernstand, Fehlern und Fälligkeit Wörter für eine begrenzte Lerneinheit auswählen. Die Daten werden als CSV gespeichert. Datenstrukturen, Laufzeit und Speicherbedarf sollen begründet werden. Die Themenfreigabe steht noch aus.

**Rahmen:** C-Standardbibliothek, keine externen Bibliotheken; eigener CSV-Parser. Geplanter Umfang: 300–500 Codezeilen. Abgabe: Ende Jänner 2027, genaues Datum offen.

**Repository:** [FHV](https://github.com/SoupOrMario41/FHV)  
**GitHub Project:** [Aufgabenplanung](https://github.com/users/SoupOrMario41/projects/2)

## Eintrag 1 – Projektstart und Vorbereitung des ersten Coachings

**Datum:** 25.11.2026  
**Zeitraum:** Projektstart bis 25.11.2026  
**Coaching-Termin:** 26.11.2026  

### 1. Planung

Ein geeignetes Thema auswählen, die Anforderungen prüfen und das Projekt mit GitHub organisieren. Den Programmablauf planen und als ersten kleinen Schritt ein Hauptmenü umsetzen.

### 2. Herausforderungen

- Ein einfacher Vokabeltest hatte noch keinen ausreichenden algorithmischen Schwerpunkt. Die Auswahl von Wörtern für eine begrenzte Lerneinheit musste geplant werden.
- Beim Menü wurde die Eingabe zunächst nicht korrekt mit `scanf` eingelesen. Unklar war, warum dessen Rückgabewert mit `1` verglichen wird. Außerdem fehlte ein `break` bei `case 0`.
- Die Speicherung mehrerer Wörter, der Einsatz von Pointern und die CSV-Verarbeitung sind noch offene technische Fragen.

### 3. Lösungsansätze

- Das Konzept wurde um Lernstufen und Fälligkeiten erweitert: Überfällige Wörter sollen zuerst, bei gleicher Fälligkeit Wörter mit mehr Fehlern ausgewählt werden. Die Abstände werden in Lerneinheiten gemessen.
- Geplant sind ein Array aus `struct`-Einträgen und Pointer zum Durchlaufen und Verändern der Vokabeldaten. Lineare Auswahl und einfache Sortierung sollen verglichen werden.
- CSV wurde wegen des einfacheren eigenen Parsers gegenüber JSON und XML bevorzugt. Eine KI-basierte Lösung wurde zugunsten eines regelbasierten Trainers zurückgestellt.
- Beim Menü wurden Ausgabe mit `printf` und Eingabe mit `scanf` getrennt. Die Prüfung `scanf(...) != 1` erkennt fehlgeschlagenes Einlesen; das ergänzte `break` verhindert den Übergang von `case 0` zu `default`.

### 4. Ergebnisse

- Repository und GitHub Project wurden angelegt; 13 Issues sind im Project erfasst.
- Das erweiterte Konzept und ein erster Mermaid-Ablaufentwurf wurden erstellt. Die Diagrammvorschau funktioniert in VS Code.
- Ein Hauptmenü mit Auswahl, Platzhaltern, Eingabeprüfung und Beenden ist implementiert. Eine systematische Testreihe ist noch nicht dokumentiert.
- Vokabelverwaltung, Vokabeltest, adaptive Auswahl und CSV-Verarbeitung sind noch nicht selbst umgesetzt. Laufzeit- und Speichermessungen stehen aus.
- Im Coaching sollen die Eignung des Themas, die Auswahlregeln und die zulässige Nutzung KI-generierten Beispielcodes geklärt werden. Anschließend sollen zunächst drei feste Vokabelpaare gespeichert und angezeigt werden.

**Unterstützung:** ChatGPT half bei Planung, Dokumentation, Codeerklärungen und Korrekturen am Menü und stellte Beispielcode bereit. Der umfangreiche Beispieltrainer wird nicht als eigene Implementierung ausgewiesen.

## Eintrag 2 – Vokabelanzeige, Antwortvergleich und erster Vokabeltest

**Datum:** 03.12.2026  
**Zeitraum:** 30.11.–02.12.2026  

### 1. Planung

Nach dem Hauptmenü sollten drei feste Vokabelpaare in Arrays gespeichert und angezeigt werden. Danach sollte eine Funktion entstehen, die zwei Texte vergleicht und im Vokabeltest verwendet wird.

### 2. Herausforderungen

- C vergleicht Texte nicht mit `==`; die Zeichen mussten einzeln verglichen werden. Dabei musste auch geprüft werden, ob beide Texte gleich lang sind.
- Die Antwort musste in ein eigenes Zeichen-Array eingelesen werden. Anfangs waren der `scanf`-Aufruf und die Position der Eingabe in der Schleife nicht richtig.
- Die Antwortprüfung sollte Gross- und Kleinschreibung ignorieren. Da nur `stdio.h` verwendet werden darf, konnte `tolower` aus `ctype.h` nicht eingesetzt werden.
- Der Zähler für richtige Antworten darf nur bei einer richtigen Antwort erhöht werden.

### 3. Lösungsansätze

- `sameAnswers` vergleicht Eingabe und Lösung Zeichen für Zeichen und prüft am Ende, ob beide Texte gleichzeitig enden.
- `lowerCase` wandelt normale englische Grossbuchstaben in Kleinbuchstaben um. `sameAnswers` wendet die Umwandlung auf beide Zeichen an, bevor sie verglichen werden.
- `showVocabulary` durchläuft die Vokabel-Arrays mit einer Schleife und gibt die Paare aus.
- `vocabularyCheck` fragt die deutschen Wörter ab, liest die englische Antwort in ein begrenztes Zeichen-Array ein und ruft `sameAnswers` auf. Der Zähler wird nur im Zweig für richtige Antworten erhöht.

### 4. Ergebnisse

- Drei deutsche und englische Vokabelpaare sind in Arrays gespeichert.
- `showVocabulary` und `vocabularyCheck` sind implementiert und über die Menüpunkte 1 und 2 aufrufbar.
- `sameAnswers` wurde zunächst mit gleichen, unterschiedlichen und unterschiedlich langen Texten geprüft. Die Erweiterung für Gross- und Kleinschreibung wurde danach eingebaut; ihre Tests und eine systematische Testreihe für den gesamten Vokabeltest sind noch zu dokumentieren.
- CSV-Speicherung, neue Vokabeln zur Laufzeit, Wiederholung falscher Antworten und adaptive Auswahl sind noch nicht umgesetzt.

**Unterstützung:** ChatGPT half beim Erklären des Zeichenvergleichs und der Gross-/Kleinschreibung, gab Codegerüste und Beispiele für Hilfsfunktionen und prüfte Codeänderungen. Die vorgeschlagenen Teile wurden in den eigenen Programmstand übernommen und angepasst. Die Nutzung KI-generierter Beispiele muss weiterhin mit den Kursvorgaben und der Lehrperson abgeglichen werden.

## Eintrag 3 – Vokabeln zur Laufzeit hinzufügen und heutiges Coaching

**Datum:** 10.12.2026  
**Zeitraum:** 05.12.–10.12.2026  
**Coaching-Termin:** 10.12.2026  

### 1. Planung

Die Vokabelverwaltung sollte erweitert werden, damit während der Programmausführung neue deutsche und englische Wörter eingegeben und anschließend angezeigt werden können. Beim heutigen Coaching soll der aktuelle Stand besprochen und das weitere Vorgehen festgelegt werden.

### 2. Herausforderungen

- Die Funktion zum Hinzufügen muss wissen, wie viele Vokabeln bereits gespeichert sind und ob im Array noch Platz ist.
- Die Anzahl der gespeicherten Vokabeln muss in `main` aktualisiert werden, damit die Anzeige und der Vokabeltest auch die neuen Einträge berücksichtigen.
- Beim Einsatz eines Pointers war zu unterscheiden, ob der Pointer selbst oder der Wert an seiner Adresse verändert wird.

### 3. Lösungsansätze

- `addVocabulary` erhält die Arrays, einen Pointer auf die aktuelle Anzahl und die maximale Kapazität.
- Vor dem Einlesen wird geprüft, ob die Kapazität erreicht ist. Das neue deutsche und englische Wort werden an derselben nächsten freien Position abgelegt.
- Mit `(*amount)++` wird nach erfolgreicher Eingabe die Anzahl an der ursprünglichen Variable in `main` erhöht. Die Klammern stellen sicher, dass der Wert und nicht die Pointer-Adresse erhöht wird.

### 4. Ergebnisse

- Die Funktion `addVocabulary` und der Menüpunkt zum Hinzufügen neuer Vokabeln wurden umgesetzt.
- Ein neu eingegebenes Vokabelpaar erscheint anschließend in der Vokabelliste.
- Die Wiederholung falsch beantworteter Wörter ist als nächster Umsetzungsschritt vorgesehen. CSV-Speicherung und adaptive Auswahl sind weiterhin offen.
- Inhalt und Rückmeldungen des heutigen Coachings werden nach dem Termin ergänzt.

**Unterstützung:** ChatGPT erklärte die Pointer-Übergabe, half beim Korrigieren der Kapazitätsprüfung und zeigte eine mögliche Umsetzung der Funktion. Die Nutzung dieser Unterstützung und der Beispielteile muss mit den Kursvorgaben und der Lehrperson abgeglichen werden.

## Eintrag 4 – Eingabeprüfung: nur Buchstaben erlaubt

**Datum:** 17.12.2026  
**Zeitraum:** 11.12.–17.12.2026  

### 1. Planung

Die Eingabe neuer Vokabeln sollte abgesichert werden, damit keine Ziffern oder Sonderzeichen gespeichert werden können. Die Lösung sollte ohne zusätzliche Bibliotheken (nur `stdio.h`) auskommen. Außerdem sollten offene Verständnisfragen zu `for(;;)`, Rückgabewerten, `scanf` und `static` geklärt werden.

### 2. Herausforderungen

- Unklar war, was `for(;;)` bedeutet und wann `return 0`, `return 1` und `return -1` verwendet werden. Bei Erfolg/Fehler-Funktionen und `main` bedeutet `0` Erfolg, bei Ja/Nein-Funktionen bedeutet `0` falsch und `1` wahr.
- `scanf(...) != 1` blieb unverständlich: `scanf` gibt die Anzahl erfolgreich eingelesener Werte zurück, der Vergleich erkennt also fehlgeschlagenes Einlesen.
- `%39s` nimmt auch Ziffern und Sonderzeichen an, sie wurden daher nicht als Fehler erkannt.
- Ohne `ctype.h` konnte `isdigit` nicht verwendet werden.
- Ein reines Ziffernverbot ließ weiterhin Punkte und andere Sonderzeichen zu. Ein reines Buchstabenverbot lehnt aber deutsche Umlaute ab.
- Die Abfrage in `vocabularyCheck` las die Antwort noch ohne Prüfung ein. Hilfsfunktionen müssen im Code oberhalb ihrer Verwendung stehen.

### 3. Lösungsansätze

- Zuerst wurde `containsDigit` mit dem ASCII-Bereichsvergleich `text[i] >= '0' && text[i] <= '9'` umgesetzt. Weil das Sonderzeichen nicht abdeckt, wurde die Logik umgedreht.
- `onlyLetters` erlaubt nur Zeichen, die Klein- oder Großbuchstaben (`a`–`z`, `A`–`Z`) sind. Umlaute werden als UTF-8-Bytes mit Wert über 127 zugelassen. Der Cast `(unsigned char)` ist nötig, weil `char` sonst negative Werte haben kann und der Vergleich nie zutreffen würde.
- `readWord` liest ein Wort mit `scanf("%39s", ...)` ein und fragt in einer Endlosschleife `for(;;)` so lange nach, bis `onlyLetters` die Eingabe akzeptiert. Nur wenn das Einlesen selbst scheitert, gibt sie `0` zurück.
- `addVocabulary` und `vocabularyCheck` verwenden jetzt beide `readWord`. Dadurch ist die Prüfung an einer Stelle gepflegt und doppelter Code entfällt.
- `onlyLetters` und `readWord` sind `static`, da sie nur interne Hilfsfunktionen in `vocabulary.c` sind. Die `vocabulary.h` blieb daher unverändert.

### 4. Ergebnisse

- Beim Hinzufügen neuer Vokabeln und bei der Antwort im Vokabeltest werden Ziffern und Sonderzeichen abgelehnt, der Benutzer wird erneut gefragt.
- `checkStrings` (Vergleich ohne Beachtung der Groß-/Kleinschreibung) wurde auf Logik und Randfälle (kürzere und längere Lösung) geprüft und als korrekt eingestuft.
- Offen: Eine systematische Testreihe (Ziffern, Punkte, Umlaute, leere Eingabe, zu lange Wörter) ist noch zu dokumentieren. Die feste Zahl `39` in `%39s` hängt von `MAX_WORD` ab und muss bei Änderungen angepasst werden. Der Dateiname `strings.h` könnte mit der Standard-Header-Datei `<strings.h>` verwechselt werden und sollte eventuell umbenannt werden.
- Wiederholung falscher Antworten, CSV-Speicherung und adaptive Auswahl sind weiterhin nicht umgesetzt.
- Inhalt und Rückmeldungen des Coachings vom 10.12. noch ergänzen.

**Unterstützung:** Claude (Anthropic) erklärte `for(;;)`, Rückgabewerte, `scanf`, `unsigned char` und `static`, schlug die Lösung mit `onlyLetters` und `readWord` vor und lieferte die angepasste Datei `vocabulary.c`. Die Nutzung dieser Unterstützung und der Beispielteile muss weiterhin mit den Kursvorgaben und der Lehrperson abgeglichen werden.
