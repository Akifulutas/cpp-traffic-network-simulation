#ifndef PKW_H_
#define PKW_H_  // Diese Präprozessor-Direktiven verhindern eine mehrfache Einbindung der Header-Datei.
#pragma once   // Alternative Methode zur Vermeidung von mehrfachen Einbindungen (optional).

#include "Fahrzeug.h"  // Einbindung der Basisklasse "Fahrzeug".
#include <string>      // Bibliothek für die Nutzung von Zeichenketten.
#include <limits>      // Bibliothek für numerische Grenzwerte.

#define TOLERANZ 1e-6  // Definiert eine Toleranz für den Vergleich von Gleitkommazahlen.

using namespace std;  // Nutzung des Standard-Namespace, um "std::" zu vermeiden.

class Weg;  // Vorwärtsdeklaration der Klasse "Weg", um zyklische Abhängigkeiten zu vermeiden.

// Die Klasse "PKW" erbt von "Fahrzeug" und repräsentiert ein Auto mit einem Tank und Verbrauch.
class PKW : public Fahrzeug {
public:
    // Standard-Konstruktor
    PKW();

    // Konstruktor mit Parametern: Name, maximale Geschwindigkeit, Verbrauch und Tankvolumen.
    PKW(string, double, double, double dTankVolumen = 55);

    // Methode zum Tanken des Fahrzeugs. Falls keine Menge angegeben wird, wird der Tank vollständig gefüllt.
    double dTanken(double dMenge = numeric_limits<double>::infinity()) override;

    // Simulationsmethode für die Bewegung und den Verbrauch des PKWs.
    void vSimulieren() override;

    // Gibt Informationen zum PKW aus.
    void vAusgeben(ostream&) const override;

    // Zeichnet den PKW auf dem gegebenen Weg in der Simulation.
    void vZeichnen(const Weg&) const;

private:
    double p_dVerbrauch;    // Der Kraftstoffverbrauch in Litern pro 100 km.
    double p_dTankvolumen;  // Die maximale Tankkapazität in Litern.
    double p_dTankinhalt;   // Der aktuelle Tankinhalt in Litern.
};

// Überladung des << Operators für die Ausgabe eines PKW-Objekts.
ostream& operator<<(ostream&, const PKW&);

// Funktion zum Vergleich von zwei double-Werten unter Berücksichtigung einer Toleranz.
bool bDoubleVergleich(double, double, double dToleranz = TOLERANZ);

#endif /* PKW_H_ */  // Ende des Include-Guards.
