//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit1.h"
#include "log_engine.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;
//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button1Click(TObject *Sender)
{
                      if (!OpenDialog1->Execute())
        return;

    AnsiString chemin = OpenDialog1->FileName;
    char sortie[16384];

    int total = analyser_fichier_logs_texte(chemin.c_str(), sortie, sizeof(sortie));

    Memo1->Lines->Clear();

    if (total < 0)
    {
        Memo1->Lines->Add("Impossible d'ouvrir le fichier.");
        return;
    }

    Memo1->Lines->Add(UnicodeString("Echecs analyses : ") + IntToStr(total));

    if (sortie[0] == '\0')
        Memo1->Lines->Add("Aucune activite suspecte detectee.");
    else
        Memo1->Lines->Add(UnicodeString(sortie));
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button2Click(TObject *Sender)
{
                                 Memo1->Lines->Clear();
    try
    {
        FDConnection1->LoginPrompt = false;
        FDConnection1->Connected = true;
        FDQuery1->SQL->Text = "SELECT COUNT(*) AS n FROM Equipement";
        FDQuery1->Open();
        Memo1->Lines->Add(UnicodeString("Connexion MariaDB OK"));
        Memo1->Lines->Add(UnicodeString("Equipements en base : ") + FDQuery1->FieldByName("n")->AsString);
        FDQuery1->Close();
    }
    catch (Exception &e)
    {
        Memo1->Lines->Add(UnicodeString("Erreur : ") + e.Message);
    }
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button3Click(TObject *Sender)
{
                         try
    {
        FDConnection1->LoginPrompt = false;
        FDConnection1->Connected = true;
        FDQuery1->SQL->Text =
            "INSERT INTO Equipement (nom, type, seuil_thermique) "
            "VALUES (:nom, :type, :seuil)";
        FDQuery1->ParamByName("nom")->AsString = "SRV-01";
        FDQuery1->ParamByName("type")->AsString = "SERVEUR";
        FDQuery1->ParamByName("seuil")->AsFloat = 75.0;
        FDQuery1->ExecSQL();
        Memo1->Lines->Add(UnicodeString("SRV-01 ajoute."));
    }
    catch (Exception &e)
    {
        Memo1->Lines->Add(UnicodeString("Erreur : ") + e.Message);
    }
}
//---------------------------------------------------------------------------

