# 📸 Fotobudka – BlochFoto

## Opis projektu

Projekt przedstawia symulację działania fotobudki wykorzystującej Arduino, wyświetlacz LCD 16x2 z interfejsem I2C oraz klawiaturę membranową 4x4.

Użytkownik może rozpocząć wykonywanie zdjęcia lub wybrać drukowanie wcześniej wykonanego zdjęcia. Cały proces jest kontrolowany przez maszynę stanów, która odpowiada za przechodzenie pomiędzy kolejnymi etapami pracy fotobudki.

Informacje o aktualnym stanie urządzenia oraz przebiegu operacji są wyświetlane na ekranie LCD.

## Wykorzystane komponenty

- Arduino
- Wyświetlacz LCD 16x2 I2C
- Klawiatura membranowa 4x4
- Przewody połączeniowe

## Podłączenie elementów

### Wyświetlacz LCD I2C

| Pin LCD | Pin Arduino |
|---|---|
| VCC | 5V |
| GND | GND |
| SDA | SDA |
| SCL | SCL |

Adres wyświetlacza: `0x27`.

### Klawiatura 4x4

| Element klawiatury | Pin Arduino |
|---|---|
| Wiersz 1 | 9 |
| Wiersz 2 | 8 |
| Wiersz 3 | 7 |
| Wiersz 4 | 6 |
| Kolumna 1 | 5 |
| Kolumna 2 | 4 |
| Kolumna 3 | 3 |
| Kolumna 4 | 2 |

## Obsługa urządzenia

Po uruchomieniu Arduino na wyświetlaczu pojawia się nazwa fotobudki **FOTOBUDKA – BlochFoto**.

Następnie użytkownik może wybrać jedną z dwóch opcji:

- **Przycisk 1 – Zdjęcie**
  - Rozpoczyna odliczanie 5 sekund.
  - Po zakończeniu odliczania następuje symulacja wykonywania zdjęcia trwająca 2 sekundy.
  - Zdjęcie zostaje oznaczone jako wykonane.
  - Automatycznie rozpoczyna się drukowanie.

- **Przycisk 2 – Drukowanie**
  - Jeżeli zdjęcie zostało wcześniej wykonane, rozpoczyna się drukowanie.
  - Jeżeli nie ma zdjęcia, wyświetlany jest komunikat „Brak zdjęcia!”.
  - Po zakończeniu drukowania wyświetlany jest komunikat „Zdjęcie gotowe! Odbierz wydruk”.

Po zakończeniu operacji fotobudka automatycznie wraca do menu głównego.

## Maszyna stanów

Program wykorzystuje maszynę stanów zdefiniowaną za pomocą instrukcji `#define`.

Wyróżniono następujące stany:

| Stan | Wartość | Opis |
|---|---:|---|
| `GOTOWA` | 0 | Urządzenie oczekuje na wybór użytkownika. |
| `ODLicZanie` | 1 | Odliczanie 5 sekund przed wykonaniem zdjęcia. |
| `ROBIENIE_ZDJECIA` | 2 | Symulacja wykonywania zdjęcia przez 2 sekundy. |
| `DRUKOWANIE` | 3 | Symulacja drukowania zdjęcia przez 5 sekund. |
| `ZAKONCZONA` | 4 | Wyświetlenie informacji o gotowym zdjęciu. |
| `BRAK_ZDJECIA` | 5 | Informacja o braku zdjęcia do wydrukowania. |

### Przejścia między stanami

1. `GOTOWA` → `ODLicZanie` – naciśnięcie przycisku 1.
2. `ODLicZanie` → `ROBIENIE_ZDJECIA` – po 5 sekundach.
3. `ROBIENIE_ZDJECIA` → `DRUKOWANIE` – po 2 sekundach.
4. `GOT