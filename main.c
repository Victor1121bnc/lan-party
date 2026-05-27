#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct Jucator {
    char nume[100];
    int puncte;
} Jucator;

typedef struct Echipa {
    char nume[200];
    int nrjucatori;
    int totalpuncte;
    Jucator *jucatori;
} Echipa;

typedef struct Nod {
    Echipa echipa;
    struct Nod *next;
} Nod;

typedef struct Meci {
    Echipa echipa1;
    Echipa echipa2;
    struct Meci *next;
} Meci;


void adaugaInceput(Nod **cap, Echipa e) {
    Nod *n = malloc(sizeof(Nod));
    n->echipa = e;
    n->next = *cap;
    *cap = n;
}

void adaugaSfarsit(Nod **cap, Echipa e) {
    Nod *n = malloc(sizeof(Nod));
    n->echipa = e;
    n->next = NULL;
    if (!*cap) { *cap = n; return; }
    Nod *coada = *cap;
    while (coada->next) coada = coada->next;
    coada->next = n;
}

int marimeLista(Nod *cap) {
    int c = 0;
    while (cap) { c++; cap = cap->next; }
    return c;
}

int putereaDoi(int n) {
    int p = 1;
    while (p * 2 <= n) p *= 2;
    return p;
}

int scorMaiMic(Echipa a, Echipa b) {
    return (long long)a.totalpuncte * b.nrjucatori < (long long)b.totalpuncte * a.nrjucatori;
}

int scorEgal(Echipa a, Echipa b) {
    return (long long)a.totalpuncte * b.nrjucatori == (long long)b.totalpuncte * a.nrjucatori;
}

void eliminaMinim(Nod **cap) {
    if (!*cap) return;
    Nod *nodMin = *cap, *coada = (*cap)->next;
    while (coada) {
        if (scorMaiMic(coada->echipa, nodMin->echipa)) nodMin = coada;
        coada = coada->next;
    }
    Nod *prev = NULL;
    coada = *cap;
    while (coada) {
        if (scorEgal(coada->echipa, nodMin->echipa)) {
            if (!prev) *cap = coada->next;
            else prev->next = coada->next;
            free(coada->echipa.jucatori);
            free(coada);
            return;
        }
        prev = coada;
        coada = coada->next;
    }
}

int citesteLinieNevida(FILE *f, char *linie, int size) {
    while (fgets(linie, size, f)) {
        linie[strcspn(linie, "\n")] = 0;
        linie[strcspn(linie, "\r")] = 0;
        int len = strlen(linie);
        while (len > 0 && linie[len-1] == ' ') linie[--len] = 0;
        if (len > 0) return 1;
    }
    return 0;
}


void adaugaMeci(Meci **cap, Echipa e1, Echipa e2) {
    Meci *m = malloc(sizeof(Meci));
    m->echipa1 = e1;
    m->echipa2 = e2;
    m->next = NULL;
    if (!*cap) { *cap = m; return; }
    Meci *coada = *cap;
    while (coada->next) coada = coada->next;
    coada->next = m;
}


void push(Nod **varf, Echipa e) {
    adaugaInceput(varf, e);
}

Echipa pop(Nod **varf) {
    Echipa e = (*varf)->echipa;
    Nod *tmp = *varf;
    *varf = (*varf)->next;
    free(tmp);
    return e;
}


double scorEchipa(Echipa e) {
    return (double)e.totalpuncte / e.nrjucatori;
}

Echipa actualizeazaScor(Echipa e) {
    for (int i = 0; i < e.nrjucatori; i++) {
        e.jucatori[i].puncte++;
    }
    e.totalpuncte += e.nrjucatori;
    return e;
}

Echipa castigator(Echipa e1, Echipa e2) {
    if (scorMaiMic(e2, e1)) return e1;
    return e2;
}



typedef struct NodBST {
    Echipa echipa;
    struct NodBST *stanga;
    struct NodBST *dreapta;
} NodBST;

int bstMaiMic(Echipa a, Echipa b) {
    if ((long long)a.totalpuncte * b.nrjucatori != (long long)b.totalpuncte * a.nrjucatori)
        return (long long)a.totalpuncte * b.nrjucatori < (long long)b.totalpuncte * a.nrjucatori;
    return strcmp(a.nume, b.nume) < 0;
}

NodBST* inserareBST(NodBST *radacina, Echipa e) {
    if (!radacina) {
        NodBST *n = malloc(sizeof(NodBST));
        n->echipa = e;
        n->stanga = NULL;
        n->dreapta = NULL;
        return n;
    }
    if (bstMaiMic(e, radacina->echipa))
        radacina->stanga = inserareBST(radacina->stanga, e);
    else
        radacina->dreapta = inserareBST(radacina->dreapta, e);
    return radacina;
}

void parcurgereDescresc(NodBST *radacina, FILE *fout) {
    if (!radacina) return;
    parcurgereDescresc(radacina->dreapta, fout);
    fprintf(fout, "%-33s -  %.2f\n", radacina->echipa.nume, (double)radacina->echipa.totalpuncte / radacina->echipa.nrjucatori);
    parcurgereDescresc(radacina->stanga, fout);
}

void elibereazaBST(NodBST *radacina) {
    if (!radacina) return;
    elibereazaBST(radacina->stanga);
    elibereazaBST(radacina->dreapta);
    free(radacina);
}

