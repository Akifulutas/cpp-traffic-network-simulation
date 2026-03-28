#include "PKW.h"

// Standardkonstruktor
PKW::PKW() {
}


// Konstruktor zum ertsellen eines PKW-Objektes
PKW::PKW(string sName, double dMaxSpeed, double dVerbrauch, double dTankvolumen) :
	Fahrzeug(sName, dMaxSpeed), p_dVerbrauch(dVerbrauch), p_dTankvolumen(dTankvolumen) {
	//cout << "Das Auto mit dem Namen '" << p_sName << "' und ID " << p_iID << " wurde erstellt." << endl << endl;
}

// Destruktor
PKW::~PKW(){
	//cout << endl << endl << "Das Auto mit dem Namen '" << p_sName << "' und ID " << p_iID << " wurde geloescht.";
}

// Ueberaden der dTanken()-Methode  aus der Oberklasse
double PKW::dTanken(double dMenge) {

	double dErlaubteMenge;
	dErlaubteMenge = p_dTankvolumen - p_dTankinhalt;
	
	cout << "-" << p_sName << "-" << endl;
	cout << "Tankvolumen: " << p_dTankvolumen << "liter" << endl;
	cout << "Aktueller Tankinhalt: " << p_dTankinhalt << "liter" << endl;

	if (dMenge == 0) { // Pruefe ob vom Benutzer ein Wert eingegeben Wurde. Falls if-statement true, dann wird standardmaessig vollgetankt
		p_dTankinhalt += dErlaubteMenge;
		dMenge = p_dTankinhalt; 

		cout << "Das Auto wird vollgetankt... ";
		cout << "Neuer Tankinhalt: " << p_dTankinhalt << "liter" << endl;
		cout << "Auf Wiedersehen! :*" << endl << endl << endl;
		return dMenge;
	}
	else { // Bei Benutzereingabe wird geprueft, ob die eingegebene Menge zu hoch ist
		while(dMenge > dErlaubteMenge) {
			cout << "Eingegebene Menge ist zu hoch.\nErlaubte Menge: " << dErlaubteMenge << "liter" << endl << endl;
			cout << "Geben sie die gewuenschte Tankmenge ein: ";
			cin >> dMenge;
		}
		p_dTankinhalt += dMenge;
		cout << dMenge << "liter wird getankt... ";
		cout << "Neuer Tankinhalt: " << p_dTankinhalt << "liter" << endl;
		cout << "Auf Wiedersehen! :*" << endl << endl << endl;
		return dMenge;
	}
}

// Simulationsfunktion der Klasse PKW mit zusaetzlicher Funktionalitaet (Tank)
void PKW::vSimulieren() {

	if (p_dTankinhalt > 0) { // Pruefe ob PKW Tank hat. Wenn ja wird dir Simulation ausgefuehrt
		double dFahrzeit = dGlobaleZeit - p_dZeit; // Berechnung der Fahrzeit durch Differenz aus Eechtzeit und Fahrtzeit der letzten Simulation
		Fahrzeug::vSimulieren();

		double p_dGesamtverbrauch; // Variable zum aktualisieren des atuellen Tankinhalts
		p_dGesamtverbrauch = p_dVerbrauch * dFahrzeit * p_dMaxGeschwindigkeit / 100; // Liter/100km * h * km/h
		p_dTankinhalt -= p_dGesamtverbrauch; // Aktualsieren des Tankinhalts
		
		if (p_dTankinhalt < 0) {
			p_dTankinhalt = 0;
		}

	}
	else {
		cout << endl << "Der Tank des PKWs " << p_sName << " mit der ID #" << p_iID << " ist leer.";
	}
}

// Funktion zum Ausgeben PKW spezifischer Daten
void PKW::vAusgeben(ostream& out) const {

	Fahrzeug::vAusgeben(out);
	out << p_dVerbrauch * p_dGesamtStrecke / 100 << p_dTankinhalt;
}
	
	
