#include <iostream>
#include <string>
#include "Fahrzeug.h"
#include <vector>
#include "PKW.h"
#include "Fahrrad.h"

using namespace std;


double  dGlobaleZeit = 0.0;


void vAufgabe_1() 
{
	
	Fahrzeug* fahrzeug1 = new Fahrzeug("auto1");
	delete fahrzeug1;

	// Tests für Smart Pointer
	auto pfahrzeug1 = make_shared<Fahrzeug>("fahrzeug_1");
	auto pfahrzeug2 = make_shared<Fahrzeug>("fahrzeug_2");
	auto pfahrzeug3 = make_unique<Fahrzeug>("fahrzeug_3");
	auto pfahrzeug4 = make_unique<Fahrzeug>("fahrzeug_4");

	// Test use.count für shared_ptr
	// Mit use.count kann man ausgeben lassen, auf wie viele Objekte der shared_ptr zeigt
	cout << "fahrzeug1: " << pfahrzeug1.use_count() << endl;
	shared_ptr <Fahrzeug> pfahrzeug5 = pfahrzeug1;
	cout << "fahrzeug1: " << pfahrzeug1.use_count() << endl;

	// Test use.count für unique_ptr
	//cout << "fahrzeug1: " << pfahrzeug3.use_count() << endl;
	//unique_ptr <Fahrzeug> pfahrzeug7 = pfahrzeug3;
	//cout << "fahrzeug5: " << pfahrzeug7.use_count() << endl;


	// Vector mit unique_ptr, zum hinzufuegen von unique_ptr
	vector<unique_ptr<Fahrzeug>> fahrzeuge;
	//fahrzeuge.push_back(pfahrzeug4);
	fahrzeuge.push_back(move(pfahrzeug3)); // kann nur ptr speichern mit move operator
	fahrzeuge.clear(); // unique_ptr die dem vector hinzugefuegt wurden werden als erstes, nach clear(), geloescht


	// Vector mit shared_ptr, zum hinzufuegen von shared_ptr
	vector<shared_ptr<Fahrzeug>> vehicles;
	vehicles.push_back(move(pfahrzeug1)); //
	vehicles.push_back(pfahrzeug2);
	vehicles.clear(); // mit dem move operator wird die reihenfolge der objekte verschoben. Laut LIFO muesste pfahrzeug1 vor pfahrzeug2 geloescht werden, aber wegen des move() operators wird zuerst pfahrzeug1 geloescht.
					  // die Loeschung der shared_ptr im vector erfolgt nach clear
	
}

void vAufgabe_1a()
{
	// Erstelle vector
	vector <unique_ptr<Fahrzeug>> rennwagen;
	for (int i = 1; i <= 3; i++)
	{
		// Einlesen der Daten der Objekte
		string sName;
		double dSpeed; 
		
		cout << "Name des " << i << ". Fahrzeugs: ";
		cin >> sName;
		cout << "Maximale Geschwindigkeit des " << i << ". Fahrzeugs: ";
		cin >> dSpeed;
		// Hinzufufuegen der Objekte in den Vector
		rennwagen.push_back(move(make_unique<Fahrzeug>(sName, dSpeed)));
		cout << endl << endl;
	}
	
	double dZeitTakt = 0.25; // 1/4 h
	
	for (; dGlobaleZeit <= 2; dGlobaleZeit = dGlobaleZeit + dZeitTakt)
	{
		rennwagen[0]->vKopf();

		for (int i = 0; i < 3; i++)
		{
			// Testsimulation und Ausgabe der Fahrzeugspezifischen Daten
			rennwagen[i]->vSimulieren();
			//rennwagen[i]->vAusgeben();
		}
		cout << endl;
	}
	rennwagen.clear();
}

void vAufgabe_2() {

	
	int iFahrraeder = 0;
	int iAutos = 0;
	vector<unique_ptr<Fahrzeug>> fahrzeuge; // Man kann sowohl PKW als auch Fahrrad Objekte in einem Fahrzeugg-Vector speichern, da Fahrzeug die Basisklasse der beiden Unterklassen ist und somit PKW-und Fahrradobjekte gleichzeitig auch Fahrzeugobjekte sind.


	// Initialisierung de Anzahl an Fahrraederen
	cout << "Wie viele Fahrraeder sollen erstellt werden?" << endl;
	cin >> iFahrraeder;
	
	if (iFahrraeder != 0) {
		for (int i = 1; i <= iFahrraeder ; i++) {
			string sName;
			double dSpeed;

			cout << "Wie lautet der Name des " << i << ". Fahrrads?" << endl;
			cin >> sName;
			cout << "Was ist die max. Geschwindigkeit des " << i << ". Radfahrers?" << endl;
			cin >> dSpeed;

			fahrzeuge.push_back(move(make_unique<Fahrrad>(sName, dSpeed)));
		}
	}
	

	// Initialisierung der Anzahl an Autos
	cout << "Wie viele Autos sollen erstellt werden?" << endl;
	cin >> iAutos;

	if (iAutos != 0) {
		for (int i = 1; i <= iAutos ; i++) {
			string sName;
			double dSpeed;
			double dVerbrauch;

			cout << "Wie lautet der Name des " << i << ". Autos?" << endl;
			cin >> sName;
			cout << "Was ist die max. Geschwindigkeit des " << i << ". Autos?" << endl;
			cin >> dSpeed;
			cout << "Wie hoch ist der Verbrauch des " << i << ". Autos?" << endl;
			cin >> dVerbrauch;

			fahrzeuge.push_back(move(make_unique<PKW>(sName, dSpeed, dVerbrauch)));
		}
	}


	// Testsimulation
	if (fahrzeuge.size() != 0) {

		double dZeitTakt = 0.25; // 1/4 h

		for (; dGlobaleZeit <= 5; dGlobaleZeit = dGlobaleZeit + dZeitTakt)
		{
			if (dGlobaleZeit == 3) {
				for (int j = 0; j < fahrzeuge.size(); j++)
					fahrzeuge[j]->dTanken();
			}

			fahrzeuge[0]->vKopf();

			for (int i = 0; i < fahrzeuge.size(); i++)
			{
				fahrzeuge[i]->vSimulieren();
				cout << fahrzeuge[i];
			}
			cout << endl;
		}
		fahrzeuge.clear();
	}
}

