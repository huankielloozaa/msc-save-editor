# Format zapisu My Summer Car

Pliki zapisu z gry My Summer Car mają rozszerzenie `.txt`, ale nie są to normalne pliki tekstowe. W środku dane są zapisane w formie bajtów. Kiedy otworzymy taki plik w Notatniku, zobaczymy różne dziwne znaki, których nie da się normalnie odczytać. Dlatego trzeba analizować plik bajt po bajcie.

## Jak wygląda jeden rekord?

Każdy rekord składa się z kilku części:

1. Na początku jest znak `~`.
2. Potem znajduje się 1 bajt, który określa długość nazwy.
3. Następnie zapisana jest nazwa zmiennej, np. `PlayerMoney`.
4. Kolejne 4 bajty określają długość dalszej części rekordu.
5. Dalej znajduje się informacja o typie danych i sama wartość.
6. Na końcu znajduje się znak `{`.

Takie rekordy są zapisane jeden za drugim, bez żadnego dodatkowego nagłówka na początku pliku.

## Obsługiwane typy danych

W plikach można znaleźć różne rodzaje danych, ale na potrzeby naszego projektu zajmujemy się czterema podstawowymi:

| Typ | Początek (hex) | Jak zapisana jest wartość |
|---|---|---|
| bool | FF 9C 7C 4D AD | 1 bajt (0 lub 1) |
| int | FF 56 08 A8 E2 | 4 bajty |
| float | FF 6B D7 3E 6E | 4 bajty |
| string | FF EE F1 E9 FD | 1 bajt długości i tekst |

Na razie program obsługuje tylko te cztery typy. Reszty danych, takich jak kolory, pozycje, tablice czy słowniki, nie zmieniamy. Dzięki temu jest mniejsze ryzyko, że coś zepsujemy w pliku zapisu.

## Kilka ważnych rzeczy

Liczby są zapisane w formacie little-endian. Oznacza to, że najpierw zapisany jest najmniej znaczący bajt.

Przy zmianie tekstu trzeba pamiętać, że może on mieć inną długość niż poprzedni. Przykładowo, jeśli zmienimy imię gracza, musimy też odpowiednio zmienić długość rekordu.

Przykład: `PlayerMoney` to zmienna przechowująca pieniądze gracza. Jest ona typu float. Bajty `00 80 3B 45` oznaczają wartość `3000.0`.

## Testowanie parsera

Parser został przetestowany na 6 plikach zapisu. Wszystkie udało się poprawnie odczytać, a po ponownym zapisaniu otrzymaliśmy dokładnie takie same pliki jak oryginalne.

Dzięki temu wiemy, że odczytywanie i zapisywanie działa poprawnie i nie zmienia przy okazji innych danych, których nie chcemy edytować.