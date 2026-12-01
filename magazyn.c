/* magazyn.c - modul magazynu: operacje dostepne pracownikowi
   (dodawanie, usuwanie, wyszukiwanie, sortowanie, wyswietlanie) */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "magazyn.h"

/* Wczytuje z klawiatury liczbe calkowita i usuwa reszte bufora.
   W razie bledu prosi o podanie liczby jeszcze raz. */
int wczytaj_liczbe(const char *komunikat)
{
    int wynik;
    int c;

    for (;;) {
        printf("%s", komunikat);
        if (scanf("%d", &wynik) == 1) {
            while ((c = getchar()) != '\n' && c != EOF) { /* czyszczenie bufora */ }
            return wynik;
        }
        while ((c = getchar()) != '\n' && c != EOF) { /* czyszczenie bufora */ }
        printf("Blad: podaj liczbe calkowita.\n");
    }
}

/* Wczytuje z klawiatury niepusty tekst do bufora i usuwa znak nowej linii */
void wczytaj_tekst(const char *komunikat, char *bufor, int rozmiar)
{
    int c;

    for (;;) {
        printf("%s", komunikat);
        if (fgets(bufor, rozmiar, stdin) != NULL) {
            size_t dl = strlen(bufor);
            if (dl > 0 && bufor[dl - 1] == '\n') {
                bufor[dl - 1] = '\0';
            } else {
                while ((c = getchar()) != '\n' && c != EOF) { /* usuniecie nadmiaru */ }
            }
            if (strlen(bufor) > 0) {
                return;
            }
        }
        printf("Blad: podaj niepusty tekst.\n");
    }
}

/* Zamienia litery napisu na male (do porownan bez rozrodnosci wielkosci liter) */
static void na_male_litery(const char *zrodlo, char *cel, int rozmiar)
{
    int i;
    for (i = 0; i < rozmiar - 1 && zrodlo[i] != '\0'; i++) {
        cel[i] = (char)tolower((unsigned char)zrodlo[i]);
    }
    cel[i] = '\0';
}

/* Wyszukiwanie liniowe: zwraca indeks czesci o podanej nazwie albo -1 */
int znajdz_indeks(const Czesc *magazyn, int liczba_czesci, const char *nazwa)
{
    int i;
    for (i = 0; i < liczba_czesci; i++) {
        if (strcmp(magazyn[i].nazwa, nazwa) == 0) {
            return i;
        }
    }
    return -1;
}

/* Dodawanie: in [nazwa, ilosc, gdzie], out odnowiony magazyn */
void dodaj_czesc(Czesc *magazyn, int *liczba_czesci,
                 Ruch *dostawy, int *liczba_dostaw)
{
    char nazwa[MAX_NAZWA];
    char lokalizacja[10];
    int ilosc;
    int idx;

    if (*liczba_czesci >= MAX_CZESCI) {
        printf("Magazyn jest pelny - nie mozna dodac nowej czesci.\n");
        return;
    }

    wczytaj_tekst("Podaj nazwe czesci: ", nazwa, MAX_NAZWA);

    for (;;) {
        wczytaj_tekst("Podaj lokalizacje (A/B/C): ", lokalizacja, sizeof(lokalizacja));
        lokalizacja[0] = (char)toupper((unsigned char)lokalizacja[0]);
        lokalizacja[1] = '\0';
        if (lokalizacja[0] == 'A' || lokalizacja[0] == 'B' || lokalizacja[0] == 'C') {
            break;
        }
        printf("Blad: dozwolone lokalizacje to A, B albo C.\n");
    }

    do {
        ilosc = wczytaj_liczbe("Podaj ilosc: ");
        if (ilosc <= 0) {
            printf("Blad: ilosc musi byc wieksza od zera.\n");
        }
    } while (ilosc <= 0);

    idx = znajdz_indeks(magazyn, *liczba_czesci, nazwa);
    if (idx >= 0) {
        magazyn[idx].ilosc += ilosc;
        magazyn[idx].lokalizacja = lokalizacja[0];
        printf("Czesc juz istniala - zwiekszono ilosc o %d (razem %d).\n",
               ilosc, magazyn[idx].ilosc);
    } else {
        strncpy(magazyn[*liczba_czesci].nazwa, nazwa, MAX_NAZWA);
        magazyn[*liczba_czesci].ilosc = ilosc;
        magazyn[*liczba_czesci].lokalizacja = lokalizacja[0];
        (*liczba_czesci)++;
        printf("Dodano nowa czesc \"%s\" (%d szt., lokalizacja %c).\n",
               nazwa, ilosc, lokalizacja[0]);
    }

    /* zapis dostawy do listy ruchow (do zliczania przez administratora) */
    if (*liczba_dostaw < MAX_RUCHOW) {
        strncpy(dostawy[*liczba_dostaw].nazwa, nazwa, MAX_NAZWA);
        dostawy[*liczba_dostaw].ilosc = ilosc;
        (*liczba_dostaw)++;
    }
}

