# CWP
# System zarządzania magazynem części

## Autorzy
- M. Zubkov
- F. Fraczek
- F. Dziadosz

## Cel projektu
Przygotowanie systemu zarządzania magazynem części samochodowych

## Planowane funkcjonalności
Dla pracownika:
- dodawanie (in: [nazwa, ilość, gdzie] out: odnowiony magazyn)
- usuwanie (in: [nazwa, ilość, gdzie] out: odnowiony magazyn)
- wyszukiwanie (in: [nazwa] out: [ilość, gdzie])
- sortowanie (in: magazyn out: odnowiony magazyn)

Dla administratora:
- zliczanie artykułów (dostarczone, zakupione, obecny stan) (in: [nazwa, magazyn, lista dostaw, lista zakupów] out: ilość)
- pilnowanie ilości towarow w magazynie i informowanie o wyczerpaniu (in: [nazwa, lista minimalnych ilości, magazyn] out: lista dostaw)
- monitorowanie ilości pracownikow (in: [ilość pracowników, lista dostaw, lista zakupów, wydajność pracownika] out: instrukcja - dodać/usunąć pracownika)

Struktura magazynu:
-----| części budowy technicznej
     |-----|A
     |-----|B
     |-----|C
-----| części obudowy
     |-----|A
     |-----|B
     |-----|C


## Podział na moduły

- obsługa menu/logowanie do systemu
- konto administratora
- konto pracownika

- dodawanie
- usuwanie
- wyszukiwanie
- sortowanie
- zliczanie

## Podział pracy

- zliczanie - F. D.
- dodawanie, usuwanie - F. F.
- wyszukiwanie, sortowanie - M. Z.


## Stan projektu
Rozpoczęty...
