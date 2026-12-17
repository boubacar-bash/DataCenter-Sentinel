#include <cstdio>
#include <memory>
#include <vector>
#include "log_engine.h"
#include "Equipement.h"

int main()
{
    int total = analyser_fichier_logs("auth.log");

    if (total == -1)
    {
        printf("Impossible d'analyser le fichier.\n");
        return 1;
    }

    printf("\nTotal des echecs trouves : %d\n\n", total);

    // Seuils d'exemple, en degres Celsius
    std::vector<std::unique_ptr<Equipement>> equipements;
    equipements.push_back(std::make_unique<Serveur>("SRV-01", 75.0));
    equipements.push_back(std::make_unique<Baie>("BAIE-A", 35.0));

    const double mesures[] = { 82.0, 28.0 };

    for (size_t i = 0; i < equipements.size(); i++)
    {
        const Equipement& e = *equipements[i];
        printf("%s %s : %.1f C -> %s\n",
            e.type().c_str(), e.getNom().c_str(), mesures[i],
            e.estEnSurchauffe(mesures[i]) ? "SURCHAUFFE" : "OK");
    }

    return 0;
}
