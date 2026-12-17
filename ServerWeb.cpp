// =====================================================================
//  ServerWeb.cpp  -  Codice del modulo web server
// =====================================================================
//  L'ESP32 funziona da piccolo server web con due "indirizzi":
//    /       -> restituisce la pagina HTML (grafica);
//    /dati   -> restituisce i valori misurati in formato JSON.
//  La pagina, ogni 2 secondi, chiede /dati e aggiorna i numeri mostrati,
//  senza dover ricaricare la pagina.
// =====================================================================

#include "ServerWeb.h"
#include "Config.h"
#include <WebServer.h>   // libreria del server web dell'ESP32

// Server web privato del modulo, in ascolto sulla porta PORTA_WEB (80).
static WebServer server(PORTA_WEB);

// Copia locale dell'ultima misura ricevuta dal main. Valori iniziali:
// temperatura 0, velocita' 0, distanza 0, nessuna valida.
static Misura ultima = {0, 0, 0, false, false};

// ---------------------------------------------------------------------
//  PAGINA HTML
//  R"rawliteral( ... )rawliteral" e' una "stringa grezza": permette di
//  scrivere testo su piu' righe con virgolette senza conflitti.
//  PROGMEM la memorizza nella memoria flash invece che nella RAM.
// ---------------------------------------------------------------------
static const char PAGINA[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="it">
<head>
<meta charset="UTF-8">
<!-- Rende la pagina adatta allo schermo del telefono -->
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Distanza e Temperatura</title>
<style>
  /* Stile generale: sfondo scuro, testo chiaro, tutto centrato */
  body{font-family:Arial,sans-serif;background:#10161d;color:#e8eef4;text-align:center;margin:0;padding:20px}
  h1{font-size:1.4rem}
  /* ".card" = riquadro che contiene un valore */
  .card{background:#1b2531;border-radius:12px;padding:16px;margin:12px auto;max-width:360px}
  /* ".valore" = numero grande e azzurro */
  .valore{font-size:2.4rem;font-weight:bold;color:#4fc3f7}
  /* ".errore" = colore rosso, usato quando la misura non e' valida */
  .errore{color:#ff5252}
  small{color:#8a9bb0}
</style>
</head>
<body>
<h1>MR_DistanzaTemperatura</h1>
<!-- Tre riquadri: ogni numero ha un "id" per poterlo modificare da JavaScript -->
<div class="card"><small>Distanza</small><div class="valore" id="dist">--</div></div>
<div class="card"><small>Temperatura</small><div class="valore" id="temp">--</div></div>
<div class="card"><small>Velocit&agrave; del suono</small><div class="valore" id="vel">--</div></div>
<small id="stato"></small>
<script>
// Funzione che chiede i dati all'ESP32 e aggiorna la pagina
async function aggiorna(){
  try{
    // Richiesta HTTP all'indirizzo /dati e attesa della risposta
    const r = await fetch('/dati');
    // Trasforma il testo JSON ricevuto in un oggetto JavaScript "d"
    const d = await r.json();

    const dist = document.getElementById('dist');   // trova il riquadro della distanza
    if(d.distanzaValida){
      // toFixed(1) = 1 cifra decimale
      dist.textContent = d.distanza.toFixed(1)+' cm';
      dist.className='valore';                      // stile normale
    } else {
      dist.textContent='ERRORE';                    // messaggio di errore
      dist.className='valore errore';               // stile rosso
    }
    // \u00B0 e' il simbolo del grado
    document.getElementById('temp').textContent = d.temperaturaValida ? d.temperatura.toFixed(1)+' \u00B0C' : 'ERRORE';
    document.getElementById('vel').textContent  = d.temperaturaValida ? d.velocitaSuono.toFixed(1)+' m/s' : '--';
    // Mostra l'ora dell'ultimo aggiornamento
    document.getElementById('stato').textContent = 'Aggiornato: '+new Date().toLocaleTimeString();
  }catch(e){
    // Se la richiesta fallisce (es. ESP32 spento) avvisa l'utente
    document.getElementById('stato').textContent='Connessione persa';
  }
}
aggiorna();                    // primo aggiornamento appena la pagina si apre
setInterval(aggiorna, 2000);   // poi ripete ogni 2000 ms (2 secondi)
</script>
</body>
</html>
)rawliteral";

// ---------------------------------------------------------------------
//  gestisciRoot(): eseguita quando il browser chiede l'indirizzo "/"
// ---------------------------------------------------------------------
static void gestisciRoot() {
  // 200 = "tutto ok"; "text/html" indica che inviamo una pagina web;
  // send_P invia un testo che si trova in memoria PROGMEM.
  server.send_P(200, "text/html", PAGINA);
}

// ---------------------------------------------------------------------
//  gestisciDati(): eseguita quando il browser chiede "/dati".
//  Costruisce un testo JSON con i valori dell'ultima misura. Esempio:
//   {"distanza":123.4,"temperatura":22.5,"velocitaSuono":344.9,
//    "distanzaValida":true,"temperaturaValida":true}
// ---------------------------------------------------------------------
static void gestisciDati() {
  char json[220];   // vettore di caratteri che conterra' il testo JSON

  // snprintf sostituisce ogni %.1f con un numero decimale e ogni %s con un testo.
  // Le virgolette dentro la stringa si scrivono \"
  snprintf(json, sizeof(json),
    "{\"distanza\":%.1f,\"temperatura\":%.1f,\"velocitaSuono\":%.1f,"
    "\"distanzaValida\":%s,\"temperaturaValida\":%s}",
    ultima.distanzaCm, ultima.temperaturaC, ultima.velocitaSuonoMs,
    ultima.distanzaValida ? "true" : "false",         // converte il bool in testo
    ultima.temperaturaValida ? "true" : "false");

  server.send(200, "application/json", json);   // invia il JSON al browser
}

// ---------------------------------------------------------------------
//  serverWebInit(): registra gli indirizzi e avvia il server (nel setup)
// ---------------------------------------------------------------------
void serverWebInit() {
  server.on("/", gestisciRoot);       // quando arriva "/" esegui gestisciRoot
  server.on("/dati", gestisciDati);   // quando arriva "/dati" esegui gestisciDati
  server.begin();                     // avvia il server
}

// ---------------------------------------------------------------------
//  serverWebLoop(): controlla se ci sono richieste dai browser e le
//  gestisce. Va chiamata di continuo nel loop().
// ---------------------------------------------------------------------
void serverWebLoop() {
  server.handleClient();
}

// ---------------------------------------------------------------------
//  serverWebAggiorna(): il main chiama questa funzione dopo ogni misura
//  per far conoscere al server i valori piu' recenti.
// ---------------------------------------------------------------------
void serverWebAggiorna(const Misura &m) {
  ultima = m;   // copia la misura ricevuta nella variabile del modulo
}
