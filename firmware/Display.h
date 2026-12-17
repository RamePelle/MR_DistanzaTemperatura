// =====================================================================
//  Display.h  -  Dichiarazioni del modulo display LCD 16x2 I2C
// =====================================================================

#pragma once
#include "Misura.h"   // serve per il tipo "Misura"

void displayInit();                                          // avvia I2C e display
void displayMostraMisura(const Misura &m);                   // mostra una misura valida
void displayMostraErrore(const char *riga1, const char *riga2);    // mostra un messaggio di errore
void displayMostraMessaggio(const char *riga1, const char *riga2); // mostra un messaggio generico
