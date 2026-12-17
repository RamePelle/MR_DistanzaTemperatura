// =====================================================================
//  Temperatura.h  -  Dichiarazioni del modulo sensore DS18B20
//  Un file .h elenca QUALI funzioni offre il modulo (l'"indice");
//  il codice vero si trova in Temperatura.cpp.
// =====================================================================

#pragma once
#include <Arduino.h>   // tipi e funzioni base di Arduino

void temperaturaInit();                 // avvia il sensore (da chiamare nel setup)
bool temperaturaLeggi(float &tempC);    // legge la temperatura; true se la lettura e' valida
