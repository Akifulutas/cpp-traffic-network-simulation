#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <list>
#include <cmath>
#include <iomanip>
#include <random>
#include <fstream>
#include <algorithm>
#include "Fahrzeug.h"
#include "Kreuzung.h"
#include "PKW.h"
#include "Fahrrad.h"
#include "SimuClient.h"
#include "Simulationsobjekt.h"
#include "vertagt_aktion.h"
#include "Weg.h"
#include "vertagt_liste.h"

using namespace std;
using namespace vertagt;

extern double dGlobaleZeit;

double dEpsilon = 0.001;


void vAufgabe_1(){

	cout << "Statistisches Fahrzeug: " << endl;
	Fahrzeug f_1("Static Car");

	cout << "Dynamisches Fahrzeug: " << endl;
	Fahrzeug* fahrzeug1= new Fahrzeug("Dynamic Car");
	delete fahrzeug1;

	auto f1 = make_shared<Fahrzeug>("Mercedes");
	auto f2 = make_shared<Fahrzeug>("BMW");
	auto f3 = make_unique<Fahrzeug>("Audi");
	auto f4 = make_unique<Fahrzeug>("Volvo");

	cout << "Referenzenanzahlen von f1 vor Kopieren: "<< f1.use_count()<< endl;
	auto shared1 = f1;
	cout << "Referenzenanzahlen von f1 nach Kopieren: "<< f1.use_count()<< endl;

	vector<unique_ptr<Fahrzeug>> fahrzeuge;

	fahrzeuge.push_back(move(f3));
	fahrzeuge.push_back(move(f4));

	fahrzeuge.clear();

	vector<shared_ptr<Fahrzeug>> fahrzeuge2;

	fahrzeuge2.push_back(move(f1));
	fahrzeuge2.push_back(f2);
	fahrzeuge2.push_back(move(f3));
	fahrzeuge2.push_back(move(f4));


	for (const auto& fahrzeug : fahrzeuge2) {
	    cout << "Name des Fahrzeugs: " << fahrzeug->getName() << endl;
	}
}

void vAufgabe_1a(){

	vector<unique_ptr<Fahrzeug>> fahrzeuge_a;

	for(int i=0; i<3 ; i++){
		string name;
		double maxSpeed;
		cout << "Geben Sie einen Namen für " << i+1 <<". Fahrzeug ein: ";
		cin >> name;
		cout << "Geben Sie eine Gescwindigkeit für " << i+1 <<". Fahrzeug ein: ";
		cin >> maxSpeed;
		fahrzeuge_a.push_back(move(make_unique<Fahrzeug>(name, maxSpeed)));
		cout << endl<< endl;
	}

	double dZeitTakt = 0.25;
	for(dGlobaleZeit = 0; dGlobaleZeit <= 10; dGlobaleZeit += dZeitTakt){
		fahrzeuge_a[0]->vKopf();
		for(int i = 0; i < 3; i++){
			fahrzeuge_a[i]->vSimulieren();
			fahrzeuge_a[i]->vAusgeben(cout);
			cout << " --- " << " --- " << endl;
		}
		cout << endl;
	}
	fahrzeuge_a.clear();

}

