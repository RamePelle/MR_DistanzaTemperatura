// =====================================================================
//  Led.ino  -  LED di stato
//  LED acceso  = ultima misura valida
//  LED spento  = errore di misura
// =====================================================================

// ---------------------------------------------------------------------
//  ledInit(): configura il pin del LED (da chiamare nel setup)
// ---------------------------------------------------------------------
void ledInit() {
  pinMode(PIN_LED, OUTPUT);     // il pin del LED e' un'uscita
  digitalWrite(PIN_LED, LOW);   // all'inizio il LED e' spento
}

// ---------------------------------------------------------------------
//  ledImposta(): accende o spegne il LED.
//  Parametro "acceso": true = accendi, false = spegni.
// ---------------------------------------------------------------------
void ledImposta(bool acceso) {
  // Operatore "? :": se acceso e' true scrive HIGH (3.3 V), altrimenti LOW (0 V).
  digitalWrite(PIN_LED, acceso ? HIGH : LOW);
}
