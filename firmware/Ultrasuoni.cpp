// =====================================================================
//  Ultrasuoni.cpp  -  Codice del modulo HC-SR04 e calcolo della distanza
// =====================================================================
//  Principio: il sensore emette un impulso ultrasonico e misura quanto
//  tempo passa prima che l'eco torni indietro. Conoscendo la velocita'
//  del suono si ricava la distanza:   distanza = velocita' x tempo.
// =====================================================================

#include "Ultrasuoni.h"
#include "Config.h"   // per i pin e le costanti di misura

// ---------------------------------------------------------------------
//  ultrasuoniInit(): configura i pin del sensore (da chiamare nel setup)
// ---------------------------------------------------------------------
void ultrasuoniInit() {
  pinMode(PIN_TRIG, OUTPUT);     // Trig e' un'USCITA: l'ESP32 manda il comando di avvio
  pinMode(PIN_ECHO, INPUT);      // Echo e' un INGRESSO: l'ESP32 legge la durata dell'eco
  digitalWrite(PIN_TRIG, LOW);   // parte da livello basso (a riposo)
}

// ---------------------------------------------------------------------
//  ultrasuoniLeggiTempoUs(): fa una misura e restituisce il tempo di
//  andata e ritorno dell'impulso in MICROSECONDI.
//  Ritorna 0 se l'eco non torna entro il timeout (nessun ostacolo).
// ---------------------------------------------------------------------
unsigned long ultrasuoniLeggiTempoUs() {
  digitalWrite(PIN_TRIG, LOW);    // assicura che Trig parta da basso
  delayMicroseconds(2);           // attende 2 microsecondi per stabilizzare il segnale
  digitalWrite(PIN_TRIG, HIGH);   // alza Trig...
  delayMicroseconds(10);          // ...per 10 microsecondi: e' l'impulso richiesto dal sensore
  digitalWrite(PIN_TRIG, LOW);    // riabbassa Trig: il sensore ora emette gli ultrasuoni

  // pulseIn misura per quanti microsecondi il pin Echo resta a livello ALTO:
  // quella durata e' il tempo di andata e ritorno. Il terzo parametro e' il
  // timeout: se l'eco non arriva entro TIMEOUT_ECHO_US, restituisce 0.
  return pulseIn(PIN_ECHO, HIGH, TIMEOUT_ECHO_US);
}

// ---------------------------------------------------------------------
//  calcolaVelocitaSuono(): velocita' del suono in m/s a una data temperatura.
//  Formula approssimata:   v = 331.3 + 0.606 * T      (T in gradi Celsius)
//   - 331.3 m/s e' la velocita' a 0 gradi;
//   - per ogni grado in piu' aumenta di circa 0.606 m/s.
//  Esempio: a 20 gradi -> 331.3 + 0.606*20 = 343.42 m/s.
// ---------------------------------------------------------------------
float calcolaVelocitaSuono(float tempC) {
  return 331.3f + 0.606f * tempC;
}

// ---------------------------------------------------------------------
//  calcolaDistanzaCm(): calcola la distanza in centimetri.
//  Parametri: tempoUs = tempo andata+ritorno (microsecondi),
//             velocitaMs = velocita' del suono (metri al secondo).
//
//  Passaggi:
//   1) il tempo misurato comprende ANDATA e RITORNO, quindi la distanza
//      vera corrisponde a META' del tempo:  t / 2;
//   2) conversione delle unita': 1 m/s = 100 cm / 1.000.000 us = 0.0001 cm/us,
//      quindi  v[cm/us] = v[m/s] / 10000;
//   3) distanza[cm] = (t/2) * (v/10000).
// ---------------------------------------------------------------------
float calcolaDistanzaCm(unsigned long tempoUs, float velocitaMs) {
  if (tempoUs == 0) return -1.0f;   // 0 = timeout, nessun eco: ritorna -1 (valore NON valido)
  return (tempoUs / 2.0f) * (velocitaMs / 10000.0f);
  // Si scrive "2.0f" e non "2" per forzare una divisione con virgola: con due
  // interi il risultato verrebbe troncato (es. 5/2 = 2 invece di 2.5).
}

// ---------------------------------------------------------------------
//  distanzaValida(): controlla che la distanza sia nell'intervallo previsto.
//  "&&" significa AND: servono TUTTE E DUE le condizioni vere.
//  Una distanza negativa (-1 = nessun eco) viene scartata dal primo confronto.
// ---------------------------------------------------------------------
bool distanzaValida(float distanzaCm) {
  return (distanzaCm >= DISTANZA_MIN_CM && distanzaCm <= DISTANZA_MAX_CM);
}
