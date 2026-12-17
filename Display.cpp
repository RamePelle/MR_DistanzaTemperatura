// =====================================================================
//  Display.cpp  -  Codice del modulo display LCD 16x2 con adattatore I2C
// =====================================================================
//  Il display ha 2 righe da 16 caratteri. L'adattatore I2C permette di
//  pilotarlo con soli 2 fili dati (SDA e SCL) piu' alimentazione e massa.
// =====================================================================

#include "Display.h"
#include "Config.h"
#include <Wire.h>                 // comunicazione I2C
#include <LiquidCrystal_I2C.h>    // libreria del display

// Oggetto "lcd" privato del modulo: indirizzo I2C, colonne, righe.
static LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLONNE, LCD_RIGHE);

// ---------------------------------------------------------------------
//  scriviRighe(): funzione di appoggio PRIVATA (static) che scrive
//  due righe di testo. "const char *" e' un testo non modificabile.
// ---------------------------------------------------------------------
static void scriviRighe(const char *r1, const char *r2) {
  lcd.clear();           // cancella tutto il display
  lcd.setCursor(0, 0);   // cursore: colonna 0, riga 0 (prima riga)
  lcd.print(r1);         // scrive la prima riga
  lcd.setCursor(0, 1);   // cursore: colonna 0, riga 1 (seconda riga)
  lcd.print(r2);         // scrive la seconda riga
}

// ---------------------------------------------------------------------
//  displayInit(): avvia il bus I2C e il display (da chiamare nel setup)
// ---------------------------------------------------------------------
void displayInit() {
  Wire.begin(PIN_SDA, PIN_SCL);   // avvia l'I2C dell'ESP32 sui pin SDA (21) e SCL (22)
  lcd.init();                     // inizializza il display
  lcd.backlight();                // accende la retroilluminazione
}

// ---------------------------------------------------------------------
//  displayMostraMisura(): mostra distanza, temperatura e velocita' del suono.
//  "const Misura &m" = riceve la misura per riferimento (senza copiarla) e
//  "const" garantisce che questa funzione non la modifichi.
// ---------------------------------------------------------------------
void displayMostraMisura(const Misura &m) {
  char r1[17], r2[17];   // due vettori di 17 caratteri: 16 visibili + 1 terminatore '\0'

  // snprintf scrive un testo formattato in un vettore, senza superarne la dimensione.
  //  %6.1f = numero decimale su almeno 6 caratteri con 1 cifra dopo la virgola
  //  %4.1f = su 4 caratteri;   %5.1f = su 5 caratteri
  snprintf(r1, sizeof(r1), "Dist: %6.1f cm", m.distanzaCm);
  // Esempio r1: "Dist:  123.4 cm"

  snprintf(r2, sizeof(r2), "T:%4.1fC %5.1fm/s", m.temperaturaC, m.velocitaSuonoMs);
  // Esempio r2: "T:22.5C 344.9m/s"  (16 caratteri esatti)

  scriviRighe(r1, r2);   // scrive le due righe sul display
}

// Messaggio di errore (es. "ERRORE MISURA" / "Nessun eco")
void displayMostraErrore(const char *riga1, const char *riga2) {
  scriviRighe(riga1, riga2);
}

// Messaggio generico (es. "Connessione WiFi" / "in corso...")
void displayMostraMessaggio(const char *riga1, const char *riga2) {
  scriviRighe(riga1, riga2);
}