int main(int argc, char *argv[]) {
    if (argc < 4) { fprintf(stderr, "Folosire: %s c.in d.in out\n", argv[0]); return 1; }

    FILE *fc = fopen(argv[1], "r");
    if (!fc) { perror("c.in"); return 1; }
    int task, subtask, subtask3;
    fscanf(fc, "%d %d %d", &task, &subtask, &subtask3);
    fclose(fc);

    FILE *fd = fopen(argv[2], "r");
    if (!fd) { perror("d.in"); return 1; }

    int n; fscanf(fd, "%d", &n);
    char tmp[20]; fgets(tmp, sizeof(tmp), fd);

    Nod *cap = NULL;
    char linie[300];

    for (int i = 0; i < n; i++) {
        Echipa e;
        if (!citesteLinieNevida(fd, linie, sizeof(linie))) break;
        char *sp = strchr(linie, ' ');
        e.nrjucatori = atoi(linie);
        strncpy(e.nume, sp ? sp+1 : "", sizeof(e.nume)-1);
        e.nume[sizeof(e.nume)-1] = 0;
        e.jucatori = malloc(e.nrjucatori * sizeof(Jucator));
        e.totalpuncte = 0;
        for (int j = 0; j < e.nrjucatori; j++) {
            if (!citesteLinieNevida(fd, linie, sizeof(linie))) break;
            char *ls = strrchr(linie, ' ');
            if (ls) {
                e.jucatori[j].puncte = atoi(ls+1);
                e.totalpuncte += e.jucatori[j].puncte;
                *ls = 0;
                strncpy(e.jucatori[j].nume, linie, sizeof(e.jucatori[j].nume)-1);
                e.jucatori[j].nume[sizeof(e.jucatori[j].nume)-1] = 0;
            }
        }
        adaugaInceput(&cap, e);
    }
    fclose(fd);

    int tinta = putereaDoi(marimeLista(cap));
    while (marimeLista(cap) > tinta) eliminaMinim(&cap);

    FILE *fout = fopen(argv[3], "w");
    if (!fout) { perror("out"); return 1; }

    if (subtask == 0) {
        Nod *coada = cap;
        while (coada) {
            fprintf(fout, "%s\n", coada->echipa.nume);
            coada = coada->next;
        }
        fclose(fout);
        return 0;
    }


    Nod *coada = cap;
    while (coada) {
        fprintf(fout, "%s\n", coada->echipa.nume);
        coada = coada->next;
    }
    fprintf(fout, "\n");

    Nod *top8 = NULL;
    int nrEchipe = marimeLista(cap);
    int runda = 1;

    Meci *coadaMeciuri = NULL;
    coada = cap;
    while (coada && coada->next) {
        adaugaMeci(&coadaMeciuri, coada->echipa, coada->next->echipa);
        coada = coada->next->next;
    }

    while (nrEchipe > 1) {
        fprintf(fout, "--- ROUND NO:%d\n", runda);
        Meci *m = coadaMeciuri;
        while (m) {
            fprintf(fout, "%-32s - %32s\n", m->echipa1.nume, m->echipa2.nume);
            m = m->next;
        }
        fprintf(fout, "\n");

        Nod *stiva = NULL;
        m = coadaMeciuri;
        while (m) {
            Echipa castig = castigator(m->echipa1, m->echipa2);
            Echipa castigCopie = castig;
            castigCopie.jucatori = malloc(castig.nrjucatori * sizeof(Jucator));
            memcpy(castigCopie.jucatori, castig.jucatori, castig.nrjucatori * sizeof(Jucator));
            castigCopie = actualizeazaScor(castigCopie);
            push(&stiva, castigCopie);

            Meci *tmp2 = m;
            m = m->next;
            free(tmp2);
        }
        coadaMeciuri = NULL;
        nrEchipe /= 2;

        fprintf(fout, "WINNERS OF ROUND NO:%d\n", runda);
        Nod *s = stiva;
        while (s) {
            fprintf(fout, "%-33s -  %.2f\n", s->echipa.nume, scorEchipa(s->echipa));
            s = s->next;
        }
        if (nrEchipe > 1) fprintf(fout, "\n");

        if (nrEchipe == 8) {
            s = stiva;
            while (s) {
                adaugaSfarsit(&top8, s->echipa);
                s = s->next;
            }
        }

        Nod *coadaTemp = NULL;
        while (stiva) {
            Echipa e = pop(&stiva);
            adaugaSfarsit(&coadaTemp, e);
        }

        Nod *it = coadaTemp;
        while (it && it->next) {
            adaugaMeci(&coadaMeciuri, it->echipa, it->next->echipa);
            it = it->next->next;
        }

        while (coadaTemp) {
            Nod *tmp3 = coadaTemp;
            coadaTemp = coadaTemp->next;
            free(tmp3->echipa.jucatori);
            free(tmp3);
        }

        runda++;
    }

    if (subtask3 == 1) {
        NodBST *bst = NULL;
        Nod *it = top8;
        while (it) {
            bst = inserareBST(bst, it->echipa);
            it = it->next;
        }
        fprintf(fout, "\nTOP 8 TEAMS:\n");
        parcurgereDescresc(bst, fout);
        elibereazaBST(bst);
    }

    fclose(fout);

    while (cap) {
        Nod *tmp4 = cap;
        cap = cap->next;
        free(tmp4->echipa.jucatori);
        free(tmp4);
    }

    return 0;
}