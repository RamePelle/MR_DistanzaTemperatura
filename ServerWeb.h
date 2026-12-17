// =====================================================================
//  ServerWeb.h  -  Dichiarazioni del modulo web server
//  Indirizzi serviti:  "/" = pagina HTML,  "/dati" = valori in JSON
// =====================================================================

#pragma once
#include "Misura.h"

void serverWebInit();                      // registra gli indirizzi e avvia il server
void serverWebLoop();                      // da chiamare di continuo nel loop()
void serverWebAggiorna(const Misura &m);   // salva l'ultima misura da mostrare sulla pagina
