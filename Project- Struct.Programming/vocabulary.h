#ifndef VOCABULARY_H
#define VOCABULARY_H

#define MAX_WORD 40
#define MAX_VOCAB 50

typedef struct {
    char german[MAX_WORD];
    char english[MAX_WORD];
} Vocabulary;

void showVocabulary(const Vocabulary list[], int amount);
void vocabularyCheck(const Vocabulary list[], int amount);
void addVocabulary(Vocabulary list[], int *amount, int capacity);

#endif