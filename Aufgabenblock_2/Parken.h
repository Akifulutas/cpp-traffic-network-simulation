#ifndef PARKEN_H_
#define PARKEN_H_  // Diese Präprozessor-Direktiven verhindern die mehrfache Einbindung der Header-Datei ("Include-Guard").
// Dadurch wird sichergestellt, dass die Datei nur einmal in einem Übersetzungseinheit eingebunden wird.

#pragma once  // Alternative zu #ifndef/#define, um Mehrfacheinbindungen zu vermeiden (nicht immer notwendig, aber oft verwendet).

#include "Verhalten.h"  // Die Klasse "Parken" erbt von "Verhalten", daher muss diese Header-Datei eingebunden werden.


// Die Klasse "Parken" ist eine Unterklasse von "Verhalten". Sie repräsentiert das Parkverhalten eines Fahrzeugs.
class Parken : public Verhalten {
public:
    // Konstruktor: Initialisiert ein "Parken"-Objekt mit einem Verweis auf ein "Weg"-Objekt und einem Startzeitpunkt.
    Parken(Weg&, double);

    // Destruktor: Wird aufgerufen, wenn das Objekt zerstört wird.
    ~Parken();

    // Methode zur Berechnung der zurückgelegten Strecke eines Fahrzeugs während des Parkens.
    double dStrecke(Fahrzeug&, double);

private:
    double p_dStartZeitPunkt;  // Speichert den Zeitpunkt, ab wann das Fahrzeug losfahren kann.
};

#endif /* PARKEN_H_ */  // Ende des Include-Guards.
