// =====================================================================
//  Misura.h  -  Struttura dati condivisa tra i moduli
// =====================================================================
//  Una "struct" e' un contenitore che raggruppa piu' variabili sotto un
//  unico nome. Qui raggruppiamo tutti i risultati di una misura, cosi'
//  i moduli (display, web...) si passano un solo oggetto.
// =====================================================================

#pragma once

struct Misura {
  float temperaturaC;       // temperatura in gradi Celsius
  float velocitaSuonoMs;    // velocita' del suono in metri al secondo
  float distanzaCm;         // distanza in centimetri
  bool  temperaturaValida;  // true se il DS18B20 ha risposto correttamente
  bool  distanzaValida;     // true se la distanza e' nell'intervallo previsto
};
