#ifndef STRECKENENDE_H_
#define STRECKENENDE_H_  // Präprozessor-Direktive zur Vermeidung einer mehrfachen Einbindung der Header-Datei.

#pragma once  // Alternative Methode zur Vermeidung mehrfacher Einbindungen (optional, aber nicht zwingend notwendig).

#include "Fahrausnahme.h"  // Einbindung der Basisklasse "Fahrausnahme".

// Die Klasse "Streckenende" ist eine Unterklasse von "Fahrausnahme" und wird ausgelöst,
// wenn ein Fahrzeug das Ende eines Weges erreicht.
class Streckenende : public Fahrausnahme {
public:
    // Konstruktor: Erstellt ein "Streckenende"-Objekt mit Referenzen auf ein Fahrzeug und einen Weg.
    Streckenende(Fahrzeug& f, Weg& w);

    // Destruktor: Wird aufgerufen, wenn ein "Streckenende"-Objekt zerstört wird.
    ~Streckenende();

    // Methode zur Behandlung der Ausnahme "Streckenende".
    // Verschiebt das Fahrzeug auf einen neuen Weg oder eine Kreuzung, wenn es das Streckenende erreicht hat.
    void vBearbeiten();
};

#endif /* STRECKENENDE_H_ */  // Ende des Include-Guards.
