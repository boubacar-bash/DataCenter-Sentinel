#pragma once
#include <string>

class Equipement
{
public:
    Equipement(const std::string& nom, double seuil) : nom(nom), seuil(seuil) {}
    virtual ~Equipement() = default;

    virtual std::string type() const = 0;

    bool estEnSurchauffe(double temperature) const { return temperature > seuil; }
    const std::string& getNom() const { return nom; }

private:
    std::string nom;
    double seuil;
};

class Serveur : public Equipement
{
public:
    Serveur(const std::string& nom, double seuil) : Equipement(nom, seuil) {}
    std::string type() const override { return "SERVEUR"; }
};

class Baie : public Equipement
{
public:
    Baie(const std::string& nom, double seuil) : Equipement(nom, seuil) {}
    std::string type() const override { return "BAIE"; }
};
