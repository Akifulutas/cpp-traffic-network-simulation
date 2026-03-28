 #ifndef WEG_H_
#define WEG_H_  // Präprozessor-Direktive zur Vermeidung mehrfacher Einbindungen der Header-Datei.

#pragma once  // Alternative Methode zur Vermeidung mehrfacher Einbindungen (optional).

#include "Simulationsobjekt.h"  // Basisklasse für das Simulationsobjekt.
#include <iostream>  // Bibliothek für Ein- und Ausgabeoperationen.
#include <string>    // Bibliothek für Zeichenketten.
#include <list>      // Bibliothek für die Nutzung von Listen.
#include "vertagt_liste.h"  // Vertagte Liste für das Speichern von Fahrzeugen.
#include "Tempolimit.h"  // Definition von Tempolimits.

using namespace std;  // Nutzung des Standard-Namespace zur Vereinfachung.

// Vorwärtsdeklarationen zur Vermeidung von zyklischen Abhängigkeiten.
class Kreuzung;
class Verhalten;
class Fahrzeug;

// Die Klasse "Weg" repräsentiert eine Straße, auf der sich Fahrzeuge bewegen können.
class Weg : public Simulationsobjekt {
public:
    // Standardkonstruktor: Erstellt einen "Weg" mit Standardwerten.
    Weg();

    // Konstruktor mit Parametern: Name, Länge, Tempolimit und Zielkreuzung.
    Weg(string, double, Tempolimit, shared_ptr<Kreuzung>);

    // Konstruktor mit Standard-Tempolimit (Autobahn).
    Weg(string sName, double dLaenge, Tempolimit eLimit = Tempolimit::Autobahn);

    // Destruktor: Wird beim Löschen eines Weg-Objekts aufgerufen.
    ~Weg();

    // Gibt das Geschwindigkeitslimit des Weges zurück.
    double dGetTempoLimit();

    // Simuliert die Bewegung der Fahrzeuge auf diesem Weg.
    void vSimulieren();

    // Gibt die Informationen über den Weg aus.
    void vAusgeben(ostream&) const;

    // Gibt die Kopfzeile für die Ausgabe der Weg-Daten aus.
    static void vKopf();

    // Nimmt ein Fahrzeug auf diesem Weg an.
    void vAnnahme(unique_ptr<Fahrzeug>);

    // Überladene Methode zur Annahme eines Fahrzeugs mit einer Startzeit.
    void vAnnahme(unique_ptr<Fahrzeug>, double);

    // Gibt die Namen aller Fahrzeuge auf diesem Weg aus.
    void vFahrzeugAusgeben();

    // Gibt den Namen des Weges zurück.
    string sGetName() const;

    // Zeichnet alle Fahrzeuge auf dem Weg.
    void vFahrzeugeZeichnen();

    // Gibt die Länge des Weges zurück.
    double dGetLaenge() const;

    // Entfernt ein Fahrzeug von diesem Weg und gibt es als unique_ptr zurück.
    unique_ptr<Fahrzeug> pAbgabe(const Fahrzeug&);

    // Gibt den Rückweg als shared_ptr zurück.
    shared_ptr<Weg> getRueckweg();

    // Gibt die Zielkreuzung dieses Weges zurück.
    Kreuzung& getZielkreuzung();

    // Setzt den Rückweg dieses Weges.
    void setRueckweg(shared_ptr<Weg>);

    // Setzt die Zielkreuzung für diesen Weg.
    void setZielkreuzung(shared_ptr<Kreuzung>);

    // Gibt die ID dieses Weges zurück.
    int iGetId();

    // Überladung des Vergleichsoperators "==".
    // Zwei Wege gelten als gleich, wenn ihre Namen identisch sind.
    bool operator==(const Weg& other) const {
        return this->p_sName == other.p_sName;
    }

protected:
    double p_dLaenge;  // Länge des Weges in Kilometern.

    // Liste der Fahrzeuge auf diesem Weg, die mit einer verzögerten Liste verwaltet wird.
    vertagt::VListe<unique_ptr<Fahrzeug>> p_pFahrzeuge;

    Tempolimit p_eTempolimit;  // Das auf diesem Weg geltende Tempolimit.

    weak_ptr<Kreuzung> p_pZielKreuzung;  // Zielkreuzung des Weges (weak_ptr, um zyklische Referenzen zu vermeiden).
    weak_ptr<Weg> p_pRueckweg;  // Rückweg des Weges, falls vorhanden.

    // Freundschaftserklärungen: Diese Klassen haben direkten Zugriff auf die privaten/protected Elemente von "Weg".
    friend class Verhalten;
    friend class Parken;
    friend class Fahren;
    friend class Kreuzung;
};

// Überladung des << Operators für die Ausgabe eines Weg-Objekts.
ostream& operator<<(ostream&, const Weg&);

#endif /* WEG_H_ */
