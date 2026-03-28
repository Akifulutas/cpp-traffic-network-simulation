#include "Weg.h"             // Header-Datei für die Klasse "Weg".
#include "Kreuzung.h"        // Header-Datei für die Klasse "Kreuzung".
#include "Fahrzeug.h"        // Header-Datei für die Klasse "Fahrzeug".
#include "Losfahren.h"       // Header-Datei für die Ausnahme "Losfahren".
#include "Streckenende.h"    // Header-Datei für die Ausnahme "Streckenende".
#include <string>            // Bibliothek für Zeichenketten.
#include <limits>            // Bibliothek für numerische Grenzwerte.
#include <algorithm>         // Bibliothek für Algorithmen wie "find_if" und "for_each".
#include <iomanip>           // Bibliothek für formatierte Ausgabe.
#include <iostream>          // Bibliothek für Ein- und Ausgabeoperationen.

using namespace std;  // Nutzung des Standard-Namespace zur Vereinfachung.


// Standard-Konstruktor: Erstellt einen "Weg" mit Standardwerten.
Weg::Weg()
    : Simulationsobjekt::Simulationsobjekt(), p_dLaenge(10),
      p_eTempolimit(Tempolimit::Autobahn),
      p_pZielKreuzung(make_shared<Kreuzung>()),
      p_pRueckweg(make_shared<Weg>()) {
}


// Konstruktor mit Parametern: Erstellt einen "Weg" mit Namen, Länge und Tempolimit.
Weg::Weg(string sName, double dLaenge, Tempolimit limit, shared_ptr<Kreuzung> pZiel)
    : Simulationsobjekt::Simulationsobjekt(sName), p_dLaenge(dLaenge),
      p_eTempolimit(limit), p_pZielKreuzung(pZiel) {
}

// Konstruktor mit Name, Länge und Tempolimit.
Weg::Weg(string sName, double dLength, Tempolimit eLimit)
    : Simulationsobjekt(sName), p_dLaenge(dLength), p_eTempolimit(eLimit) {
    cout << "Ein Weg mit dem Namen " << p_sName
         << " und der ID: " << p_iID
         << " mit der Laenge " << p_dLaenge
         << " km wurde Erstellt." << endl << endl;
}

// Destruktor der Klasse "Weg".
Weg::~Weg() {}

// Gibt den Rückweg als shared_ptr zurück.
shared_ptr<Weg> Weg::getRueckweg() {
    return this->p_pRueckweg.lock();
}

// Setzt den Rückweg.
void Weg::setRueckweg(shared_ptr<Weg> rueckweg) {
    p_pRueckweg = rueckweg;
}

// Setzt die Zielkreuzung für den Weg.
void Weg::setZielkreuzung(shared_ptr<Kreuzung> zielkreuzung) {
    p_pZielKreuzung = zielkreuzung;
}

// Gibt die Zielkreuzung zurück.
Kreuzung& Weg::getZielkreuzung() {
    return *(p_pZielKreuzung.lock());
}

// Überladung des << Operators für die Ausgabe eines Weg-Objekts.
ostream& operator<<(ostream& o, const Weg& w) {
    w.vAusgeben(o);
    return o;
}

// Methode zur Annahme eines Fahrzeugs auf diesem Weg.
void Weg::vAnnahme(unique_ptr<Fahrzeug> f) {
    f->vNeueStrecke(*this);
    p_pFahrzeuge.push_back(move(f));
}

// Überladene Methode zur Annahme eines Fahrzeugs mit einer Startzeit.
void Weg::vAnnahme(unique_ptr<Fahrzeug> f, double dStartZeit) {
    f->vNeueStrecke(*this, dStartZeit);
    p_pFahrzeuge.push_front(move(f));
}

// Gibt das Geschwindigkeitslimit des Weges zurück.
double Weg::dGetTempoLimit() {
    return (double) p_eTempolimit;
}

// Gibt den Namen des Weges zurück.
string Weg::sGetName() const {
    return p_sName;
}

// Zeichnet alle Fahrzeuge auf dem Weg.
void Weg::vFahrzeugeZeichnen() {
    for (auto const& f : p_pFahrzeuge) {
        f->vZeichnen(*this);
    }
}

// Gibt die ID des Weges zurück.
int Weg::iGetId() {
    return p_iID;
}

// Entfernt ein Fahrzeug vom Weg und gibt es als unique_ptr zurück.
unique_ptr<Fahrzeug> Weg::pAbgabe(const Fahrzeug& fz) {
    auto tmp = find_if(p_pFahrzeuge.begin(), p_pFahrzeuge.end(),  [&](std::unique_ptr<Fahrzeug>& a) { return a.get() == &fz; });

    if (tmp != p_pFahrzeuge.end()) {
        unique_ptr<Fahrzeug> ptr = move(*tmp);
        p_pFahrzeuge.erase(tmp);
        return ptr;
    } else {
        return make_unique<Fahrzeug>(nullptr);  // Falls das Fahrzeug nicht gefunden wurde.
    }
}

// Gibt die Länge des Weges zurück.
double Weg::dGetLaenge() const {
    return p_dLaenge;
}

// Simuliert alle Fahrzeuge auf diesem Weg.
void Weg::vSimulieren() {
    for (auto it = p_pFahrzeuge.begin(); it != p_pFahrzeuge.end(); ++it) {
        try {
            (*it)->vSimulieren();
        } catch (Losfahren & err) {
            cout << "Exception caught: Losfahren" << endl;
            err.vBearbeiten();
            auto f_ptr = pAbgabe(**it);
            vAnnahme(move(f_ptr));
        } catch (Streckenende & err) {
            cout << "Exception caught: Streckenende" << endl;
            err.vBearbeiten();
        }
    }

    p_pFahrzeuge.vAktualisieren();  // Aktualisiert die Fahrzeugliste.
    vFahrzeugeZeichnen();  // Zeichnet die Fahrzeuge auf dem Weg.
}


// Gibt die Kopfzeile für die Ausgabe der Weg-Daten aus.
void Weg::vKopf() {
    cout << setw(7) << "ID" << setw(20) << "Name"
         << setw(15) << "Laenge" << setw(30) << "Fahrzeuge" << endl;
}

// Gibt Informationen über den Weg aus.
void Weg::vAusgeben(ostream &o) const {
    Simulationsobjekt::vAusgeben(o);
    o << setw(15) << p_dLaenge << setw(30) << "(";

    for (const unique_ptr<Fahrzeug>& f : p_pFahrzeuge) {
        o << f->sGetName() << " ";
    }

    o << ")" << endl;
}

// Gibt alle Fahrzeuge auf dem Weg aus.
void Weg::vFahrzeugAusgeben() {
    for (const unique_ptr<Fahrzeug>& f : p_pFahrzeuge) {
        cout << *f << endl;
    }
}


