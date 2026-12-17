// =====================================================================
//  MR_DistanzaTemperatura  -  UNICO FILE DI PROGETTO (programma principale)
// =====================================================================
//  Cosa fa il progetto:
//   - misura la temperatura con il sensore DS18B20;
//   - con la temperatura calcola la velocita' del suono;
//   - misura il tempo dell'eco con l'HC-SR04 e calcola la distanza;
//   - mostra i risultati su un display LCD 16x2 e su una pagina web.
//
//  Programmazione modulare:
//   Questo e' l'unico file .ino. Contiene solo setup() e loop() e
//   "coordina" i moduli, ognuno composto da una coppia .h/.cpp:
//     Config.h          -> pin, Wi-Fi e costanti
//     Misura.h          -> struttura con i risultati di una misura
//     Temperatura.*     -> sensore DS18B20
//     Ultrasuoni.*      -> sensore HC-SR04 e calcolo della distanza
//     Display.*         -> display LCD I2C
//     Led.*             -> LED di stato
//     Rete.*            -> connessione Wi-Fi
//     ServerWeb.*       -> pagina web
// =====================================================================

// "#include "file.h"" carica le dichiarazioni di un modulo, cosi' il main
// puo' usarne le funzioni. Le virgolette indicano file della nostra cartella.
#include "Config.h"
#include "Misura.h"
#include "Temperatura.h"
#include "Ultrasuoni.h"
#include "Display.h"
#include "Led.h"
#include "Rete.h"
#include "ServerWeb.h"

unsigned long ultimaMisuraMs = 0;   // istante (in ms) dell'ultima misura eseguita
bool reteOk = false;                // true se il Wi-Fi si e' connesso


// =====================================================================
//  eseguiMisura(): legge i sensori e restituisce una struttura Misura
// =====================================================================
Misura eseguiMisura() {
  // Crea una Misura con valori iniziali: temperatura 0, velocita' 0,
  // distanza -1 (non valida), temperatura non valida, distanza non valida.
  Misura m = {0, 0, -1, false, false};

  // 1) TEMPERATURA -> VELOCITA' DEL SUONO
  // temperaturaLeggi scrive il valore in m.temperaturaC e ritorna true/false
  // per dire se la lettura e' valida.
  m.temperaturaValida = temperaturaLeggi(m.temperaturaC);

  if (!m.temperaturaValida) {   // "!" significa NOT: se la lettura NON e' valida...
    m.temperaturaC = 20.0f;     // ...usiamo 20 gradi come valore di ripiego
  }

  // Calcola la velocita' del suono alla temperatura misurata
  m.velocitaSuonoMs = calcolaVelocitaSuono(m.temperaturaC);

  // 2) DISTANZA
  unsigned long tempoUs = ultrasuoniLeggiTempoUs();   // tempo dell'eco in microsecondi
  m.distanzaCm = calcolaDistanzaCm(tempoUs, m.velocitaSuonoMs);
  m.distanzaValida = distanzaValida(m.distanzaCm);    // controlla che sia nel range

  return m;   // restituisce la misura completa
}


// =====================================================================
//  setup(): viene eseguita UNA SOLA VOLTA all'accensione dell'ESP32
// =====================================================================
void setup() {
  Serial.begin(115200);   // avvia il monitor seriale a 115200 baud (messaggi di debug)

  ledInit();              // configura il pin del LED          (modulo Led)
  displayInit();          // avvia il display LCD              (modulo Display)
  temperaturaInit();      // avvia il sensore DS18B20          (modulo Temperatura)
  ultrasuoniInit();       // configura i pin dell'HC-SR04      (modulo Ultrasuoni)

  // Messaggio sul display mentre ci colleghiamo al Wi-Fi
  displayMostraMessaggio("Connessione WiFi", "in corso...");

  reteOk = reteConnetti();           // prova a connettersi; ritorna true/false (modulo Rete)
  if (reteOk) {                      // SE la connessione e' riuscita...
    serverWebInit();                 // ...avvia il server web (modulo ServerWeb)
    // Mostra l'indirizzo IP sul display: serve per aprire la pagina dal browser.
    displayMostraMessaggio("WiFi OK - IP:", reteIndirizzoIP());
    Serial.print("IP: ");            // stampa sul monitor seriale (senza andare a capo)
    Serial.println(reteIndirizzoIP());   // stampa l'IP e va a capo
  } else {                           // ALTRIMENTI...
    displayMostraErrore("WiFi non", "disponibile");
    Serial.println("WiFi non disponibile");
  }
  delay(2500);   // pausa di 2,5 secondi per lasciare il tempo di leggere l'IP
}


// =====================================================================
//  loop(): viene ripetuta all'infinito dopo setup()
// =====================================================================
void loop() {
  // Se siamo online, dobbiamo controllare di continuo se un browser chiede
  // la pagina. Questa chiamata va fatta il piu' spesso possibile.
  if (reteOk) serverWebLoop();

  // millis() restituisce i millisecondi passati dall'accensione.
  // Se e' passato almeno INTERVALLO_MISURA_MS dall'ultima misura, ne facciamo
  // una nuova. Cosi' NON usiamo delay(): il server web resta sempre reattivo.
  if (millis() - ultimaMisuraMs >= INTERVALLO_MISURA_MS) {
    ultimaMisuraMs = millis();       // memorizza l'istante di questa misura

    Misura m = eseguiMisura();       // legge i sensori e calcola i risultati

    if (m.distanzaValida) {          // misura corretta
      displayMostraMisura(m);        // scrive distanza, temperatura e velocita' sul display
      ledImposta(true);              // LED acceso
    } else {                         // misura NON corretta
      // Operatore "? :": se la distanza e' negativa (nessun eco) scrive "Nessun eco",
      // altrimenti (valore fuori dall'intervallo) scrive "Fuori range".
      displayMostraErrore("ERRORE MISURA", m.distanzaCm < 0 ? "Nessun eco" : "Fuori range");
      ledImposta(false);             // LED spento
    }

    if (!m.temperaturaValida) {      // avviso se il DS18B20 non risponde
      Serial.println("Attenzione: DS18B20 non rilevato, uso 20 C");
    }

    // printf formatta il testo: %.1f = decimale con 1 cifra, %d = intero
    // (true/false diventano 1/0), \n = vai a capo.
    Serial.printf("T=%.1f C  v=%.1f m/s  d=%.1f cm  valida=%d\n",
                  m.temperaturaC, m.velocitaSuonoMs, m.distanzaCm, m.distanzaValida);

    serverWebAggiorna(m);            // passa la misura al server web per la pagina
  }
}
