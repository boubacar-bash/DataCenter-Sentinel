#include "Equipement.h"

Equipement::Equipement(const std::string& nom, double seuil)
    : nom(nom), seuil(seuil)
{
}

bool Equipement::estEnSurchauffe(double temperature) const
{
    return temperature > seuil;
}

const std::string& Equipement::getNom() const
{
    return nom;
}
