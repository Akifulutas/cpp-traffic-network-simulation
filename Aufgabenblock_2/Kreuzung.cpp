#include "Kreuzung.h"
#include "Fahrzeug.h"
#include "Simulationsobjekt.h"
#include "Weg.h"
#include <random>  // Für die Zufallszahlengenerierung
#include <iterator>
#include <memory>
#include <iomanip>

using namespace std;
extern double dGlobaleZeit;  // Globale Simulationszeit

// Standardkonstruktor der Klasse "Kreuzung"
// Erbt vom "Simulationsobjekt" und initialisiert die Tankstelle mit 1000 Einheiten Treibstoff.
Kreuzung::Kreuzung() : Simulationsobjekt::Simulationsobjekt(), p_dTankstelle(1000) {
}

// Konstruktor mit Namen für die Kreuzung
Kreuzung::Kreuzung(string sName) : Simulationsobjekt::Simulationsobjekt(sName), p_dTankstelle(1000) {
}

// Destruktor (Hier keine spezielle Implementierung erforderlich)
Kreuzung::~Kreuzung() {
}

// Tankt ein Fahrzeug an der Kreuzung auf, falls genügend Treibstoff vorhanden ist.
void Kreuzung::vTanken(Fahrzeug& f) {
	if (p_dTankstelle > 0.0) {  // Überprüfung, ob Treibstoff verfügbar ist
		double dGetankt = f.dTanken();  // Fahrzeug tankt
		p_dTankstelle -= dGetankt;  // Reduziert die Tankstellen-Kapazität
		if (p_dTankstelle < 0.0)  // Sicherstellen, dass die Tankstelle nicht negativ wird
			p_dTankstelle = 0.0;
	}
}



// Simuliert die Kreuzung, indem alle verbundenen Wege simuliert werden.
void Kreuzung::vSimulieren() {
	for (auto w : p_pWege) {  // Geht durch alle Wege, die zur Kreuzung gehören
		w->vSimulieren();  // Simuliert den aktuellen Weg
	}
}

// Nimmt ein neues Fahrzeug an der Kreuzung an und weist ihm einen Startweg zu.
void Kreuzung::vAnnahme(unique_ptr<Fahrzeug> f, double dZeit) {
	vTanken(*f);  // Fahrzeug wird betankt (falls nötig)
	auto AbgWeg = p_pWege.front();  // Wählt den ersten Weg aus der Liste
	AbgWeg->vAnnahme(move(f), dZeit);  // Übergibt das Fahrzeug an den ausgewählten Weg
}

// Gibt den Namen der Kreuzung zurück.
string Kreuzung::sGetName() {
	return p_sName;
}

// Gibt den verbleibenden Treibstoffinhalt der Kreuzung zurück.
double Kreuzung::dGetInhalt() {
	return p_dTankstelle;
}

// Wählt zufällig einen Weg aus, der von der Kreuzung ausgeht (mit Ausnahme des Rückwegs).
Weg& Kreuzung::pZufaelligerWeg(Weg& strasse) {
	if (this->p_pWege.size() <= 2) {  // Falls es nur zwei Wege gibt, wähle den ersten
		return *p_pWege.front();
	}

	int random = this->p_pWege.size();  // Anzahl der verfügbaren Wege
	static mt19937 device(time(0));  // Zufallszahlengenerator
	uniform_int_distribution<int> dist(1, random);  // Verteilung von 1 bis Anzahl der Wege
	int i = dist(device);  // Zufällige Auswahl eines Weges

	auto it = this->p_pWege.begin();
	advance(it, i - 1);  // Setzt den Iterator auf den zufällig ausgewählten Weg

	if (*it == strasse.getRueckweg()) {  // Falls der gewählte Weg der Rückweg ist, erneut wählen
		return this->pZufaelligerWeg(strasse);
	}

	return **it;  // Rückgabe des gewählten Wegs
}

// Erstellt eine bidirektionale Verbindung zwischen zwei Kreuzungen.
void Kreuzung::vVerbinde(string sHinweg, string sRueckweg, double dLaenge,shared_ptr<Kreuzung> pkStart, shared_ptr<Kreuzung> pkZiel, Tempolimit limit) {

	// Erstellt zwei Wege (Hinweg & Rückweg)
	shared_ptr<Weg> Hinweg = make_shared<Weg>(sHinweg, dLaenge, limit, pkZiel);
	shared_ptr<Weg> Rueckweg = make_shared<Weg>(sRueckweg, dLaenge, limit, pkStart);

	// Setzt die Verknüpfung der Wege (jeder Weg kennt seinen Rückweg)
	Hinweg->setRueckweg(Rueckweg);
	Rueckweg->setRueckweg(Hinweg);

	// Fügt die Wege zur jeweiligen Kreuzung hinzu
	pkStart->p_pWege.push_back(move(Hinweg));
	pkZiel->p_pWege.push_back(move(Rueckweg));
}

// Überladener Operator für die Ausgabe einer Kreuzung.
ostream& operator<<(ostream& o, const Kreuzung& kz) {
	kz.vAusgeben(o);  // Gibt die Informationen der Kreuzung aus
	return o;
};
