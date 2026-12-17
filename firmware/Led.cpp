// =====================================================================
//  Led.cpp  -  Codice del modulo LED di stato
// =====================================================================

#include "Led.h"
#include "Config.h"
#include <Arduino.h>   // per pinMode, digitalWrite, HIGH, LOW

// ---------------------------------------------------------------------
//  ledInit(): configura il pin del LED (da chiamare nel setup)
// ---------------------------------------------------------------------
void ledInit() {
  pinMode(PIN_LED, OUTPUT);     // il pin del LED e' un'uscita
  digitalWrite(PIN_LED, LOW);   // all'inizio il LED e' spento
}

// ---------------------------------------------------------------------
//  ledImposta(): accende o spegne il LED.
//  Operatore "? :": se acceso e' true scrive HIGH (3.3 V), altrimenti LOW (0 V).
// ---------------------------------------------------------------------
void ledImposta(bool acceso) {
  digitalWrite(PIN_LED, acceso ? HIGH : LOW);
}
