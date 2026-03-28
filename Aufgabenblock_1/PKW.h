#pragma once
#include "Fahrzeug.h"


class PKW : public Fahrzeug

{
public:
	PKW(); // Standardkonstruktor
	~PKW();
	PKW(string sName, double dMaxSpeed, double dVerbrauch, double dTankvolumen = 55.0); // Konstruktor
	virtual double dTanken(double dMenge = 0.0) override;
	void vSimulieren();
	virtual void vAusgeben(ostream& out) const override;

private:
	double p_dVerbrauch = 0.0; // Liter/100km
	double p_dTankvolumen = 0.0; // Liter
	double p_dTankinhalt = 27.5; // Liter
};

