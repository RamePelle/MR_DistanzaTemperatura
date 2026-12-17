// =====================================================================
//  MR_DistanzaTemperatura  -  FILE PRINCIPALE
// =====================================================================
//  Cosa fa il progetto:
//   - misura la temperatura con il sensore DS18B20;
//   - con la temperatura calcola la velocita' del suono;
//   - misura il tempo dell'eco con l'HC-SR04 e calcola la distanza;
//   - mostra i risultati su un display LCD 16x2 e su una pagina web.
//
//  Come e' organizzato (programmazione modulare):
//   In Arduino IDE tutti i file .ino che stanno nella STESSA cartella
//   vengono uniti in un unico programma (ognuno appare come una "scheda").
//   Per questo le funzioni scritte in un file si possono chiamare dagli
//   altri senza bisogno di #include.
//     Temperatura.ino -> sensore DS18B20
//     Ultrasuoni.ino  -> sensore HC-SR04 e calcolo della distanza
//     Display.ino     -> display LCD I2C
//     Led.ino         -> LED di stato
//     Rete.ino        -> connessione Wi-Fi
//     ServerWeb.ino   -> pagina web
//
//  ATTENZIONE: il file principale viene letto per PRIMO, quindi qui
//  mettiamo tutto cio' che serve a tutti i moduli (librerie, pin,
//  costanti e variabili globali).
// =====================================================================


// ---------------------------------------------------------------------
//  LIBRERIE
//  "#include" dice al compilatore di caricare il codice di una libreria.
// ---------------------------------------------------------------------
#include <WiFi.h>                 // gestione della connessione Wi-Fi dell'ESP32
#include <WebServer.h>            // crea un piccolo server web sull'ESP32
#include <Wire.h>                 // comunicazione I2C (usata dal display)
#include <LiquidCrystal_I2C.h>    // pilota il display LCD tramite adattatore I2C
#include <OneWire.h>              // protocollo "1-Wire" usato dal DS18B20
#include <DallasTemperature.h>    // funzioni pronte per leggere il DS18B20


// ---------------------------------------------------------------------
//  CREDENZIALI WI-FI
//  "#define NOME valore" crea una costante: ovunque compare NOME, il
//  compilatore lo sostituisce con il valore.
//  NON pubblicare su GitHub la password vera della tua rete!
// ---------------------------------------------------------------------
#define WIFI_SSID      "NomeRete"       // nome della rete Wi-Fi
#define WIFI_PASSWORD  "PasswordRete"   // password della rete Wi-Fi


// ---------------------------------------------------------------------
//  PIN DELL'ESP32 (numeri GPIO)
// ---------------------------------------------------------------------
#define PIN_TRIG       5    // HC-SR04 Trig: pin che invia l'impulso di avvio
#define PIN_ECHO       18   // HC-SR04 Echo: pin che riceve l'eco (serve partitore 5V -> 3.3V!)
#define PIN_DS18B20    4    // DS18B20 linea dati (con resistenza pull-up da 4.7k verso 3.3V)
#define PIN_LED        19   // LED (con resistenza da 1k in serie)
#define PIN_SDA        21   // linea dati I2C (SDA) del display
#define PIN_SCL        22   // linea clock I2C (SCL) del display


// ---------------------------------------------------------------------
//  PARAMETRI DEL DISPLAY
// ---------------------------------------------------------------------
#define LCD_ADDRESS    0x27 // indirizzo I2C del display (se non funziona prova 0x3F)
#define LCD_COLONNE    16   // caratteri per riga
#define LCD_RIGHE      2    // numero di righe


// ---------------------------------------------------------------------
//  PARAMETRI DELLA MISURA
// ---------------------------------------------------------------------
#define INTERVALLO_MISURA_MS  2000    // una misura ogni 2000 millisecondi = 2 secondi
#define DISTANZA_MIN_CM       2.0     // sotto i 2 cm l'HC-SR04 non e' affidabile
#define DISTANZA_MAX_CM       400.0   // sopra i 400 cm l'HC-SR04 non e' affidabile
#define TIMEOUT_ECHO_US       30000UL // massimo tempo di attesa dell'eco: 30000 microsecondi
                                      // ("UL" = numero intero lungo senza segno)


// ---------------------------------------------------------------------
//  PARAMETRI DELLA RETE
// ---------------------------------------------------------------------
#define WIFI_TIMEOUT_MS       15000   // dopo 15 secondi smettiamo di provare a connetterci
#define PORTA_WEB             80      // porta standard del protocollo HTTP


// ---------------------------------------------------------------------
//  DATI CONDIVISI TRA I MODULI
//  Una "struct" e' un contenitore che raggruppa piu' variabili sotto un
//  unico nome. Qui raggruppiamo tutti i risultati di una misura.
// ---------------------------------------------------------------------
struct Misura {
  float temperaturaC;       // temperatura in gradi Celsius
  float velocitaSuonoMs;    // velocita' del suono in metri al secondo
  float distanzaCm;         // distanza in centimetri
  bool  temperaturaValida;  // true se il DS18B20 ha risposto correttamente
  bool  distanzaValida;     // true se la distanza e' nell'intervallo previsto
};

