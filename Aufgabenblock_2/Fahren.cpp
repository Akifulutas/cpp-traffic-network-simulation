#include "Fahren.h"
#include "Fahrzeug.h"
#include "Weg.h"

// Externe globale Variable für die Simulation
extern double dGlobaleZeit;

// Konstruktor der Klasse "Fahren"
// Diese Klasse ist eine Spezialisierung der Basisklasse "Verhalten".
// Sie beschreibt das Standardfahrverhalten eines Fahrzeugs auf einem Weg.
Fahren::Fahren(Weg& w) : Verhalten::Verhalten(w) {}

// Destruktor der Klasse "Fahren"
// Da keine dynamische Speicherallokation erfolgt, ist keine besondere Implementierung erforderlich.
Fahren::~Fahren() {}
