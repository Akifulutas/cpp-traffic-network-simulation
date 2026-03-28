#include "Fahrrad.h"

// Standardkonstruktor
Fahrrad::Fahrrad(){ 
}

// Destruktor
Fahrrad::~Fahrrad() { 
	//cout << endl << endl << "Das Fahrrad mit dem Namen '" << p_sName << "' und ID " << p_iID << " wurde geloescht.";
}

// Konstruktor zum erstellen eines Objekts aus der Klasse Fahrrad 
Fahrrad::Fahrrad(string sName, double dMaxSpeed) : 
	Fahrzeug(sName, dMaxSpeed) {
	//cout << "Fahrrad mit dem Namen '" << p_sName << "' und ID " << p_iID << " wurde erstellt." << endl << endl;
}

// da man Fahrzeuge ohne Tank nicht tanken kann wird hier immer standardmaessig 0Liter zurckgegeben
double Fahrrad::dTanken(double dMenge) { 
	cout << "-" << p_sName << "-" << endl;
	cout << "0liter" << endl << endl;
	return 0;
}

// Funktion mit der alle 20km, die mit dem Fahrrad gefahren wurden, die MaxGeschwindigkeit um 10% abnimmt
double Fahrrad::dGeschwindigkeit() const {

	if (p_dGesamtStrecke >= 20) {
		double dSpeed = pow(0.9, (int)p_dGesamtStrecke/20) * p_dMaxGeschwindigkeit; // MaxGeschwindigkeit  * 0,9^(Gesamstrecke/20)

		if (dSpeed >= 12) { // MaxGeschwindikeit darf maximal auf 12km/h sinken
			return dSpeed;
		}
		else {
			return 12.0;
		}
	}
	else {
		return p_dMaxGeschwindigkeit;
	}
}