// Creiamo UNA variabile globale di tipo Misura, visibile in tutti i moduli.
// I valori tra graffe sono quelli iniziali, nell'ordine in cui sono
// dichiarati nella struct: 20 gradi, 343.4 m/s, distanza -1, nessuna valida.
Misura misura = {20.0, 343.4, -1.0, false, false};

unsigned long ultimaMisuraMs = 0;  // istante (in ms) dell'ultima misura eseguita
bool reteOk = false;               // true se il Wi-Fi si e' connesso


// =====================================================================
//  setup(): viene eseguita UNA SOLA VOLTA all'accensione dell'ESP32
// =====================================================================
void setup() {
  Serial.begin(115200);   // avvia il monitor seriale a 115200 baud (per i messaggi di debug)

  ledInit();              // configura il pin del LED          (modulo Led.ino)
  displayInit();          // avvia il display LCD              (modulo Display.ino)
  temperaturaInit();      // avvia il sensore DS18B20          (modulo Temperatura.ino)
  ultrasuoniInit();       // configura i pin dell'HC-SR04      (modulo Ultrasuoni.ino)

  // Messaggio sul display mentre ci colleghiamo al Wi-Fi
  displayMessaggio("Connessione WiFi", "in corso...");

  reteOk = reteConnetti();          // prova a connettersi; ritorna true/false (Rete.ino)
  if (reteOk) {                     // SE la connessione e' riuscita...
    serverWebInit();                // ...avvia il server web (ServerWeb.ino)
    // Mostra l'indirizzo IP sul display: serve per aprire la pagina dal browser.
    // ".c_str()" converte il tipo String in testo semplice accettato da displayMessaggio.
    displayMessaggio("WiFi OK - IP:", reteIndirizzoIP().c_str());
    Serial.print("IP: ");           // stampa sul monitor seriale (senza andare a capo)
    Serial.println(reteIndirizzoIP()); // stampa l'IP e va a capo
  } else {                          // ALTRIMENTI...
    displayMessaggio("WiFi non", "disponibile");
    Serial.println("WiFi non disponibile");
  }
  delay(2500);   // pausa di 2,5 secondi per lasciare il tempo di leggere l'IP
}


// =====================================================================
//  loop(): viene ripetuta all'infinito dopo setup()
// =====================================================================
void loop() {
  // Se siamo online, dobbiamo controllare di continuo se un browser
  // chiede la pagina. Questa chiamata va fatta il piu' spesso possibile.
  if (reteOk) serverWebLoop();

  // millis() restituisce i millisecondi passati dall'accensione.
  // Se e' passato almeno INTERVALLO_MISURA_MS dall'ultima misura, ne facciamo
  // una nuova. Cosi' NON usiamo delay(): il server web resta sempre reattivo.
  if (millis() - ultimaMisuraMs >= INTERVALLO_MISURA_MS) {
    ultimaMisuraMs = millis();   // memorizza l'istante di questa misura
    eseguiMisura();              // legge i sensori e calcola i risultati
    aggiornaUscite();            // mostra i risultati su display, LED e seriale
  }
}


// =====================================================================
//  eseguiMisura(): legge i sensori e riempie la variabile "misura"
// =====================================================================
void eseguiMisura() {
  // 1) TEMPERATURA -> VELOCITA' DEL SUONO
  // temperaturaLeggi scrive il valore in misura.temperaturaC e ritorna
  // true/false per dire se la lettura e' valida.
  misura.temperaturaValida = temperaturaLeggi(misura.temperaturaC);

  if (!misura.temperaturaValida) {   // "!" significa NOT: se la lettura NON e' valida...
    misura.temperaturaC = 20.0;      // ...usiamo 20 gradi come valore di ripiego
  }

  // Calcola la velocita' del suono alla temperatura misurata
  misura.velocitaSuonoMs = calcolaVelocitaSuono(misura.temperaturaC);

  // 2) DISTANZA
  unsigned long tempoUs = ultrasuoniLeggiTempoUs();   // tempo dell'eco in microsecondi
  misura.distanzaCm = calcolaDistanzaCm(tempoUs, misura.velocitaSuonoMs);
  misura.distanzaValida = distanzaValida(misura.distanzaCm);   // controlla che sia nel range
}


// =====================================================================
//  aggiornaUscite(): mostra il risultato su display, LED e monitor seriale
// =====================================================================
void aggiornaUscite() {
  if (misura.distanzaValida) {       // misura corretta
    displayMostraMisura();           // scrive distanza, temperatura e velocita' sul display
    ledImposta(true);                // LED acceso
  } else {                           // misura NON corretta
    // Operatore "? :": se la distanza e' negativa (nessun eco) scrive "Nessun eco",
    // altrimenti (valore fuori dall'intervallo) scrive "Fuori range".
    displayMessaggio("ERRORE MISURA", misura.distanzaCm < 0 ? "Nessun eco" : "Fuori range");
    ledImposta(false);               // LED spento
  }

  // printf formatta il testo: %.1f = numero decimale con 1 cifra dopo la virgola,
  // %d = numero intero (qui true/false diventano 1/0), \n = vai a capo.
  Serial.printf("T=%.1f C  v=%.1f m/s  d=%.1f cm  valida=%d  tempOK=%d\n",
                misura.temperaturaC, misura.velocitaSuonoMs, misura.distanzaCm,
                misura.distanzaValida, misura.temperaturaValida);
}