void vAufgabe_2(){

	int iFahrraeder =0;
	int iAutos= 0;

	vector<unique_ptr<Fahrzeug>> fahrzeuge_2;  // Man kann sowohl PKW als auch Fahrrad Objekte in einem Fahrzeugg-Vector speichern, da Fahrzeug die Basisklasse der beiden Unterklassen ist und somit PKW-und Fahrradobjekte gleichzeitig auch Fahrzeugobjekte sind.


	cout << "Wie viele Fahrraeder möchten Sie erstellen? " << endl;
	cin >> iFahrraeder;

	if(iFahrraeder != 0){
		for(int i=1 ; i<=iFahrraeder ; i++){
			string name;
			double dSpeed;

			cout << "Wie lautet der Name des " << i << ". Fahrrads?" << endl;
			cin >> name;
			cout << "Was ist die maximale Geschwindigkeit dieses Radfahrers?"<< endl;
			cin >> dSpeed;

			fahrzeuge_2.push_back(make_unique<Fahrrad>(name, dSpeed));
			cout << endl<< endl;
		}
	}

	cout << "Wie viele PKWs möchten Sie erstellen? " << endl;
	cin >> iAutos;
	if(iAutos != 0){
		for(int i=1 ; i<=iAutos ; i++){
			string name;
			double dSpeed;
			double dVerbrauch;

			cout << "Wie lautet der Name des " << i << ". Autos?" << endl;
			cin >> name;
			cout << "Was ist die maximale Geschwindigkeit dieses Autos?"<< endl;
			cin >> dSpeed;
			cout << "Wie hoch ist der Verbrauch dieses Autos?" << endl;
			cin >> dVerbrauch;

			fahrzeuge_2.push_back(make_unique<PKW>(name, dSpeed, dVerbrauch));
			cout << endl<< endl;
		}
	}

	if(fahrzeuge_2.size() != 0){
		double dZeitTakt = 0.25;

		for (;dGlobaleZeit <=10 ; dGlobaleZeit = dGlobaleZeit + dZeitTakt){

			fahrzeuge_2[0]->vKopf();

			for(int i=0; i< fahrzeuge_2.size() ; i++){
				fahrzeuge_2[i]->vSimulieren();
				fahrzeuge_2[i]->vAusgeben(cout);
			}

			// Tanken jede drei Stunden
			if(fabs(fmod(dGlobaleZeit, 3.0)) < dEpsilon & dGlobaleZeit != 0.0){
				for(int i=0 ; i<fahrzeuge_2.size() ; i++){
					fahrzeuge_2[i]->dTanken(numeric_limits<double>::infinity());
					fahrzeuge_2[i]->vAusgeben(cout);
				}

			}

			cout << "" << endl;
		}
		fahrzeuge_2.clear();

	}

}
void vAufgabe_3(){
	vector<unique_ptr<Fahrzeug>> fahrzeuge_3;
	fahrzeuge_3.push_back(move(make_unique<Fahrrad>("rennrad", 35)));
	fahrzeuge_3.push_back(move(make_unique<Fahrrad>("bmx", 28)));

	fahrzeuge_3.push_back(move(make_unique<PKW>("audi", 60, 5)));
	fahrzeuge_3.push_back(move(make_unique<PKW>("porsche", 100, 13)));


	double dTakt = 0.25;
	for (; dGlobaleZeit < 10; dGlobaleZeit += dTakt){
		fahrzeuge_3[0]->vKopf();

		for (int i = 0; i < fahrzeuge_3.size(); i++){
			fahrzeuge_3[i]->vSimulieren();
			cout << *fahrzeuge_3[i];
		}
			cout << "" << endl;
		}
	if (*fahrzeuge_3[1] < *fahrzeuge_3[2]) {
		cout << "Das Fahrzeug mit dem Namen '" << fahrzeuge_3[2]->sGetName() << "' und der ID '" << fahrzeuge_3[2]->iGetId() << "' hat eine laengere Strecke zurueckgelegt als das Fahrzeug, mit dem Namen '" << fahrzeuge_3[1]->sGetName() << "'." << endl;

	}
	else if (*fahrzeuge_3[2] < *fahrzeuge_3[1]) {
		cout << "Das Fahrzeug mit dem Namen '" << fahrzeuge_3[1]->sGetName() << "' und der ID '" << fahrzeuge_3[1]->iGetId() << "' hat eine laengere Strecke zurueckgelegt als das Fahrzeug, mit dem Namen '" << fahrzeuge_3[2]->sGetName() << "'." << endl;

	}
	else {
		cout << "Fahrzeuge mit der ID '" << fahrzeuge_3[1]->iGetId() << "' und '" << fahrzeuge_3[2]->iGetId() << "' dieselbe Strecke zurueckgelegt." << endl;
	}

	*fahrzeuge_3[0] = *fahrzeuge_3[3];

	for (int i = 0; i < 3; i++) {
		cout << *fahrzeuge_3[i];
	}

}
void vAufgabe_4(){

	vector<unique_ptr<Weg>> strasse;
	strasse.push_back(make_unique<Weg>("Jordanstrasse", 100));

	Weg Loerbrockstrasse("Loerbrockstrasse", 500, Tempolimit::Innerorts);

	strasse[0]->vKopf();
	cout << *strasse[0] << endl;
	cout << Loerbrockstrasse << endl;


}

