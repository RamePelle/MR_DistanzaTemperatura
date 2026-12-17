# MR_DistanzaTemperatura

## Obiettivo dell’esperienza

Realizzare un sistema che misuri la distanza di un oggetto con un sensore a ultrasuoni e tenga conto della temperatura nel calcolo, poiché questa influisce sulla velocità del suono. La misurazione sarà visualizzata su un display e su una pagina web.

## Componenti previsti
(Componenti che sono stati ipotizzati durante la stesura delle idee sul progetto)
- ESP32
- Sensore a ultrasuoni HC-SR04
- Sensore di temperatura DS18B20
- Display LCD 16×2 con adattatore I²C
- Breadboard e cavi di collegamento
- LED e resistenza da 1 kΩ

## Funzionamento

Il sensore a ultrasuoni invia un impulso e misura il tempo impiegato dall’eco per tornare. Il DS18B20 rileva la temperatura; il programma la utilizza per determinare la velocità del suono e calcolare la distanza. Poiché il tempo misurato comprende l’andata e il ritorno dell’impulso, se ne considera la metà nel calcolo.

La misurazione viene ripetuta ogni due secondi. Se la distanza calcolata non è valida, per esempio se è negativa o fuori dall’intervallo previsto, il sistema visualizza un messaggio di errore.

## Formule
Velocità del suono: v = 331.3 + 0.606 · T (m/s, T in °C)

Distanza: d = (t / 2) · v (il tempo t comprende andata e ritorno)

## Software e visualizzazione

Il programma dovrà gestire i sensori e il display, collegare l’ESP32 alla rete Wi-Fi e rendere disponibili i dati su una pagina web. La pagina mostrerà la distanza, la temperatura e la velocità del suono corrispondente a quella temperatura.

Per realizzare i collegamenti sarà necessario verificare il pinout dell’ESP32 e dei sensori. Il display I²C utilizza le linee dati e clock, oltre all’alimentazione e alla massa.
