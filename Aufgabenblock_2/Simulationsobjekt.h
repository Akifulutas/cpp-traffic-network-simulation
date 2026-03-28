#ifndef SIMULATIONSOBJEKT_H_
#define SIMULATIONSOBJEKT_H_  // Präprozessor-Direktive, um eine doppelte Einbindung der Header-Datei zu verhindern.

#include <string>    // Bibliothek für Zeichenketten.
#include <iostream>  // Bibliothek für Ein- und Ausgabeoperationen.
#include <iomanip>   // Bibliothek für formatierte Ausgabe.
#include <limits>    // Bibliothek für numerische Grenzwerte.
//abstrackte klasse oberklasse
using namespace std;

extern double dGlobaleZeit;  // Globale Variable für die Simulationszeit.

// Die Klasse "Simulationsobjekt" dient als abstrakte Basisklasse für alle Simulationsobjekte.
class Simulationsobjekt {
protected:
    const int p_iID;        // Einzigartige ID des Objekts, kann nach Initialisierung nicht verändert werden.
    static int p_iMaxID;    // Statische Variable zur Vergabe der IDs für neue Objekte.
    string p_sName;         // Name des Simulationsobjekts.
    double p_dZeit;         // Zeitpunkt der letzten Aktualisierung des Objekts.

public:
    // Standardkonstruktor: Erstellt ein Objekt mit einer automatisch zugewiesenen ID und einem leeren Namen.
    Simulationsobjekt();

    // Konstruktor mit Namensübergabe.
    Simulationsobjekt(string);

    // Destruktor: Gibt eine Meldung aus, wenn ein Objekt zerstört wird.
    ~Simulationsobjekt();

    // Virtuelle Methode zur Ausgabe der Objektdaten. Kann in Unterklassen überschrieben werden.
    virtual void vAusgeben(ostream&) const;

    // Rein virtuelle Methode für die Simulation des Objekts.
    // Muss in abgeleiteten Klassen implementiert werden.
    virtual void vSimulieren() = 0;

    // Vergleichsoperator "==", überprüft, ob zwei Simulationsobjekte dieselbe ID haben.
    virtual bool operator==(const Simulationsobjekt&);
};

#endif /* SIMULATIONSOBJEKT_H_ */  // Ende des Include-Guards.