void vAufgabe_3() {

	vector<unique_ptr<Fahrzeug>> fahrzeuge2;
	fahrzeuge2.push_back(move(make_unique<Fahrrad>("rennrad", 35)));
	fahrzeuge2.push_back(move(make_unique<PKW>("audi", 60, 5)));
	fahrzeuge2.push_back(move(make_unique<PKW>("porsche", 100, 13)));
	fahrzeuge2.push_back(move(make_unique<Fahrrad>("lahmesding", 28)));
	
	double dTakt = 0.25; 
	for (; dGlobaleZeit < 2; dGlobaleZeit += dTakt)
	{
		fahrzeuge2[0]->vKopf();

		for (int i = 0; i < fahrzeuge2.size(); i++)
		{
			fahrzeuge2[i]->vSimulieren();
			cout << *fahrzeuge2[i];
		}

		cout << "" << endl;

	}
	
	// --Operatoren-Test--
	// Vergleichsoperator: zurückgelegte Gesamtstrecke wird verglichen
	if (*fahrzeuge2[1] < *fahrzeuge2[2]) {
		cout << "Das Fahrzeug mit dem Namen '" << fahrzeuge2[2]->sGetName() << "' und der ID '" << fahrzeuge2[2]->iGetID() << "' hat eine laengere Strecke zurueckgelegt als das Fahrzeug, mit dem Namen '" << fahrzeuge2[1]->sGetName() << "'." << endl;

	}
	else if (*fahrzeuge2[2] < *fahrzeuge2[1]) {
		cout << "Das Fahrzeug mit dem Namen '" << fahrzeuge2[1]->sGetName() << "' und der ID '" << fahrzeuge2[1]->iGetID() << "' hat eine laengere Strecke zurueckgelegt als das Fahrzeug, mit dem Namen '" << fahrzeuge2[2]->sGetName() << "'." << endl;

	}
	else {
		cout << "Fahrzeuge mit der ID '" << fahrzeuge2[1]->iGetID() << "' und '" << fahrzeuge2[2]->iGetID() << "' dieselbe Strecke zurueckgelegt." << endl;
	}
	// Zuweisungsoperator
	*fahrzeuge2[0] = *fahrzeuge2[3];

	for (int i = 0; i < 3; i++) {
		cout << *fahrzeuge2[i];
	}

}

/*double dEpsilon = 0.001;

void vAufgabe_Probe() {
	Fahrzeug* pF1 = new PKW("Audi", 150, 8);
	dGlobaleZeit = 0.0;
	pF1->vKopf();
	dGlobaleZeit = 3.0;
	cout << endl << "Globalezeit = " << dGlobaleZeit << endl;
	pF1->vSimulieren();
	std::cout << *pF1 << endl;
	delete pF1;
	char c;
	std::cin >> c;
}
*/

double dEpsilon = 0.001;
void vAufgabe_AB1() {

	int l = 0; // Laufindex für gezielte AUsgabe
	vector<int> ausgabe{ 13 };
	double dTakt = 0.4;

	std::vector<unique_ptr<Fahrzeug>> vecFahrzeuge;
	vecFahrzeuge.push_back(make_unique <PKW>("Audi", 231, 11.4));
	vecFahrzeuge.push_back(make_unique <Fahrrad>("BMX", 19.8));
	for (dGlobaleZeit = 0; dGlobaleZeit < 10; dGlobaleZeit += dTakt)
	{
		auto itL = find(ausgabe.begin(), ausgabe.end(), l);
		if (itL != ausgabe.end()) {
			std::cout << std::endl << l << " Globalezeit = " << dGlobaleZeit << std::endl;
			vecFahrzeuge[0]->vKopf();
		}

		for (int i = 0; i < vecFahrzeuge.size(); i++)
		{
			vecFahrzeuge[i]->vSimulieren();
			if (fabs(dGlobaleZeit - 3.0) < dTakt / 2)
			{
				vecFahrzeuge[i]->dTanken();
			}
			if (itL != ausgabe.end()) {
				std::cout << *vecFahrzeuge[i] << endl;
			}
		}
		l++;
	}
	char c;
	std::cin >> c;
}


int main(){

	//vAufgabe_1();
	//vAufgabe_1a();
	//vAufgabe_2();
	//vAufgabe_3();
	//vAufgabe_Probe();
	vAufgabe_AB1();

	return 0;
}




