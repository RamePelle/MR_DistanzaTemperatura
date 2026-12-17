// =====================================================================
//  Display.ino  -  modulo per il display LCD 16x2 con adattatore I2C
// =====================================================================
//  Il display ha 2 righe da 16 caratteri. L'adattatore I2C permette di
//  pilotarlo con soli 2 fili dati (SDA e SCL) piu' alimentazione e massa.
// =====================================================================

// Oggetto "lcd": indirizzo I2C, numero di colonne, numero di righe.
LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLONNE, LCD_RIGHE);

// ---------------------------------------------------------------------
//  displayInit(): avvia il bus I2C e il display (da chiamare nel setup)
// ---------------------------------------------------------------------
void displayInit() {
  Wire.begin(PIN_SDA, PIN_SCL);   // avvia l'I2C dell'ESP32 sui pin SDA (21) e SCL (22)
  lcd.init();                     // inizializza il display
  lcd.backlight();                // accende la retroilluminazione
}

// ---------------------------------------------------------------------
//  displayMessaggio(): scrive due righe di testo sul display.
//  "const char *" e' un testo C non modificabile (es. "Ciao").
//  Ogni riga deve avere al massimo 16 caratteri.
// ---------------------------------------------------------------------
void displayMessaggio(const char *riga1, const char *riga2) {
  lcd.clear();           // cancella tutto il display
  lcd.setCursor(0, 0);   // posiziona il cursore: colonna 0, riga 0 (prima riga)
  lcd.print(riga1);      // scrive la prima riga
  lcd.setCursor(0, 1);   // cursore: colonna 0, riga 1 (seconda riga)
  lcd.print(riga2);      // scrive la seconda riga
}

// ---------------------------------------------------------------------
//  displayMostraMisura(): mostra distanza, temperatura e velocita' del
//  suono usando i valori della variabile globale "misura".
// ---------------------------------------------------------------------
void displayMostraMisura() {
  char r1[17], r2[17];   // due vettori di 17 caratteri: 16 visibili + 1 per il terminatore '\0'

  // snprintf scrive un testo formattato dentro un vettore, senza superarne la dimensione.
  //  %6.1f = numero decimale su almeno 6 caratteri con 1 cifra dopo la virgola
  //  %4.1f = come sopra ma su 4 caratteri;   %5.1f = su 5 caratteri
  snprintf(r1, sizeof(r1), "Dist: %6.1f cm", misura.distanzaCm);
  // Esempio r1: "Dist:  123.4 cm"

  snprintf(r2, sizeof(r2), "T:%4.1fC %5.1fm/s", misura.temperaturaC, misura.velocitaSuonoMs);
  // Esempio r2: "T:22.5C 344.9m/s"  (16 caratteri esatti)

  displayMessaggio(r1, r2);   // scrive le due righe sul display
}
