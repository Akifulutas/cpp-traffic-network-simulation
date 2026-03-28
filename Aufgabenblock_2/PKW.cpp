#pragma once  // Stellt sicher, dass diese Datei nur einmal im Übersetzungsprozess eingebunden wird.

#include <iostream>   // Für Ein- und Ausgabeoperationen.
#include <string>     // Für Zeichenketten.
#include <memory>     // Für Smart Pointer.
#include <vector>     // Für dynamische Arrays.
#include <iomanip>    // Für die Formatierung von Ausgaben.
#include <limits>     // Für numerische Grenzwerte.
#include <cmath>      // Für mathematische Operationen.

#include "PKW.h"         // Header-Datei für die Klasse PKW.
#include "Weg.h"         // Header-Datei für die Klasse Weg.
#include "Fahrzeug.h"    // Header-Datei für die Basisklasse Fahrzeug.
#include "Verhalten.h"   // Header-Datei für das Verhalten von Fahrzeugen.
#include "Losfahren.h"   // Header-Datei für die Losfahren-Exception.
#include "Streckenende.h"// Header-Datei für das Streckenende-Handling.
#include "SimuClient.h"  // Bibliothek für die Simulation.

using namespace std; // Erlaubt die Nutzung der Standard-Namespace ohne "std::".

extern double dGlobaleZeit;  // Eine externe Variable für die aktuelle Simulationszeit.

// Konstruktor mit Parametern für die PKW-Klasse.
// Setzt den Namen, die maximale Geschwindigkeit, den Verbrauch und das Tankvolumen.
PKW::PKW(string sName, double dMaxGeschwindig, double dVerbrauch, double dTankvolumen)
    : Fahrzeug(sName, dMaxGeschwindig),  // Initialisiert die Basisklasse Fahrzeug.
      p_dVerbrauch(dVerbrauch),         // Initialisiert den Verbrauch.
      p_dTankvolumen(dTankvolumen),     // Initialisiert das Tankvolumen.
      p_dTankinhalt(dTankvolumen / 2)   // Setzt den Tankinhalt auf die Hälfte des Tankvolumens.
{
    cout << "PKW erstellt\n";  // Gibt eine Bestätigung aus, dass ein PKW-Objekt erstellt wurde.
}

// Standard-Konstruktor, wenn keine Parameter übergeben werden.
PKW::PKW()
    : Fahrzeug::Fahrzeug(),  // Ruft den Standardkonstruktor der Basisklasse Fahrzeug auf.
      p_dVerbrauch(10),       // Standardwert für den Verbrauch (10 l/100 km).
      p_dTankvolumen(50),     // Standardwert für das Tankvolumen (50 Liter).
      p_dTankinhalt(25)       // Setzt den Tankinhalt auf 25 Liter.
{
}

// Methode zum Tanken eines PKW.
double PKW::dTanken(double dMenge) {
    double dVorTanken = p_dTankinhalt;  // Speichert den Tankinhalt vor dem Tanken.

    // Falls die zu tankende Menge gültig ist (nicht unendlich).
    if (dMenge < numeric_limits<double>::infinity()) {
        if (dVorTanken + dMenge < p_dTankvolumen)  // Falls der Tank nicht überfüllt wird.
            p_dTankinhalt += dMenge;
        else
            p_dTankinhalt = p_dTankvolumen;  // Falls der Tank voll ist.
    }
    else
        p_dTankinhalt = p_dTankvolumen;  // Falls unendlich übergeben wurde, Tank wird voll gemacht.

    return p_dTankinhalt - dVorTanken;  // Gibt die tatsächlich getankte Menge zurück.
}

// Zeichnet den PKW auf der Strecke.
void PKW::vZeichnen(const Weg& w) const {
    double dPos = p_dAbschnittStrecke / w.dGetLaenge();  // Berechnet die Position des PKW auf dem Weg.

    if (dPos < 0) dPos = 0;
    if (dPos > 1) dPos = 1;

    // Zeichnet das Fahrzeug auf dem Weg.
    bZeichnePKW(p_sName, w.sGetName(), dPos, p_dGeschwindigkeit, p_dTankinhalt);
}

// Simulationsmethode für das Verhalten des PKW.
void PKW::vSimulieren() {
    if (p_dZeit == dGlobaleZeit) {
        // Falls die Zeit bereits aktuell ist, passiert nichts.
    }
    else if (bDoubleVergleich(p_dTankinhalt, 0.0) or p_pVerhalten->dStrecke(*this, p_dZeit) == 0.0)
        p_dZeit = dGlobaleZeit;  // Falls kein Sprit oder keine Strecke vorhanden ist, bleibt das Fahrzeug stehen.
    else {
        double dStrecke = p_pVerhalten->dStrecke(*this, p_dZeit);  // Berechnet die gefahrene Strecke.

        // Reduziert den Tankinhalt entsprechend dem Verbrauch.
        p_dTankinhalt -= (dStrecke / 100) * p_dVerbrauch;
        if (p_dTankinhalt < 0)
            p_dTankinhalt = 0;

        // Aktualisiert die Fahrstrecke und Zeit.
        p_dAbschnittStrecke += dStrecke;
        p_dGesamtStrecke += dStrecke;
        p_dGesamtZeit += dStrecke / dGeschwindigkeit();
        p_dZeit = dGlobaleZeit;
    }
}

// Gibt die Informationen des PKW auf dem Bildschirm aus.
void PKW::vAusgeben(ostream& o) const {
    Fahrzeug::vAusgeben(o);  // Ruft die Methode der Basisklasse auf.
    o << setw(20) << p_dGesamtStrecke * p_dVerbrauch / 100 << setw(15) << p_dTankinhalt;
}

// Hilfsfunktion zum Vergleich von zwei double-Werten mit einer Toleranz.
bool bDoubleVergleich(double dWertA, double dWertB, double dToleranz) {
    return fabs(dWertA - dWertB) < dToleranz;
}

// Überladung des << Operators für die Ausgabe eines PKW-Objekts.
ostream& operator<<(ostream& o, const PKW& p) {
    p.vAusgeben(o);  // Ruft die Ausgabe-Methode auf.
    return o;
};
