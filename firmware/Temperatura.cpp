// =====================================================================
//  Temperatura.cpp  -  Codice del modulo sensore di temperatura DS18B20
// =====================================================================
//  Il DS18B20 comunica con un solo filo dati (protocollo 1-Wire) e
//  restituisce la temperatura gia' in gradi Celsius.
// =====================================================================

#include "Temperatura.h"          // le dichiarazioni di questo modulo
#include "Config.h"               // per PIN_DS18B20
#include <OneWire.h>              // protocollo 1-Wire
#include <DallasTemperature.h>    // funzioni pronte per il DS18B20

// "static" = queste variabili sono PRIVATE del modulo: gli altri file non le vedono.
static OneWire oneWire(PIN_DS18B20);          // gestisce il protocollo 1-Wire sul pin del DS18B20
static DallasTemperature sensore(&oneWire);   // usa oneWire per parlare col sensore
                                              // ("&oneWire" passa l'indirizzo dell'oggetto)

// ---------------------------------------------------------------------
//  temperaturaInit(): da chiamare una volta nel setup()
// ---------------------------------------------------------------------
void temperaturaInit() {
  sensore.begin();             // avvia la libreria e cerca i sensori sulla linea
  sensore.setResolution(10);   // 10 bit: precisione 0.25 gradi, conversione veloce (~190 ms)
}

// ---------------------------------------------------------------------
//  temperaturaLeggi(): legge la temperatura.
//  "float &tempC" e' un RIFERIMENTO (la &): la funzione modifica
//  direttamente la variabile passata dal chiamante, non una copia.
//  Ritorna true se la lettura e' valida, false altrimenti.
// ---------------------------------------------------------------------
bool temperaturaLeggi(float &tempC) {
  sensore.requestTemperatures();             // ordina al sensore di misurare e attende
  float t = sensore.getTempCByIndex(0);      // legge il valore del primo sensore (indice 0)

  // DEVICE_DISCONNECTED_C (-127) e' il valore che la libreria restituisce se il sensore
  // e' scollegato. Il DS18B20 misura da -55 a +125 gradi: fuori da qui e' un errore.
  // "||" significa OR: basta che UNA condizione sia vera.
  if (t == DEVICE_DISCONNECTED_C || t < -55.0f || t > 125.0f) {
    return false;   // lettura NON valida: tempC non viene modificata
  }

  tempC = t;        // lettura valida: salva il valore nella variabile del chiamante
  return true;
}
