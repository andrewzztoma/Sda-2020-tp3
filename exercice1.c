#include "exercice1.h"

Liste listenouv(){
    Liste l ;
    l.queue = NULL;
    l.tete = NULL;
    return l;
}

Nat longeur(Liste l){
    Nat longeur = 0;
    if (l.tete == NULL)
    {
        return longeur;
    }
    else{
    Element* courant =l.tete;
    do
    {
        longeur++;
        courant = courant->suiv;
    } while (courant!=l.tete);
    return longeur;
    }
}

Liste insert(Liste l, Nat i, Produit p) {

    if (l.tete == NULL) {
        if (i != 0) {
            return l;
        }

        Element *e = MALLOC(Element);
        e->p = p;
        e->suiv = e;
        e->pred = e;
        l.tete = e;
        l.queue = e;
        return l;
    }
    Element *cour = l.tete;
    do {
        if (cour->p.id == p.id) {
            return l;
        }
        cour = cour->suiv;
    } while (cour != l.tete);

    Nat n = longueur(l);  

    Element *e = MALLOC(Element);
    e->p = p;

    if (i == 0) {
        e->suiv = l.tete;
        e->pred = l.queue;
        l.tete->pred = e;
        l.queue->suiv = e;
        l.tete = e;
        return l;
    }
    if (i == n) {
        e->suiv = l.tete;
        e->pred = l.queue;
        l.queue->suiv = e;
        l.tete->pred = e;
        l.queue = e;
        return l;
    }

    cour = l.tete;
    Nat pos = 0;
    while (pos < i) {
        cour = cour->suiv;
        pos++;
    }
    Element *before = cour->pred;

    e->suiv = cour;
    e->pred = before;
    before->suiv = e;
    cour->pred = e;

    return l;
}
Liste promotion(Liste l, Nat n) {//liste non vide 

    Element *cour = l.tete;
    do {
        if (cour->p.prix > n) {
            cour->p.prix -= n;
        } else {
            cour->p.prix = 0;
        }
        cour = cour->suiv;
    } while (cour != l.tete);

    return l;
}

Liste suppr_by_id(Liste l , Nat id ){ //liste non vide et id valid 
    Nat n = longeur(l);
    if (n==1 && l.tete->p.id == id)
    {
        FREE(l.tete);
        return listenouv();
    }
    
    Element* courant = l.tete;

    for (int i = 0; i < n; i++)
    {
        if (courant->p.id == id)
        {
            Element *prev = courant->pred;
            Element *next = courant->suiv;
            prev->suiv=next;
            next->pred=prev;
            if (courant==l.tete)
            {
                l.tete=next;
            }
            if (courant==l.queue)
            {
                l.queue=prev;
            }
            FREE(courant);
            return l;
        }
        courant=courant->suiv;
        
    }
    return l;

}
Liste switch_pos(Liste l , Nat i , Nat j ){ // longeur(l) > 2 et i, j valides
    if (i == j) {
        return l;
    }

    // On force i < j pour simplifier les cas
    if (i > j) {
        Nat tmp = i;
        i = j;
        j = tmp;
    }

    Element *e_i = l.tete;
    Element *e_j = l.tete;

    // trouver e_i (position i)
    Nat k = i;
    while (k > 0) {
        e_i = e_i->suiv;
        k--;
    }

    // trouver e_j (position j)
    k = j;
    while (k > 0) {
        e_j = e_j->suiv;
        k--;
    }

    Element *pi = e_i->pred;
    Element *si = e_i->suiv;
    Element *pj = e_j->pred;
    Element *sj = e_j->suiv;

    // CAS 1 : voisins dans l’ordre e_i -> e_j
    if (e_i->suiv == e_j) {
        pi->suiv = e_j;
        e_j->pred = pi;

        e_j->suiv = e_i;
        e_i->pred = e_j;

        e_i->suiv = sj;
        sj->pred = e_i;
    }
    // CAS général (pas voisins)
    else {
        // raccrocher e_j à la place de e_i
        pi->suiv = e_j;
        e_j->pred = pi;
        e_j->suiv = si;
        si->pred = e_j;

        // raccrocher e_i à la place de e_j
        pj->suiv = e_i;
        e_i->pred = pj;
        e_i->suiv = sj;
        sj->pred = e_i;
    }

    // mise à jour tete / queue
    if (l.tete == e_i) l.tete = e_j;
    else if (l.tete == e_j) l.tete = e_i;

    if (l.queue == e_i) l.queue = e_j;
    else if (l.queue == e_j) l.queue = e_i;

    return l;
}