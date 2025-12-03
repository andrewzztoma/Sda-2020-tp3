#ifndef EXERCICE1_H
#define EXERCICE1_H

#include "base.h"

typedef struct {
    Nat id;
    Nat prix;
} Produit;

typedef struct element {
    Produit p;
    struct element *suiv;
    struct element *pred;
} Element;

typedef struct {
    Element *tete;
    Element *queue;
} Liste;

Liste listenouv();
Liste insert(Liste L, Nat i, Produit p);
Liste promotion(Liste L, Nat n);
Liste suppr_by_id(Liste L, Nat id);
Liste switch_pos(Liste L, Nat i, Nat j);
Bool est_trie(Liste L);
Liste trier(Liste L);

#endif