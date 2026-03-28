#pragma once
#include "Fahrzeug.h"
class Fahrrad : 
	public Fahrzeug{

public:
	Fahrrad(); // Standardkonstruktor
	Fahrrad(string sName, double dMaxSpeed); // Konstruktor
	~Fahrrad(); // Destruktor
	virtual double dTanken(double dMenge = 0.0); // siehe Fahrrad.cpp
	virtual double dGeschwindigkeit() const override ; // siehe Fahrrad.cpp
};
