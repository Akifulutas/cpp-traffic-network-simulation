#ifndef FAHRAUSNAHME_H_
#define FAHRAUSNAHME_H_

#pragma once // Verhindert mehrfaches Einbinden der Header-Datei

#include <exception>  // Ermöglicht die Vererbung von der Standard-Exception-Klasse
#include <string>
using namespace std;

// Vorwärtsdeklarationen (Forward Declarations)
// Diese Zeilen teilen dem Compiler mit, dass die Klassen "Fahrzeug" und "Weg" existieren.
// Das spart Kompilierzeit und verhindert zirkuläre Abhängigkeiten.
class Fahrzeug;
class Weg;

// Die Klasse "Fahrausnahme" ist eine abstrakte Basisklasse für Ausnahmefälle beim Fahren.
// Sie erbt von der Standard-Exception-Klasse und wird für spezielle Fahrausnahmen genutzt.
class Fahrausnahme : public exception
{
public:
    // Konstruktor: Speichert Referenzen auf ein Fahrzeug und einen Weg
    Fahrausnahme(Fahrzeug&, Weg&);

    // Virtueller Destruktor: Wird benötigt, da die Klasse eine Basisklasse ist
    virtual ~Fahrausnahme();

    // Reine virtuelle Methode (Pure Virtual Function)
    // Diese Funktion muss in abgeleiteten Klassen überschrieben werden.
    virtual void vBearbeiten() = 0;

protected:
    Fahrzeug& p_Fahrzeug;  // Referenz auf das betroffene Fahrzeug
    Weg& p_Weg;            // Referenz auf den betroffenen Weg
};

#endif /* FAHRAUSNAHME_H_ */
