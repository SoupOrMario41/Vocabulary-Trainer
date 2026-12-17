#ifndef VOCABULARY_H   // Include-Guard: Header nur einmal einbinden
#define VOCABULARY_H

#define MAX_WORD 40    // maximale Laenge eines Wortes (inklusive '\0')
#define MAX_VOCAB 50   // maximale Anzahl an Vokabelpaaren

// Ein Vokabelpaar: deutsches Wort und englische Übersetzung
typedef struct {
    char german[MAX_WORD];
    char english[MAX_WORD];
} Vocabulary;

// Zeigt alle gespeicherten Vokabelpaare an
void showVocabulary(const Vocabulary list[], int amount);

// Fragt alle Vokabeln ab und zählt die richtigen Antworten
void vocabularyCheck(const Vocabulary list[], int amount);

// Fügt ein Vokabelpaar hinzu und erhöht die Anzahl
void addVocabulary(Vocabulary list[], int *amount, int capacity);

#endif