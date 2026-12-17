// =====================================================================
//  Ultrasuoni.h  -  Dichiarazioni del modulo sensore HC-SR04
// =====================================================================

#pragma once
#include <Arduino.h>

void          ultrasuoniInit();                                          // configura i pin
unsigned long ultrasuoniLeggiTempoUs();                                  // tempo andata+ritorno (0 = nessun eco)
float         calcolaVelocitaSuono(float tempC);                         // velocita' del suono in m/s
float         calcolaDistanzaCm(unsigned long tempoUs, float velocitaMs);// distanza in cm
bool          distanzaValida(float distanzaCm);                          // true se nel range previsto
