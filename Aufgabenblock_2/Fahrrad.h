#ifndef FAHRRAD_H_
#define FAHRRAD_H_

#pragma once  // Verhindert das mehrfache Einbinden der Header-Datei

#include <string>
#include "Fahrzeug.h"

// Die Klasse "Fahrrad" erbt von "Fahrzeug"
// Diese Klasse repräsentiert ein Fahrrad in der Simulation.
class Fahrrad : public Fahrzeug {
public:
    // Konstruktoren für die Erzeugung eines Fahrrad-Objekts
    Fahrrad();  // Standardkonstruktor
    Fahrrad(string, double);  // Konstruktor mit Name und Maximalgeschwindigkeit

    // Überschreibt die Simulationsmethode der Basisklasse "Fahrzeug"
    void vSimulieren() override;

    // Methode zur grafischen Darstellung des Fahrrads auf einem Weg
    void vZeichnen(const Weg& w) const;
};

#endif /* FAHRRAD_H_ */
