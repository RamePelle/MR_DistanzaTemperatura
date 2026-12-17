// =====================================================================
//  Led.h  -  Dichiarazioni del modulo LED di stato
//  LED acceso = misura valida, LED spento = errore
// =====================================================================

#pragma once

void ledInit();              // configura il pin del LED
void ledImposta(bool acceso);// true = accende, false = spegne
