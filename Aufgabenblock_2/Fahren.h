#ifndef FAHREN_H_
#define FAHREN_H_

#pragma once  // Verhindert mehrfaches Einbinden der Header-Datei

#include "Verhalten.h"  // Basis-Klasse für verschiedene Fahrverhalten

// Die Klasse "Fahren" beschreibt das normale Fahrverhalten eines Fahrzeugs.
// Sie erbt von der Klasse "Verhalten" und implementiert deren Funktionalität.
class Fahren : public Verhalten {
public:
    // Konstruktor: Übergibt den zugehörigen Weg an die Basisklasse "Verhalten".
    Fahren(Weg&);

    // Destruktor: Kein spezieller Speicher wird reserviert, daher keine besondere Implementierung notwendig.
    ~Fahren();
};

#endif /* FAHREN_H_ */