void vAufgabe_5(){
	Weg Jordanstrasse("Jordanstrasse", 5000, Tempolimit::Landstrasse);

	unique_ptr<Fahrzeug> f1 = make_unique<Fahrzeug>("BMW", 120);
	unique_ptr<Fahrzeug> f2 = make_unique<Fahrzeug>("Audi", 250);
	unique_ptr<Fahrzeug> f3 = make_unique<Fahrzeug>("BMX", 40);

	Jordanstrasse.vAnnahme(move(f1),1);
	Jordanstrasse.vAnnahme(move(f2));
	Jordanstrasse.vAnnahme(move(f3));

	Jordanstrasse.vKopf();
	double dTakt = 0.25;

	for (; dGlobaleZeit < 5; dGlobaleZeit += dTakt)
	{
		Jordanstrasse.vSimulieren();
		cout << "Zeit:  " << dGlobaleZeit << endl << endl;

	}
	cout << endl << endl;
	Fahrzeug::vKopf();
	Jordanstrasse.vFahrzeugAusgeben();
}

void vAufgabe_6(){

	bInitialisiereGrafik(1200, 1000);

	Weg Weg1("W1", 500, Tempolimit::Landstrasse, nullptr);
	Weg Weg2("W2", 500, Tempolimit::Autobahn, nullptr);
	int Koord1[] = { 700, 250, 100, 250 };
	bZeichneStrasse(Weg1.sGetName(), Weg2.sGetName(), 500, 2, Koord1);

	unique_ptr<PKW> f1 = make_unique<PKW>("BMW", 120, 12);
	unique_ptr<PKW> f2 = make_unique<PKW>("Audi", 100, 1);
	unique_ptr<PKW> f3 = make_unique<PKW>("Mercedes-Benz", 110, 15);
	unique_ptr<PKW> f4 = make_unique<PKW>("Opel", 90, 8);
	unique_ptr<Fahrrad> f5 = make_unique<Fahrrad>("BMX", 25);

	Weg1.vAnnahme(move(f1), 1); //parkender Fahrzeug
	Weg2.vAnnahme(move(f2));
	Weg2.vAnnahme(move(f3), 3);
	Weg1.vAnnahme(move(f4));
	Weg1.vAnnahme(move(f5));

	dGlobaleZeit = 0;
	while (true) {
		cout << "Zeit:  " << dGlobaleZeit << endl;
		vSetzeZeit(dGlobaleZeit);
		Weg1.vSimulieren();
		Weg2.vSimulieren();
		dGlobaleZeit += 0.2;
		cout << endl;
		vSleep(200);
	}
	vBeendeGrafik();
}

