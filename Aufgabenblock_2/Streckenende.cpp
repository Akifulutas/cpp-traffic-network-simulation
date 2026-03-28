#include "Streckenende.h"  // Header-Datei für die Klasse "Streckenende".
#include "Fahrzeug.h"       // Header-Datei für die Klasse "Fahrzeug".
#include "Weg.h"            // Header-Datei für die Klasse "Weg".
#include "Kreuzung.h"       // Header-Datei für die Klasse "Kreuzung".
#include <iostream>         // Bibliothek für Ein- und Ausgabeoperationen.

using namespace std;  // Erlaubt die Nutzung der Standard-Namespace ohne "std::".

extern double dGlobaleZeit;  // Externe globale Variable zur Speicherung der aktuellen Simulationszeit.

// Konstruktor der Klasse "Streckenende", die von "Fahrausnahme" erbt.
// Ruft den Konstruktor der Basisklasse auf und übergibt das Fahrzeug und den Weg.
Streckenende::Streckenende(Fahrzeug& f, Weg& w) : Fahrausnahme::Fahrausnahme(f, w) {
}

// Destruktor der Klasse "Streckenende". Da hier keine dynamischen Speicherzuweisungen erfolgen, bleibt er leer.
Streckenende::~Streckenende() {
}

// Methode zur Behandlung des Streckenendes.
// Wird aufgerufen, wenn ein Fahrzeug das Ende eines Weges erreicht.
void Streckenende::vBearbeiten() {
    // Das Fahrzeug wird von der aktuellen Straße entfernt und als Smart Pointer zurückgegeben.
    auto f_ptr = p_Weg.pAbgabe(p_Fahrzeug);

    // Die Kreuzung am Ende des Weges wird ermittelt.
    Kreuzung& ZielKreuzung = p_Weg.getZielkreuzung();

    // Das Fahrzeug wird an der Kreuzung betankt.
    ZielKreuzung.vTanken(*f_ptr);

    // Ein neuer zufälliger Weg von der Kreuzung aus wird bestimmt.
    Weg& NeuerWeg = ZielKreuzung.pZufaelligerWeg(p_Weg);

    // Das Fahrzeug wird auf den neuen Weg gesetzt.
    f_ptr->vNeueStrecke(NeuerWeg);

    // Wichtige Informationen über das Fahrzeug und den Wegwechsel werden gespeichert.
    const string FahrzeugName = f_ptr->sGetName();
    const string KreuzungName = p_Weg.getZielkreuzung().sGetName();
    const int FahrzeugID = f_ptr->iGetId();

    // Das Fahrzeug wird auf dem neuen Weg akzeptiert.
    NeuerWeg.vAnnahme(move(f_ptr));

    // Ausgabe der Ereignisinformationen.
    cout << "Art der Ausnahme: Streckenende" << endl;
    cout << "Fahrzeug ID: " << FahrzeugID << endl;
    cout << "ZEIT       : " << dGlobaleZeit << endl;
    cout << "KREUZUNG   : " << ZielKreuzung.sGetName() << " INHALT:  " << ZielKreuzung.dGetInhalt() << endl;
    cout << "WECHSEL    : " << p_Weg.sGetName() << " -> " << NeuerWeg.sGetName() << endl;
    cout << "FAHRZEUG   : " << FahrzeugID << endl << endl;
}
