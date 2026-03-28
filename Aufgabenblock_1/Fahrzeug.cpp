#include "Fahrzeug.h"
using namespace std;


// Standardkonstruktor
Fahrzeug::Fahrzeug(): 
	p_sName(""), p_iID(p_iMaxID++) {
	
	cout << "Ein Fahrzeug mit dem Namen " << p_sName << " mit der ID " << p_iID <<
		" wurde mit dem Standardkonstruktor erstellt." << endl << endl;
}


// Desktruktor
Fahrzeug::~Fahrzeug() {	

	cout << endl << endl << "Das Fahrzeug " << p_sName << " mit der ID " << p_iID << " wurde geloescht";
}


// Konstruktor zum Initialisieren des Objektnamens
Fahrzeug::Fahrzeug(string sName): 
	p_sName(sName), p_iID(p_iMaxID++) {

	cout << "Ein Fahrzeug mit dem Namen:" << p_sName << " mit der ID " << p_iID << " wurde erstellt." << endl << endl;
}


// Konstruktor zum Initialisieren des Objektnamens und dessen Geschwindigkeit
Fahrzeug::Fahrzeug(string sName, double dmaxSpeed): 
	p_sName(sName), p_iID(p_iMaxID++), p_dMaxGeschwindigkeit((dmaxSpeed > 0) ? dmaxSpeed : dmaxSpeed * -1){

	cout << "Ein Fahrzeug mit dem Namen " << p_sName << " mit der ID " << p_iID << " wurde erstellt." << endl << endl;
}


// Funktion zum Ausgeben fahrzeugspezifischer Daten
void Fahrzeug::vAusgeben(ostream& out) const {

	out << resetiosflags(ios::left);
	out << setiosflags(ios::left);
	out << fixed;
	out << endl << setw(1) << "" << setw(7) << p_iID << setw(15) << p_sName << setw(28) << setprecision(2) << p_dMaxGeschwindigkeit << setw(29) << dGeschwindigkeit() << setw(20) << p_dGesamtStrecke << setw(12) << p_dZeit << setw(17) << p_dGesamtZeit << setw(21);
}


// Funktion zum Ausgeben des Kopfes der Tabelle beim Ausgeben der fahrzeugspezifischen Daten
void Fahrzeug::vKopf() {
/*
ID  Name        MaxGeschwindigkeit   Gesamtstrecke
----------------------------------------------------
1	PKW1			  40.00			   0.00
2	AUTO3			  30.00			   0.00
*/

	cout << resetiosflags(ios::left);
	cout << setiosflags(ios::left);
	
	cout << endl << setw(1) << "" << setw(7) << "ID" << setw(15) << "Name" << setw(28) << "MaxGeschwindigkeit(km/h)" << setw(29)<< "akt. Geschwindigkeit(km/h)" << setw(20) << "Gesamstrecke(km)" << setw(12) << "Zeit(h)" << setw(17) << "Gesamtzeit(h)" << setw(21) << "Gesamtverbrauch(l)" << "akt.Tankinhalt(l)" << endl;
	cout << "-------------------------------------------------------------------------------------------------------------------------------------------------------------------------";
}


// Simulationsfunktion
void Fahrzeug::vSimulieren() {

	if (dGlobaleZeit > p_dZeit) {
		double dFahrzeit = dGlobaleZeit - p_dZeit; // Berechnung der Fahrzeit durch Differenz aus Eechtzeit und Fahrtzeit der letzten Simulation
		double dNeueStrecke = dFahrzeit * dGeschwindigkeit(); // Berechnung der zurückgelegten Strecke
		p_dGesamtStrecke = p_dGesamtStrecke + dNeueStrecke; // Anpassung der Gesamtstrecke
		p_dGesamtZeit = p_dGesamtZeit + dFahrzeit; // Anpassung der Fahrtzeit
		p_dZeit = dGlobaleZeit; // Anpassung der letzten Fahrteit des Fahrzeugs
	}
}

// Tankenfunktion. Zusaetzliche funktionalitaeten sind in den Unterklassen implementiert
double Fahrzeug::dTanken(double dMenge) {

	return 0;
}

// Gibt die aktuelle Geschwindigkeit des Fahrzeugs zurück. Die Geschw. aendert sich dynamisch in der Unterklasse Fahrraeder
double Fahrzeug::dGeschwindigkeit() const {
	return p_dMaxGeschwindigkeit;
}

// Ueberladung des Ausgabeoperators. Objekte werden durch "<<" ausgegeben.
ostream& operator<<(ostream& out, const Fahrzeug& f) {
	f.vAusgeben(out);
	return out;
}

// Ueberladung des Vergleichsoperators. Liefert true falls zureuckgelegte Strecke des aktuellen Objekts kleiner ist als die vom Vergleichsobjekt
bool Fahrzeug::operator<(const Fahrzeug& fahrzeug1) const {

	if (this->p_dGesamtStrecke < fahrzeug1.p_dGesamtStrecke){
		return true;
	}
	else {
		return false;
	}
}


// Ueberladung des Zuweisungsoperators. Kopieren der Stammdaten die bei Erstellung festgelegt werden (Name & MaxGeschw)
void Fahrzeug::operator=(const Fahrzeug& fahrzeug2) {
	
	// Da die ID eine konstante Variable ist kann sie nicht bearbeitet werden.

	this->p_dMaxGeschwindigkeit = fahrzeug2.p_dMaxGeschwindigkeit;
	this->p_sName = fahrzeug2.p_sName;

	/*Wenn keine eigene Definition des Operators erstellt werden wuerde,
	dann wuerde sonst unser bereits geloeschter Copy-Konstruktor die ID mitkopieren,
	was bei wir bei unserer eigenen Definition hier vermeiden wollen.
	*/
}

// Gibt ID des Fahrzeugs zurueck
int Fahrzeug::iGetID() {
	int ID = p_iID;
	return ID;
}

// Gibt Name des Fahrzeugs zurueck
string Fahrzeug::sGetName() {
	string sName = p_sName;
	return sName;
}
