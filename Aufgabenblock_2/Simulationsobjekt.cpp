#include "Simulationsobjekt.h"  // Header-Datei für die Klasse Simulationsobjekt.
#include <string>               // Bibliothek für Zeichenketten.
#include <iostream>             // Bibliothek für Ein- und Ausgabeoperationen.
#include <iomanip>              // Bibliothek für Formatierungen.

using namespace std;  // Nutzung des Standard-Namespace für einfachere Schreibweise.

double dGlobaleZeit = 0.0;  // Globale Variable zur Speicherung der Simulationszeit.

int Simulationsobjekt::p_iMaxID = 0;  // Statische Variable zur Vergabe einzigartiger IDs für Simulationsobjekte.

// Standardkonstruktor für ein Simulationsobjekt.
// Initialisiert die ID basierend auf der statischen Variablen p_iMaxID, setzt den Namen auf einen leeren String
// und übernimmt die aktuelle Simulationszeit.
Simulationsobjekt::Simulationsobjekt()
    : p_iID(p_iMaxID), p_sName(""), p_dZeit(dGlobaleZeit) {
    p_iMaxID++;  // Erhöht die ID für das nächste Simulationsobjekt.
    cout << "Neues Simulationsobjekt " << p_iID << " wurde erstellt" << endl;
}

// Konstruktor mit Namensübergabe.
// Initialisiert das Simulationsobjekt mit einem Namen und einer eindeutigen ID.
Simulationsobjekt::Simulationsobjekt(string sName)
    : p_iID(p_iMaxID), p_sName(sName), p_dZeit(dGlobaleZeit) {
    p_iMaxID++;  // Erhöht die ID für das nächste Simulationsobjekt.
    cout << "Neues Simulationsobjekt " << p_iID << ", " << p_sName << " wurde erstellt" << endl;
}

// Destruktor der Klasse.
// Wird aufgerufen, wenn ein Simulationsobjekt zerstört wird.
Simulationsobjekt::~Simulationsobjekt() {
    cout << "Simulationsobjekt " << p_iID << " wird geloescht" << endl;
}

// Methode zur Ausgabe der Objektdaten.
// Gibt die ID und den Namen eines Simulationsobjekts in formatierten Spalten aus.
void Simulationsobjekt::vAusgeben(ostream& o) const {
    o << setiosflags(ios::left) << setw(7) << p_iID
      << resetiosflags(ios::left) << setw(20) << p_sName;
}

// Überladung des Vergleichsoperators "==".
// Vergleicht zwei Simulationsobjekte basierend auf ihrer eindeutigen ID.
bool Simulationsobjekt::operator==(const Simulationsobjekt& simObjekt) {
    return this->p_iID == simObjekt.p_iID;
}


