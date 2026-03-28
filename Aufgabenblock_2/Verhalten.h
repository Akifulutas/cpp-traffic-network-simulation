#ifndef VERHALTEN_H_
#define VERHALTEN_H_  // Präprozessor-Direktive zur Vermeidung einer mehrfachen Einbindung der Header-Datei.

#pragma once  // Alternative Methode zur Vermeidung mehrfacher Einbindungen (optional, aber nicht zwingend notwendig).

// Vorwärtsdeklarationen der Klassen, um zyklische Abhängigkeiten zu vermeiden.
class Weg;
class Fahrzeug;

// Die Klasse "Verhalten" beschreibt das Fahrverhalten eines Fahrzeugs auf einem bestimmten Weg.
class Verhalten {
public:
    // Konstruktor: Initialisiert das Verhalten mit einer Referenz auf ein "Weg"-Objekt.
    Verhalten(Weg&);

    // Destruktor: Wird aufgerufen, wenn ein "Verhalten"-Objekt zerstört wird.
    ~Verhalten();

    // Gibt das Geschwindigkeitslimit des zugehörigen Weges zurück.
    double dGeschwindigkeitslimit();

    // Virtuelle Methode zur Berechnung der maximal möglichen Strecke eines Fahrzeugs in einer gegebenen Zeit.
    virtual double dStrecke(Fahrzeug&, double);

    // Freundschaftserklärungen: Diese Klassen haben direkten Zugriff auf die privaten/protected Elemente von "Verhalten".
    friend class Fahrzeug;
    friend class PKW;
    friend class Fahrrad;
    friend class Streckenende;

protected:
    Weg* p_pWeg;  // Zeiger auf das "Weg"-Objekt, auf dem das Verhalten angewendet wird.
};

#endif /* VERHALTEN_H_ */  // Ende des Include-Guards.