void vAufgabe_6a(){
	int seed = 0;
	int a = 1;
	int b = 10;

	static mt19937 device(seed);
	uniform_int_distribution<int> dist(a,b);

	VListe<int> TestListe;

	for (int i = 0; i < 10; i++)
	{
		TestListe.push_back(dist(device));
	}
	cout << endl;

	TestListe.vAktualisieren();
	cout << "Ausgabe der Liste: ";
	for (auto it = TestListe.begin(); it != TestListe.end(); it++)
	{
		cout << *it << " ";
	}
	cout << endl;

	for (auto it = TestListe.begin(); it != TestListe.end() ; it++){
		if(*it > 5){
			TestListe.erase(it);
		}
	}

	cout << "Ausgabe der Liste: ";
	for (auto it = TestListe.begin(); it != TestListe.end(); it++)
	{
		cout << *it << " ";
	}
	cout << endl;

	TestListe.vAktualisieren();

	cout << "Ausgabe der Liste (soll geändert sein): ";
	for (auto it = TestListe.begin(); it != TestListe.end(); it++)
	{
		cout << *it << " ";
	}
	cout << endl;

	TestListe.push_back(60);
	TestListe.push_front(120);


	TestListe.vAktualisieren();

	cout << "Ausgabe der Liste: ";
	for (auto it = TestListe.begin(); it != TestListe.end(); it++)
	{
		cout << *it << " ";
	}
	cout << endl;
}


void vAufgabe_7(){


	bInitialisiereGrafik(1200, 1000);

		//Kreuzungen
		shared_ptr<Kreuzung> kr1p = make_shared<Kreuzung>("Kr1");
		bZeichneKreuzung(680, 40);

		shared_ptr<Kreuzung> kr2p = make_shared<Kreuzung>("Kr2");
		bZeichneKreuzung(680, 300);

		shared_ptr<Kreuzung> kr3p = make_shared<Kreuzung>("Kr3");
		bZeichneKreuzung(680, 570);

		shared_ptr<Kreuzung> kr4p = make_shared<Kreuzung>("Kr4");
		bZeichneKreuzung(320, 300);

	 	//Strasse 1
		kr1p->vVerbinde("W12", "W21", 40, kr1p, kr2p, Tempolimit::Innerorts);
		int Koord1[] = { 680, 40, 680, 300 };
		bZeichneStrasse("W12", "W21", 40, 2, Koord1);

		//Strasse 2
		kr2p->vVerbinde("W23a", "W32a", 115, kr2p, kr3p, Tempolimit::Autobahn);
		int Koord2[] = { 680, 300, 850, 300, 970, 390, 970, 500, 850, 570, 680, 570 };
		bZeichneStrasse("W23a", "W32a", 40, 6, Koord2);

		//Strasse 3
		kr3p->vVerbinde("W23b", "W32b", 40, kr2p, kr3p, Tempolimit::Innerorts);
		int Koord3[] = { 680, 300, 680, 570 };
		bZeichneStrasse("W23b", "W32b", 40, 2, Koord3);

		//Strasse 4
		kr4p->vVerbinde("W24", "W42", 40, kr2p, kr4p, Tempolimit::Innerorts);
		int Koord4[] = { 680, 300, 320, 300 };
		bZeichneStrasse("W24", "W42", 40, 2, Koord4);

		//Strasse 5
		kr3p->vVerbinde("W34", "W43", 85, kr3p, kr4p, Tempolimit::Autobahn);
		int Koord5[] = { 680, 570, 500, 570, 350, 510, 320, 420, 320, 300 };
		bZeichneStrasse("W34", "W43", 85, 5, Koord5);

		//Strasse 6
		kr4p->vVerbinde("W44a", "W44b", 130, kr4p, kr4p, Tempolimit::Landstrasse);
		int Koord6[] = { 320, 300, 170, 300, 70, 250, 80, 90, 200, 60, 320, 150, 320, 300 };
		bZeichneStrasse("W44a", "W44b", 85, 7, Koord6);


		unique_ptr<PKW> f1 = make_unique<PKW>("BMW", 70, 12);
		unique_ptr<PKW> f2 = make_unique<PKW>("Ford", 40, 10);
		unique_ptr<PKW> f3 = make_unique<PKW>("Mercedes-Benz", 50, 1);
		unique_ptr<PKW> f4 = make_unique<PKW>("Ferrari", 80, 8);
		unique_ptr<Fahrrad> f5 = make_unique<Fahrrad>("Cube", 25);


		kr4p->vAnnahme(move(f1), 0.2);
		kr2p->vAnnahme(move(f2), 0.4);
		kr1p->vAnnahme(move(f3), 1);
		kr1p->vAnnahme(move(f4), 2);
		kr1p->vAnnahme(move(f5), 3);


		dGlobaleZeit = 0;
		while (true) {
			cout << "Zeit:  " << dGlobaleZeit << endl;
			vSetzeZeit(dGlobaleZeit);
			kr1p->vSimulieren();
			kr2p->vSimulieren();
			kr3p->vSimulieren();
			kr4p->vSimulieren();

			dGlobaleZeit += 0.1;
			cout << endl;
			vSleep(200);
		}
		vBeendeGrafik();

}

