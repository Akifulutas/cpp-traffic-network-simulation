#ifndef KREUZUNG_H_
#define KREUZUNG_H_

#pragma once  // Verhindert das mehrfache Einbinden der Header-Datei

#include "Simulationsobjekt.h"
#include "Weg.h"
#include <list>
#include <memory>
using namespace std;

// Die Klasse "Kreuzung" repräsentiert eine Straßenkreuzung im Simulationsmodell.
// Sie verwaltet mehrere Wege, Treibstoff für Fahrzeuge und erlaubt das Hinzufügen von Fahrzeugen.
class Kreuzung : public Simulationsobjekt {
private:
    list<shared_ptr<Weg>> p_pWege;  // Liste aller Wege, die mit der Kreuzung verbunden sind
    double p_dTankstelle;  // Tankstellenkapazität in der Kreuzung

public:
    // Konstruktoren
    Kreuzung();  // Standardkonstruktor
    Kreuzung(string);  // Konstruktor mit Name für die Kreuzung
    ~Kreuzung();  // Destruktor

    // Methoden zur Simulation der Kreuzung
    void vSimulieren();  // Simuliert alle Wege der Kreuzung
    void vTanken(Fahrzeug&);  // Tanken von Fahrzeugen an der Kreuzung

    // Erstellt eine Verbindung zwischen zwei Kreuzungen
    void vVerbinde(string, string, double, shared_ptr<Kreuzung>, shared_ptr<Kreuzung>, Tempolimit);

    // Nimmt ein neues Fahrzeug an der Kreuzung an
    void vAnnahme(unique_ptr<Fahrzeug>, double);

    // Wählt zufällig einen Weg von der Kreuzung aus (mit Ausnahme des Rückwegs)
    Weg& pZufaelligerWeg(Weg&);

    // Gibt den Namen der Kreuzung zurück
    string sGetName();

    // Gibt den aktuellen Treibstoffinhalt der Tankstelle zurück
    double dGetInhalt();
};

// Überladung des Ausgabeoperators für die Kreuzungsklasse
ostream& operator<<(ostream&, const Kreuzung&);

#endif /* KREUZUNG_H_ */
