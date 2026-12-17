// =====================================================================
//  Rete.ino  -  modulo per la connessione Wi-Fi
// =====================================================================

// ---------------------------------------------------------------------
//  reteConnetti(): collega l'ESP32 alla rete Wi-Fi.
//  Ritorna true se si connette entro WIFI_TIMEOUT_MS, false altrimenti.
// ---------------------------------------------------------------------
bool reteConnetti() {
  WiFi.mode(WIFI_STA);                  // modalita' "station": l'ESP32 e' un client della rete
                                        // (come un telefono), non crea una rete propria
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD); // avvia il tentativo di connessione

  unsigned long inizio = millis();      // memorizza l'istante di inizio per il timeout

  // Finche' lo stato NON e' "connesso" (WL_CONNECTED)...
  while (WiFi.status() != WL_CONNECTED) {
    if (millis() - inizio > WIFI_TIMEOUT_MS) {
      return false;                     // tempo scaduto: rinuncia e ritorna false
    }
    delay(250);                         // attende 250 ms prima di ricontrollare
  }
  return true;                          // il ciclo e' finito: siamo connessi
}

// ---------------------------------------------------------------------
//  reteIndirizzoIP(): restituisce l'indirizzo IP assegnato all'ESP32
//  come testo (es. "192.168.1.25"). Va scritto nel browser per vedere la pagina.
// ---------------------------------------------------------------------
String reteIndirizzoIP() {
  return WiFi.localIP().toString();   // localIP() e' l'IP; toString() lo trasforma in testo
}
