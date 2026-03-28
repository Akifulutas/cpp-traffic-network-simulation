#include "Verhalten.h"      // Header-Datei für die Klasse "Verhalten".
#include "Weg.h"            // Header-Datei für die Klasse "Weg".
#include "Fahrzeug.h"       // Header-Datei für die Klasse "Fahrzeug".
#include "PKW.h"            // Header-Datei für die Klasse "PKW".
#include "Streckenende.h"   // Header-Datei für die Klasse "Streckenende".
#include <string>           // Bibliothek für Zeichenketten.

using namespace std;  // Erlaubt die Nutzung der Standard-Namespace ohne "std::".

extern double dGlobaleZeit;  // Externe globale Variable für die aktuelle Simulationszeit.

// Konstruktor der Klasse "Verhalten".
// Initialisiert das Verhalten eines Fahrzeugs auf einem bestimmten Weg.
Verhalten::Verhalten(Weg& w) : p_pWeg(&w) { }

// Destruktor der Klasse "Verhalten". Da keine dynamische Speicherzuweisung erfolgt, bleibt er leer.
Verhalten::~Verhalten() { }

// Methode zur Berechnung der zurückgelegten Strecke eines Fahrzeugs innerhalb eines bestimmten Zeitraums.
double Verhalten::dStrecke(Fahrzeug& f, double zeit)
{
    // Berechnet die Strecke basierend auf der Zeitdifferenz und der Fahrzeuggeschwindigkeit.
    double dSdelta = (dGlobaleZeit - zeit) * f.dGeschwindigkeit();

    // Falls das Fahrzeug bereits am Ende der Strecke ist oder darüber hinausfährt, wird eine Ausnahme geworfen.
    if (bDoubleVergleich(p_pWeg->p_dLaenge, f.p_dAbschnittStrecke) || f.p_dAbschnittStrecke > p_pWeg->p_dLaenge)
    {
        throw Streckenende(f, *p_pWeg);  // Streckenende-Exception wird ausgelöst.
    }

    // Falls das Fahrzeug die Strecke noch nicht vollständig zurückgelegt hat, wird die berechnete Strecke zurückgegeben.
    if (dSdelta < p_pWeg->p_dLaenge - f.p_dAbschnittStrecke)
    {
        return dSdelta;
    }

    // Falls die berechnete Strecke größer als die verbleibende Streckenlänge ist, wird nur die verbleibende Strecke gefahren.
    return p_pWeg->p_dLaenge - f.p_dAbschnittStrecke;
}

// Methode zur Bestimmung des Geschwindigkeitslimits des aktuellen Weges.
double Verhalten::dGeschwindigkeitslimit()
{
    return p_pWeg->dGetTempoLimit();
}
