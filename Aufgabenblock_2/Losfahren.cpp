#include "Losfahren.h"
#include "Fahrzeug.h"
#include "Weg.h"
#include <iostream>
using namespace std;

// Konstruktor für eine Ausnahme "Losfahren"
// Diese Ausnahme tritt auf, wenn ein Fahrzeug von einem geparkten Zustand in die Bewegung übergeht.
Losfahren::Losfahren(Fahrzeug& f, Weg& w) : Fahrausnahme::Fahrausnahme(f, w) {
}

// Destruktor der Klasse "Losfahren" (keine spezielle Implementierung erforderlich)
Losfahren::~Losfahren() {
}

// Methode zur Verarbeitung der Ausnahme
// Gibt eine Meldung aus, dass ein Fahrzeug losfährt.
void Losfahren::vBearbeiten() {
	cout << "Art der Ausnahme: Losfahren" << endl
	     << "Fahrzeug ID: " << p_Fahrzeug.iGetId() << endl;
}
