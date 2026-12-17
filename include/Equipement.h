#pragma once

#include <string>

/* Classe abstraite : un equipement du data center. */
class Equipement
{
public:
    Equipement(const std::string& nom, double seuil);
    virtual ~Equipement() = default;

    virtual std::string type() const = 0;

    bool estEnSurchauffe(double temperature) const;
    const std::string& getNom() const;

private:
    std::string nom;
    double seuil;
};

class Serveur : public Equipement
{
public:
    Serveur(const std::string& nom, double seuil);
    std::string type() const override;
};

class Baie : public Equipement
{
public:
    Baie(const std::string& nom, double seuil);
    std::string type() const override;
};
