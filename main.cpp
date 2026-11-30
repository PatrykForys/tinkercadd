
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>


LiquidCrystal_I2C lcd(0x27, 16, 2);

#define WIERSZE 4
#define KOLUMNY 4

char klawisze[WIERSZE][KOLUMNY] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte pinyWierszy[WIERSZE] = {9, 8, 7, 6};
byte pinyKolumn[KOLUMNY] = {5, 4, 3, 2};

Keypad klawiatura = Keypad(
  makeKeymap(klawisze),
  pinyWierszy,
  pinyKolumn,
  WIERSZE,
  KOLUMNY
);

#define GOTOWA 0
#define ODLiczanie 1
#define ROBIENIE_ZDJECIA 2
#define DRUKOWANIE 3
#define ZAKONCZONA 4
#define BRAK_ZDJECIA 5

int stan = GOTOWA;

// ZMIENNE
unsigned long czasStart = 0;

int poprzednieOdliczanie = 0;

bool czyJestZdjecie = false;


void setup() {
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("FOTOBUDKA");
  lcd.setCursor(0, 1);
  lcd.print("BlochFoto");

  pokazMenu();
}


void loop() {

  unsigned long teraz = millis();

  char przycisk = klawiatura.getKey();

  switch (stan) {

    // MENU GLOWNE
    case GOTOWA:

      if (przycisk == '1') {

        stan = ODLiczanie;

        czasStart = teraz;
        poprzednieOdliczanie = 0;

        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Przygotuj sie!");
      }

      else if (przycisk == '2') {

        if (czyJestZdjecie) {

          stan = DRUKOWANIE;
          czasStart = teraz;

          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("Drukowanie");
          lcd.setCursor(0, 1);
          lcd.print("zdjecia...");

        }
        else {

          stan = BRAK_ZDJECIA;
          czasStart = teraz;

          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("Brak zdjecia!");
          lcd.setCursor(0, 1);
          lcd.print("Wybierz 1");
        }
      }

      break;


    // ODLiCZANIE
    case ODLiczanie:

      if (teraz - czasStart < 5000) {

        int pozostalo = 5 - (teraz - czasStart) / 1000;

        if (pozostalo != poprzednieOdliczanie) {

          poprzednieOdliczanie = pozostalo;

          lcd.setCursor(0, 1);
          lcd.print("Zdjecie za ");
          lcd.print(pozostalo);
          lcd.print("  ");
        }
      }
      else {

        stan = ROBIENIE_ZDJECIA;
        czasStart = teraz;

        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Robienie");
        lcd.setCursor(0, 1);
        lcd.print("zdjecia...");
      }

      break;


    // ROBIENIE ZDJECIA
    case ROBIENIE_ZDJECIA:

      if (teraz - czasStart >= 2000) {

        czyJestZdjecie = true;

        stan = DRUKOWANIE;
        czasStart = teraz;

        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Drukowanie");
        lcd.setCursor(0, 1);
        lcd.print("zdjecia...");
      }

      break;


    // DRUKOWANIE
    case DRUKOWANIE:

      if (teraz - czasStart >= 5000) {

        stan = ZAKONCZONA;
        czasStart = teraz;

        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Zdjecie gotowe!");
        lcd.setCursor(0, 1);
        lcd.print("Odbierz wydruk");
      }

      break;


    // ZAKONCZENIE
    case ZAKONCZONA:

      if (teraz - czasStart >= 3000) {

        stan = GOTOWA;
        pokazMenu();
      }

      break;


    // BRAK ZDJECIA
    case BRAK_ZDJECIA:

      if (teraz - czasStart >= 2000) {

        stan = GOTOWA;
        pokazMenu();
      }

      break;
  }
}


// FUNKCJA MENU
void pokazMenu() {

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("FOTOBUDKA");

  lcd.setCursor(0, 1);
  lcd.print("1-Zdjecie 2-Druk");
}
