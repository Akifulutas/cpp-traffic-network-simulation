#pragma once
#include <string>
#include <iostream>
#include <iomanip>

using namespace std;

extern double dGlobaleZeit; // Globalzeit der Simulation (extern: um variable auch ausserhalb anderer Klassen zu benutzen)

class Fahrzeug
{
public:
	Fahrzeug() ; // Default Konstruktor
	Fahrzeug(string sName); // Konstruktor zum Initialisieren des Objektnamens 
	Fahrzeug(string sName, double dMaxSpeed); // Konstruktor zum Initialisieren des Objektnamens und der max. Geschw.
	virtual ~Fahrzeug(); // Destruktor
	virtual void vAusgeben(ostream& out) const;
	virtual void vKopf(); // siehe cpp
	virtual void vSimulieren(); // 
	virtual double dTanken(double dMenge = 0.0);
	virtual double dGeschwindigkeit() const;
	bool operator<(const Fahrzeug& fahrzeug1) const;
	void operator=(const Fahrzeug& fahrzeug2);
	Fahrzeug(const Fahrzeug&) = delete; 
	/* Copy - Konstruktor wird aufgerufen wenn eine Variable an eine Methode nicht als Referenz uebergeben wird.
	Beim Copy-Konstruktor wird auch die ID kopiert, was auf jeden Fall nicht passieren darf,
	da beim loeschen der Objekte die Ptr nicht mitgeloescht werden, was zu einem chaos fuehren wuerde.*/
	int iGetID();
	string sGetName();
	
protected:
	const int p_iID; // ID des Fahrzeugs		
	double p_dMaxGeschwindigkeit = 0; // geschwindigkeit des Fahrzeugs
	double p_dGesamtStrecke = 0; // zurückgelegte Strecke
	double p_dGesamtZeit = 0; // Gesamtzeit des Fahrzeugs

	double p_dZeit = 0; // Letzte gemessene Zeit des Fahrzeugs
	string p_sName = ""; // Name des Fahrzeuges

private:
	static inline int p_iMaxID = 0;
	/* --> Hochzaehlende Klassenvariable. Durch "static inline" wird vereinfacht erklaert
	eine neue ID als kopie fuer jedes neu konstruiertes Objekt erstellt*/
};

ostream& operator<<(ostream& out, const Fahrzeug& f);