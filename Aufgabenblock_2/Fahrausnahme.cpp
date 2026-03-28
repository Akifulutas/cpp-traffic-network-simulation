#include "Fahrausnahme.h"
#include "Fahrzeug.h"
#include "Weg.h"

// Konstruktor der Klasse Fahrausnahme
// Diese Klasse ist eine Basisklasse für spezielle Ausnahmen im Fahrverhalten.
// Die Klasse speichert Referenzen auf ein Fahrzeug (Fahrzeug) und einen Weg (Weg).
Fahrausnahme::Fahrausnahme(Fahrzeug& f, Weg& w) : p_Fahrzeug(f), p_Weg(w) { }

// Destruktor der Klasse Fahrausnahme
Fahrausnahme::~Fahrausnahme() { }
