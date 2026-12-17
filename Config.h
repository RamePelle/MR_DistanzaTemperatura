// =====================================================================
//  Config.h  -  Tutti i parametri di configurazione del progetto
// =====================================================================
//  Se devi cambiare un pin, il Wi-Fi o un limite di misura, lo fai
//  SOLO in questo file: i moduli leggono da qui i loro valori.
// =====================================================================

#pragma once
// "#pragma once" = questo file viene incluso una sola volta, anche se
// piu' moduli scrivono #include "Config.h" (evita errori di duplicati).

// ---------- Credenziali Wi-Fi ----------
// "#define NOME valore" crea una costante: il compilatore sostituisce NOME col valore.
// NON pubblicare su GitHub la password vera della tua rete!
#define WIFI_SSID      "NomeRete"       // nome della rete Wi-Fi
#define WIFI_PASSWORD  "PasswordRete"   // password della rete Wi-Fi

// ---------- Pin dell'ESP32 (numeri GPIO) ----------
#define PIN_TRIG       5    // HC-SR04 Trig: invia l'impulso di avvio
#define PIN_ECHO       18   // HC-SR04 Echo: riceve l'eco (serve partitore 5V -> 3.3V!)
#define PIN_DS18B20    4    // DS18B20 linea dati (pull-up 4.7k verso 3.3V)
#define PIN_LED        19   // LED (con resistenza da 1k in serie)
#define PIN_SDA        21   // linea dati I2C (SDA) del display
#define PIN_SCL        22   // linea clock I2C (SCL) del display

// ---------- Display LCD I2C ----------
#define LCD_ADDRESS    0x27 // indirizzo I2C del display (se non funziona prova 0x3F)
#define LCD_COLONNE    16   // caratteri per riga
#define LCD_RIGHE      2    // numero di righe

// ---------- Parametri della misura ----------
#define INTERVALLO_MISURA_MS  2000     // una misura ogni 2000 ms = 2 secondi
#define DISTANZA_MIN_CM       2.0f     // sotto i 2 cm l'HC-SR04 non e' affidabile
#define DISTANZA_MAX_CM       400.0f   // sopra i 400 cm l'HC-SR04 non e' affidabile
#define TIMEOUT_ECHO_US       30000UL  // attesa massima dell'eco: 30000 microsecondi
                                       // ("f" = numero decimale, "UL" = intero lungo senza segno)

// ---------- Parametri di rete ----------
#define WIFI_TIMEOUT_MS       15000    // dopo 15 secondi smettiamo di provare a connetterci
#define PORTA_WEB             80       // porta standard del protocollo HTTP
