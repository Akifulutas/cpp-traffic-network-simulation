#include "Parken.h"  // Die Header-Datei "Parken.h" wird eingebunden, um die Klassendefinition zu nutzen.
#include "Losfahren.h"  // Die Header-Datei "Losfahren.h" wird eingebunden, da sie für das Exception-Handling notwendig ist.
#include <stdlib.h>  // Standardbibliothek für allgemeine Funktionen, aber hier nicht direkt verwendet.
#include <iostream>  // Bibliothek für Ein- und Ausgabeoperationen.
using namespace std;  // Erlaubt die Nutzung der Standard-Namespace, um z. B. "std::cout" einfach als "cout" zu schreiben.

extern double dGlobaleZeit;  // Eine externe Variable, die in einer anderen Datei definiert ist.
                             // Diese Variable repräsentiert die globale Zeit im Programm.


// Konstruktor der Klasse "Parken". Er ruft den Konstruktor der Basisklasse "Verhalten" auf
// und initialisiert die Startzeit des Parkens mit dem übergebenen Wert.
Parken::Parken(Weg& w, double dStartZeitPunkt) : Verhalten::Verhalten(w), p_dStartZeitPunkt(dStartZeitPunkt) {
}

// Destruktor der Klasse "Parken". Da es hier keine dynamischen Speicherzuweisungen gibt, bleibt der Destruktor leer.
Parken::~Parken() {
}

// Diese Methode berechnet die zurückgelegte Strecke eines Fahrzeugs im Zustand "Parken".
double Parken::dStrecke(Fahrzeug& f, double zeit) {
    // Falls die globale Zeit kleiner als die gespeicherte Startzeit ist, bleibt das Fahrzeug stehen (0.0 Strecke).
    if (dGlobaleZeit < p_dStartZeitPunkt)
        return 0.0;
    else
        // Wenn die Zeit erreicht ist, wirft die Methode eine Exception vom Typ "Losfahren".
        // Das bedeutet, dass das Fahrzeug losfahren kann.
        throw Losfahren(f, *p_pWeg);
}

