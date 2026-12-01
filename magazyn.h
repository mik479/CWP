#ifndef MAGAZYN_H
#define MAGAZYN_H

#define MAX_NAZWA          50  /* maksymalna dlugosc nazwy czesci */
#define MAX_CZESCI         100 /* maksymalna liczba czesci w magazynie */
#define MAX_RUCHOW         200 /* maksymalna liczba dostaw/zakupow w sesji */

/* Struktura opisujaca pojedyncza czesc w magazynie */
typedef struct {
    char nazwa[MAX_NAZWA];
    int  ilosc;
    char lokalizacja;        /* 'A', 'B' albo 'C' */
} Czesc;

/* Struktura opisujaca pojedynczy ruch towaru (dostawe lub zakup) */
typedef struct {
    char nazwa[MAX_NAZWA];
    int  ilosc;
} Ruch;

/* --- funkcje pomocnicze wczytywania danych --- */
int  wczytaj_liczbe(const char *komunikat);
void wczytaj_tekst(const char *komunikat, char *bufor, int rozmiar);

/* --- modul magazyn.c: operacje dla pracownika --- */
void dodaj_czesc(Czesc *magazyn, int *liczba_czesci,
                 Ruch *dostawy, int *liczba_dostaw);
void usun_czesc(Czesc *magazyn, int *liczba_czesci,
                Ruch *zakupy, int *liczba_zakupow);
void wyszukaj_czesc(const Czesc *magazyn, int liczba_czesci);
void sortuj_magazyn(Czesc *magazyn, int liczba_czesci);
void pokaz_magazyn(const Czesc *magazyn, int liczba_czesci);
int  znajdz_indeks(const Czesc *magazyn, int liczba_czesci, const char *nazwa);

#endif /* MAGAZYN_H */

