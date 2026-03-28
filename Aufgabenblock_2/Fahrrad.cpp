#pragma once  // Verhindert das mehrfache Einbinden der Header-Datei

#include "Fahrrad.h"
#include "Fahrzeug.h"
#include "SimuClient.h"  // Wird für die grafische Darstellung verwendet
#include "Losfahren.h"
#include "Streckenende.h"
#include "Verhalten.h"
#include "Weg.h"
#include <string>
using namespace std;

// Globale Simulationszeit (wird in anderen Dateien definiert)
extern double dGlobaleZeit;

// Konstruktor der Klasse "Fahrrad"
// Standardkonstruktor: Erbt den Konstruktor der Basisklasse "Fahrzeug"
Fahrrad::Fahrrad() : Fahrzeug::Fahrzeug() {}

// Konstruktor mit Parametern (Name und Maximalgeschwindigkeit)
// Übergibt die Werte an den Basiskonstruktor von "Fahrzeug"
Fahrrad::Fahrrad(string sName, double dMaxGeschwindig) : Fahrzeug(sName, dMaxGeschwindig) {
	cout << "Neues Fahrrad wurde erzeugt!";  // Konsolenausgabe, wenn ein neues Fahrrad erstellt wird
}

// Methode zur grafischen Darstellung des Fahrrads
void Fahrrad::vZeichnen(const Weg& w) const {
	double dPos = p_dAbschnittStrecke / w.dGetLaenge();  // Berechnung der relativen Position auf dem Weg

	// Sicherstellen, dass die Position im gültigen Bereich [0,1] bleibt
	if (dPos < 0) dPos = 0;
	if (dPos > 1) dPos = 1;

	// Grafische Darstellung des Fahrrads auf dem Bildschirm
	bZeichneFahrrad(p_sName, w.sGetName(), dPos, p_dGeschwindigkeit);
}

// Simulationsmethode des Fahrrads
void Fahrrad::vSimulieren() {
	Fahrzeug::vSimulieren();  // Ruft die Simulationsmethode der Basisklasse "Fahrzeug" auf
}
