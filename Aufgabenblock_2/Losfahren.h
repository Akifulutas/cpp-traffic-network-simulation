#ifndef LOSFAHREN_H_
#define LOSFAHREN_H_

#pragma once  // Stellt sicher, dass die Datei nur einmal inkludiert wird.
#include "Fahrausnahme.h"

// Die Klasse "Losfahren" ist eine Spezialisierung von "Fahrausnahme".
// Sie wird verwendet, wenn ein Fahrzeug von einem geparkten Zustand aus losfährt.
class Losfahren : public Fahrausnahme {
public:
	// Konstruktor: Initialisiert eine "Losfahren"-Ausnahme für ein Fahrzeug auf einem Weg.
	Losfahren(Fahrzeug& f, Weg& w);

	// Destruktor: Keine spezielle Implementierung erforderlich.
	~Losfahren();

	// Methode zur Behandlung der Ausnahme (z. B. Ausgabe einer Meldung).
	void vBearbeiten();
};

#endif /* LOSFAHREN_H_ */
