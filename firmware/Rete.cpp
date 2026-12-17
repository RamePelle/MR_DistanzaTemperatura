// =====================================================================
//  Rete.cpp  -  Codice del modulo connessione Wi-Fi
// =====================================================================

#include "Rete.h"
#include "Config.h"   // per WIFI_SSID, WIFI_PASSWORD, WIFI_TIMEOUT_MS
#include <WiFi.h>     // libreria Wi-Fi dell'ESP32

// ---------------------------------------------------------------------
//  reteConnetti(): collega l'ESP32 alla rete Wi-Fi.
//  Ritorna true se si connette entro WIFI_TIMEOUT_MS, false altrimenti.
// ---------------------------------------------------------------------
bool reteConnetti() {
  WiFi.mode(WIFI_STA);                   // modalita' "station": l'ESP32 e' un client della rete
                                         // (come un telefono), non crea una rete propria
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);  // avvia il tentativo di connessione

  unsigned long inizio = millis();       // memorizza l'istante di inizio per il timeout

  // Finche' lo stato NON e' "connesso" (WL_CONNECTED)...
  while (WiFi.status() != WL_CONNECTED) {
    if (millis() - inizio > WIFI_TIMEOUT_MS) {
      return false;                      // tempo scaduto: rinuncia
    }
    delay(250);                          // attende 250 ms prima di ricontrollare
  }
  return true;                           // il ciclo e' finito: siamo connessi
}

// ---------------------------------------------------------------------
//  reteIndirizzoIP(): restituisce l'IP assegnato all'ESP32 come testo.
//  Va scritto nel browser per vedere la pagina web.
// ---------------------------------------------------------------------
const char* reteIndirizzoIP() {
  static char buf[16];   // "static": il vettore resta in memoria anche dopo la fine della funzione
                         // (16 caratteri bastano per "255.255.255.255" + terminatore)

  // Copia l'IP (convertito in testo) dentro buf, al massimo 15 caratteri.
  strncpy(buf, WiFi.localIP().toString().c_str(), sizeof(buf) - 1);
  buf[sizeof(buf) - 1] = '\0';   // garantisce che il testo termini correttamente
  return buf;
}
