#include "Equipement.h"

Serveur::Serveur(const std::string& nom, double seuil)
    : Equipement(nom, seuil)
{
}

std::string Serveur::type() const
{
    return "SERVEUR";
}
