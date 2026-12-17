// =====================================================================
//  Temperatura.ino  -  modulo per il sensore di temperatura DS18B20
// =====================================================================
//  Il DS18B20 comunica con un solo filo dati (protocollo 1-Wire) e
//  restituisce la temperatura gia' in gradi Celsius.
// =====================================================================

// Oggetto "oneWire": gestisce il protocollo 1-Wire sul pin PIN_DS18B20.
OneWire oneWire(PIN_DS18B20);

// Oggetto "sensoreTemp": usa oneWire per parlare con il DS18B20.
// "&oneWire" passa l'indirizzo dell'oggetto oneWire alla libreria.
DallasTemperature sensoreTemp(&oneWire);

// ---------------------------------------------------------------------
//  temperaturaInit(): da chiamare una volta nel setup()
// ---------------------------------------------------------------------
void temperaturaInit() {
  sensoreTemp.begin();             // avvia la libreria e cerca i sensori sulla linea
  sensoreTemp.setResolution(10);   // risoluzione 10 bit: precisione 0.25 gradi,
                                   // conversione piu' rapida (~190 ms invece di 750 ms)
}

// ---------------------------------------------------------------------
//  temperaturaLeggi(): legge la temperatura.
//  Parametro: "float &tempC" e' un RIFERIMENTO (la &): la funzione non
//  lavora su una copia ma modifica direttamente la variabile passata.
//  Ritorna: true se la lettura e' valida, false altrimenti.
// ---------------------------------------------------------------------
bool temperaturaLeggi(float &tempC) {
  sensoreTemp.requestTemperatures();               // ordina al sensore di misurare e attende
  float t = sensoreTemp.getTempCByIndex(0);        // legge il valore del primo sensore (indice 0)

  // DEVICE_DISCONNECTED_C e' il valore (-127) che la libreria restituisce se il
  // sensore e' scollegato. Il DS18B20 misura da -55 a +125 gradi: fuori e' un errore.
  // "||" significa OR: basta che UNA condizione sia vera.
  if (t == DEVICE_DISCONNECTED_C || t < -55.0 || t > 125.0) {
    return false;    // lettura NON valida: tempC non viene modificata
  }

  tempC = t;         // lettura valida: salva il valore nella variabile del chiamante
  return true;
}
