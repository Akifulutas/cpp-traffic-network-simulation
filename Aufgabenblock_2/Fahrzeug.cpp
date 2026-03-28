#pragma once  // Verhindert das mehrfache Einbinden der Datei

#include "Fahrzeug.h"
#include "Weg.h"
#include "Parken.h"
#include "Fahren.h"
#include "Losfahren.h"
#include "Streckenende.h"
#include <iostream>
#include <string>
#include <memory>
#include <vector>
#include <iomanip>
#include <limits>
#include <cmath>
using namespace std;

// Globale Variable für die Simulationszeit
extern double dGlobaleZeit;

// Standardkonstruktor: Initialisiert ein Fahrzeug mit Standardwerten
Fahrzeug::Fahrzeug()
	: Simulationsobjekt::Simulationsobjekt(),
	  p_dMaxGeschwindigkeit(40),
	  p_dGeschwindigkeit(p_dMaxGeschwindigkeit),
	  p_dGesamtStrecke(0),
	  p_dGesamtZeit(0),
	  p_dAbschnittStrecke(0),
	  p_bGeparkt(false)
{
}

// Konstruktor mit Name als Parameter, Geschwindigkeit bleibt Standard (40 km/h)
Fahrzeug::Fahrzeug(string sName)
	: Simulationsobjekt::Simulationsobjekt(sName),
	  p_dMaxGeschwindigkeit(40),
	  p_dGeschwindigkeit(p_dMaxGeschwindigkeit),
	  p_dGesamtStrecke(0),
	  p_dGesamtZeit(0),
	  p_dAbschnittStrecke(0),
	  p_bGeparkt(false)
{
}

// Konstruktor mit Name und Maximalgeschwindigkeit
Fahrzeug::Fahrzeug(string sName, double dMaxGeschwindig)
	: Simulationsobjekt(sName),
	  p_dMaxGeschwindigkeit(dMaxGeschwindig > 0 ? dMaxGeschwindig : 40),
	  p_dGeschwindigkeit(p_dMaxGeschwindigkeit),
	  p_dGesamtStrecke(0),
	  p_dGesamtZeit(0),
	  p_dAbschnittStrecke(0),
	  p_bGeparkt(false)
{
}

// Destruktor: Gibt eine Meldung aus, wenn ein Fahrzeug gelöscht wird
Fahrzeug::~Fahrzeug() {
	cout << "'Fahrzeug' " << p_iID << " wird gelöscht" << endl;
}

// Gibt den Namen des Fahrzeugs zurück
string Fahrzeug::getName()
{
	return p_sName;
}

// Zeichnet das Fahrzeug (leere Implementierung, wird in Unterklassen überschrieben)
void Fahrzeug::vZeichnen(const Weg&) const
{
};

// Simuliert die Bewegung des Fahrzeugs
void Fahrzeug::vSimulieren()
{
	if (p_dZeit == dGlobaleZeit)
	{
		// Wenn das Fahrzeug bereits für diesen Zeitschritt simuliert wurde, gibt es eine Meldung aus
		cout << "Fahrzeug mit ID " << p_iID << " wurde bereits zu diesem Zeitpunkt simuliert." << endl;
	}
	else
	{
		// Berechnung der Zeitdifferenz
		double dZeitDelta = dGlobaleZeit - p_dZeit;

		// Berechnung der zurückgelegten Strecke
		p_dGesamtStrecke += p_pVerhalten->dStrecke(*this, p_dZeit);
		p_dAbschnittStrecke += p_pVerhalten->dStrecke(*this, p_dZeit);
		p_dGesamtZeit += dZeitDelta;
		p_dZeit = dGlobaleZeit;

		cout << "Update: " << p_dGesamtStrecke << "km in " << p_dGesamtZeit << endl;
	}
}

// Berechnet die aktuelle Geschwindigkeit unter Berücksichtigung des Tempolimits
double Fahrzeug::dGeschwindigkeit()
{
	if (p_dGeschwindigkeit > p_pVerhalten->dGeschwindigkeitslimit())
		return p_pVerhalten->dGeschwindigkeitslimit();
	else
		return p_dGeschwindigkeit;
}

// Gibt die aktuelle Position des Fahrzeugs auf der Strecke zurück
double Fahrzeug::dGetPos()
{
	return p_dAbschnittStrecke;
}

// Gibt den Namen des Fahrzeugs zurück
string Fahrzeug::sGetName()
{
	return p_sName;
}

// Gibt die ID des Fahrzeugs zurück
int Fahrzeug::iGetId()
{
	return p_iID;
}

// Gibt eine Kopfzeile für die Fahrzeugliste aus
void Fahrzeug::vKopf()
{
	string linie(142, '-');
	cout << setw(7) << "ID"
		 << setw(20) << "Name"
		 << setw(30) << "Geschwindigkeit"
		 << setw(30) << "MaxGeschwindigkeit"
		 << setw(20) << "Gesamtstrecke"
		 << setw(20) << "Gesamtverbrauch"
		 << setw(15) << "Tankinhalt"
		 << endl << linie << endl;
}

// Gibt die Fahrzeugdaten aus
void Fahrzeug::vAusgeben(ostream& o) const
{
	Simulationsobjekt::vAusgeben(o);
	o << setw(30) << p_dGeschwindigkeit
	  << setw(30) << p_dMaxGeschwindigkeit
	  << setw(20) << p_dGesamtStrecke;
}

// Tankt das Fahrzeug (Standardimplementierung gibt einfach 0 zurück)
double Fahrzeug::dTanken(double dMenge)
{
	return 0.0;
}

// Überladung des Ausgabeoperators für die Fahrzeugklasse
ostream& operator<<(ostream& o, const Fahrzeug& fz)
{
	fz.vAusgeben(o);
	return o;
};

// Überladung des Vergleichsoperators für Fahrzeuge (Vergleich anhand der Gesamtstrecke)
bool operator<(const Fahrzeug& l, const Fahrzeug& r)
{
	return l.p_dGesamtStrecke < r.p_dGesamtStrecke;
}

// Überladung des Zuweisungsoperators für die Fahrzeugklasse
Fahrzeug& Fahrzeug::operator=(const Fahrzeug& f)
{
	p_dZeit = dGlobaleZeit;
	p_dGesamtStrecke = 0;
	const_cast<string&> (p_sName) = f.p_sName;
	const_cast<double&> (p_dMaxGeschwindigkeit) = f.p_dMaxGeschwindigkeit;
	p_dGeschwindigkeit = p_dMaxGeschwindigkeit;
	p_dGesamtZeit = 0;
	const_cast<int&>(p_iID) = p_iMaxID;
	p_iMaxID++;

	return *this;
};

// Setzt eine neue Strecke für das Fahrzeug (Standardverhalten: "Fahren")
void Fahrzeug::vNeueStrecke(Weg& w)
{
	p_dAbschnittStrecke = 0.0;
	p_pVerhalten = make_unique<Fahren>(w);
}

// Setzt eine neue Strecke für das Fahrzeug (Falls das Fahrzeug geparkt ist)
void Fahrzeug::vNeueStrecke(Weg& w, double dStartZeit)
{
	p_dAbschnittStrecke = 0.0;
	p_pVerhalten = make_unique<Parken>(w, dStartZeit);
}
