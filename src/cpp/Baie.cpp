#include "Equipement.h"

Baie::Baie(const std::string& nom, double seuil)
    : Equipement(nom, seuil)
{
}

std::string Baie::type() const
{
    return "BAIE";
}