/* Usuwanie: in [nazwa, ilosc, gdzie], out odnowiony magazyn */
void usun_czesc(Czesc *magazyn, int *liczba_czesci,
                Ruch *zakupy, int *liczba_zakupow)
{
    char nazwa[MAX_NAZWA];
    int ilosc;
    int idx;
    int i;

    wczytaj_tekst("Podaj nazwe czesci do usuniecia: ", nazwa, MAX_NAZWA);

    idx = znajdz_indeks(magazyn, *liczba_czesci, nazwa);
    if (idx < 0) {
        printf("Blad: czesc \"%s\" nie wystepuje w magazynie.\n", nazwa);
        return;
    }

    do {
        ilosc = wczytaj_liczbe("Podaj ilosc do usuniecia: ");
        if (ilosc <= 0) {
            printf("Blad: ilosc musi byc wieksza od zera.\n");
        } else if (ilosc > magazyn[idx].ilosc) {
            printf("Blad: w magazynie jest tylko %d szt. czesci \"%s\".\n",
                   magazyn[idx].ilosc, magazyn[idx].nazwa);
        }
    } while (ilosc <= 0 || ilosc > magazyn[idx].ilosc);

    magazyn[idx].ilosc -= ilosc;
    printf("Usunieto %d szt. czesci \"%s\".\n", ilosc, magazyn[idx].nazwa);

    if (magazyn[idx].ilosc == 0) {
        for (i = idx; i < *liczba_czesci - 1; i++) {
            magazyn[i] = magazyn[i + 1];
        }
        (*liczba_czesci)--;
        printf("Czesc \"%s\" zostala calkowicie wycofana z magazynu.\n", nazwa);
    }

    /* zapis zakupu do listy ruchow (do zliczania przez administratora) */
    if (*liczba_zakupow < MAX_RUCHOW) {
        strncpy(zakupy[*liczba_zakupow].nazwa, nazwa, MAX_NAZWA);
        zakupy[*liczba_zakupow].ilosc = ilosc;
        (*liczba_zakupow)++;
    }
}

/* Wyszukiwanie: in [nazwa], out [ilosc, gdzie] */
void wyszukaj_czesc(const Czesc *magazyn, int liczba_czesci)
{
    char wzorzec[MAX_NAZWA];
    char wzorzec_male[MAX_NAZWA];
    char nazwa_male[MAX_NAZWA];
    int i;
    int trafienia = 0;

    wczytaj_tekst("Podaj szukana nazwe lub jej fragment: ", wzorzec, MAX_NAZWA);
    na_male_litery(wzorzec, wzorzec_male, MAX_NAZWA);

    for (i = 0; i < liczba_czesci; i++) {
        na_male_litery(magazyn[i].nazwa, nazwa_male, MAX_NAZWA);
        if (strstr(nazwa_male, wzorzec_male) != NULL) {
            printf("Znaleziono: %-30s ilosc: %6d  lokalizacja: %c\n",
                   magazyn[i].nazwa, magazyn[i].ilosc, magazyn[i].lokalizacja);
            trafienia++;
        }
    }

    if (trafienia == 0) {
        printf("Nie znaleziono czesci pasujacych do \"%s\".\n", wzorzec);
    } else {
        printf("Liczba znalezionych czesci: %d\n", trafienia);
    }
}

/* Sortowanie: in magazyn, out odnowiony magazyn.
   Sortowanie przez wstawianie alfabetycznie wedlug nazw. */
void sortuj_magazyn(Czesc *magazyn, int liczba_czesci)
{
    int i, j;
    Czesc klucz;

    for (i = 1; i < liczba_czesci; i++) {
        klucz = magazyn[i];
        j = i - 1;
        while (j >= 0 && strcmp(magazyn[j].nazwa, klucz.nazwa) > 0) {
            magazyn[j + 1] = magazyn[j];
            j--;
        }
        magazyn[j + 1] = klucz;
    }
    printf("Magazyn posortowano alfabetycznie wedlug nazw.\n");
    pokaz_magazyn(magazyn, liczba_czesci);
}

/* Wyswietlenie calego magazynu */
void pokaz_magazyn(const Czesc *magazyn, int liczba_czesci)
{
    int i;

    if (liczba_czesci == 0) {
        printf("Magazyn jest pusty.\n");
        return;
    }

    printf("%-30s | %8s | lokalizacja\n", "Nazwa", "Ilosc");
    printf("---------------------------------------------------------------\n");
    for (i = 0; i < liczba_czesci; i++) {
        printf("%-30s | %8d | %c\n",
               magazyn[i].nazwa, magazyn[i].ilosc, magazyn[i].lokalizacja);
    }
}