void vAufgabe_TestatProbe(){


	bInitialisiereGrafik(1200, 1000);

		shared_ptr<Kreuzung> kr1p = make_shared<Kreuzung>("Kr1");
		bZeichneKreuzung(680, 40);

		shared_ptr<Kreuzung> kr2p = make_shared<Kreuzung>("Kr2");
		bZeichneKreuzung(680, 300);

		shared_ptr<Kreuzung> kr3p = make_shared<Kreuzung>("Kr3");
		bZeichneKreuzung(680, 570);

		shared_ptr<Kreuzung> kr4p = make_shared<Kreuzung>("Kr4");
		bZeichneKreuzung(320, 300);

		kr1p->vVerbinde("W12", "W21", 40, kr1p, kr2p, Tempolimit::Innerorts);
		int Koord1[] = { 680, 40, 680, 300 };
		bZeichneStrasse("W12", "W21", 40, 2, Koord1);

		kr2p->vVerbinde("W23a", "W32a", 115, kr2p, kr3p, Tempolimit::Autobahn);
		int Koord2[] = { 680, 300, 850, 300, 970, 390, 970, 500, 850, 570, 680, 570 };
		bZeichneStrasse("W23a", "W32a", 40, 6, Koord2);

		kr3p->vVerbinde("W23b", "W32b", 40, kr2p, kr3p, Tempolimit::Innerorts);
		int Koord3[] = { 680, 300, 680, 570 };
		bZeichneStrasse("W23b", "W32b", 40, 2, Koord3);

		kr4p->vVerbinde("W24", "W42", 40, kr2p, kr4p, Tempolimit::Innerorts);
		int Koord4[] = { 680, 300, 320, 300 };
		bZeichneStrasse("W24", "W42", 40, 2, Koord4);

		kr3p->vVerbinde("W34", "W43", 85, kr3p, kr4p, Tempolimit::Autobahn);
		int Koord5[] = { 680, 570, 500, 570, 350, 510, 320, 420, 320, 300 };
		bZeichneStrasse("W34", "W43", 85, 5, Koord5);

		kr4p->vVerbinde("W44a", "W44b", 130, kr4p, kr4p, Tempolimit::Landstrasse);
		int Koord6[] = { 320, 300, 170, 300, 70, 250, 80, 90, 200, 60, 320, 150, 320, 300 };
		bZeichneStrasse("W44a", "W44b", 85, 7, Koord6);

		unique_ptr<PKW> f4 = make_unique<PKW>("Opel", 80, 8);

		kr1p->vAnnahme(move(f4), 3);

		dGlobaleZeit = 0;
		while (true) {
			cout << "Zeit:  " << dGlobaleZeit << endl;
			vSetzeZeit(dGlobaleZeit);
			kr1p->vSimulieren();
			kr2p->vSimulieren();
			kr3p->vSimulieren();
			kr4p->vSimulieren();

			dGlobaleZeit += 0.4;
			cout << endl;
			vSleep(200);
		}
		vBeendeGrafik();

}


int main() {

	//vAufgabe_1();

	//vAufgabe_1a();

	//vAufgabe_2();

	//vAufgabe_3();

	//vAufgabe_4();

    //vAufgabe_5();

	//vAufgabe_6();

	//vAufgabe_6a();

	 vAufgabe_7();

	//vAufgabe_TestatProbe();

	return 0;
}
