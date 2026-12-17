# Domande e risposte - MR_DistanzaTemperatura

Questo documento raccoglie, in forma di domanda e risposta, il dialogo con l'assistente AI (Claude) usato come supporto per scrivere il codice del progetto **MR_DistanzaTemperatura** (TPSIT).

> Il codice prodotto va sempre letto, capito e verificato sull'hardware reale prima di essere consegnato.

---

## 1. Primo richiesta: il codice del progetto

**Domanda**
Dato il progetto (ESP32, sensore a ultrasuoni HC-SR04, sensore di temperatura DS18B20, display LCD 16x2 I²C, LED con resistenza da 1 kΩ, pagina web con distanza, temperatura e velocità del suono, misura ogni 2 secondi, messaggio di errore se la distanza non è valida), scrivere il codice in programmazione modulare da caricare su GitHub.

**Risposta**
È stato creato un progetto diviso in moduli, uno per ogni componente: temperatura, ultrasuoni, display, LED, rete Wi-Fi e server web, più un file principale che li coordina. Sono state indicate anche le formule usate e i collegamenti, con due avvertenze hardware:
- il pin **Echo** dell'HC-SR04 è a 5 V, quindi per l'ESP32 (3,3 V) serve un **partitore** (1 kΩ + 2 kΩ);
- il **DS18B20** richiede una **resistenza di pull-up da 4,7 kΩ** verso 3,3 V.

---

## 2. Moduli come file `.ino`

**Domanda**
Scrivere i moduli come file `.ino`, in modo che in programmazione modulare funzionino tutti.

**Risposta**
In Arduino IDE tutti i file `.ino` nella stessa cartella vengono uniti in un unico programma (ognuno compare come una "scheda"), quindi le funzioni si possono chiamare tra i file senza `#include`. Il progetto è stato riscritto con un `.ino` per ogni modulo (`Temperatura.ino`, `Ultrasuoni.ino`, `Display.ino`, `Led.ino`, `Rete.ino`, `ServerWeb.ino`). Le librerie, i pin e le costanti stavano nel file principale, che viene letto per primo.

---

## 3. Commenti riga per riga

**Domanda**
Aggiungere commenti che spieghino praticamente tutto quello che si fa, riga per riga.

**Risposta**
Tutti i file sono stati commentati senza modificare il codice. I commenti spiegano:
- lo scopo di ogni modulo e il principio fisico utilizzato;
- cosa fa ogni funzione, quali parametri riceve e cosa restituisce;
- i costrutti di programmazione usati (`#define`, `struct`, riferimenti `&`, operatore `? :`, `snprintf`, `millis()` al posto di `delay()`);
- anche la parte HTML, CSS e JavaScript della pagina web.

---

## 4. Un solo progetto con file modulari

**Domanda**
Serve un solo progetto con poi dei file modulari.

**Risposta**
La struttura è stata cambiata: un **unico file di progetto** (`MR_DistanzaTemperatura.ino`) con solo `setup()` e `loop()`, e ogni modulo come coppia **`.h`** (dichiarazioni delle funzioni) e **`.cpp`** (codice). Sono presenti anche `Config.h` (pin, Wi-Fi, costanti) e `Misura.h` (struttura con i risultati). I commenti dettagliati sono stati mantenuti.

---

## Formule usate

| Grandezza | Formula |
|-----------|---------|
| Velocità del suono | `v = 331.3 + 0.606 · T` (m/s, T in °C) |
| Distanza | `d = (t / 2) · v` (il tempo `t` comprende andata e ritorno) |

Con `t` in microsecondi e `v` in m/s: `d[cm] = (t / 2) · (v / 10000)`.

---

## Struttura finale del progetto

| File | Funzione |
|------|----------|
| `MR_DistanzaTemperatura.ino` | Programma principale: coordina i moduli |
| `Config.h` | Pin, credenziali Wi-Fi e costanti |
| `Misura.h` | Struttura dati con i risultati di una misura |
| `Temperatura.h/.cpp` | Sensore DS18B20 |
| `Ultrasuoni.h/.cpp` | Sensore HC-SR04 e calcolo della distanza |
| `Display.h/.cpp` | Display LCD I²C |
| `Led.h/.cpp` | LED di stato |
| `Rete.h/.cpp` | Connessione Wi-Fi |
| `ServerWeb.h/.cpp` | Pagina web e dati JSON (`/dati`) |

## Note importanti

- Non pubblicare su GitHub la password reale del Wi-Fi: in `Config.h` lasciare valori fittizi.
- Se il display resta vuoto, provare l'indirizzo I²C `0x3F` al posto di `0x27`.
- Librerie da installare: `OneWire`, `DallasTemperature`, `LiquidCrystal I2C`.
- Scheda da selezionare in Arduino IDE: *ESP32 Dev Module*.
