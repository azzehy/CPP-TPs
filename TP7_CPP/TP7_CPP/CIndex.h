
#pragma once
#include <algorithm>
#include <fstream>
#include <iostream>
#include <locale>
#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>
#include "ExtractWrods.h"

class CIndex
{
public:
    // Q1
    explicit CIndex(const char* fichierStopWords)
    {
        std::ifstream flux(fichierStopWords);
        if (!flux)
        {
            std::cerr << "Impossible d'ouvrir " << fichierStopWords << std::endl;
            return;
        }

        std::locale loc;
        std::string mot;
        while (std::getline(flux, mot))
        {
            // Convertir en minuscules
            std::transform(mot.begin(), mot.end(), mot.begin(),
                [&loc](char c) { return std::tolower(c, loc); });

            if (!mot.empty())
                StopWords.insert(mot);
        }
    }

    // Q4 : Liberer les documents
    ~CIndex()
    {
        for (SDoc* doc : Docs)
            delete doc;
    }

    CIndex(const CIndex&) = delete;
    CIndex& operator=(const CIndex&) = delete;

    // Q4 : Traiter chaque fichier
    void operator()(const char* fichier)
    {
        SDoc* doc = new SDoc;
        doc->Fichier = fichier;
        Docs.push_back(doc);

        // Extraire les mots
        ExtractWords(fichier, *this);
    }

    // Q2, Q4, Q5 : Traiter chaque mot
    bool operator()(const std::string& ligne, int numLigne, int numMot, const std::string& mot)
    {
        SDoc* doc = Docs.back();

        // Identifier le titre
        if (numLigne == 0 && numMot == 0)
            doc->Titre = ligne;

        // Ignorer les stop words
        if (StopWords.count(mot) != 0)
            return true;

        // Q4 : Compter les occurrences
        SFrequence& freq = doc->Frequences[mot];

        // Q5 : Construire l'index inverse
        if (freq.Nb == 0)
            Index[mot].push_back(doc);

        freq.Nb++;
        doc->NbMots++;

        return true;
    }

    // Q6 : Calculer le TF-IDF
    void Calculate()
    {
        // Calculer les frequences
        for (SDoc* doc : Docs)
            for (auto& paire : doc->Frequences)
            {
                double tf = static_cast<double>(paire.second.Nb) / doc->NbMots;
                double df = static_cast<double>(Index.at(paire.first).size());
                paire.second.TfIdf = tf / df;
            }

        // Trier par TF-IDF
        for (auto& entree : Index)
            TrierDocuments(entree.first, entree.second);
    }

    // Verifier les resultats
    size_t NbStopWords() const { return StopWords.size(); }
    size_t NbDocuments() const { return Docs.size(); }
    size_t NbMots() const { return Index.size(); }

    // Rechercher les documents
    size_t NbDocumentsAvec(std::string mot) const
    {
        std::locale loc;
        std::transform(mot.begin(), mot.end(), mot.begin(),
            [&loc](char c) { return std::tolower(c, loc); });

        auto it = Index.find(mot);
        return it == Index.end() ? 0 : it->second.size();
    }

private:
    // Q6 : Structure des frequences
    struct SFrequence
    {
        int Nb = 0;
        double TfIdf = 0.0;
    };

    // Q3 : Structure du document
    struct SDoc
    {
        std::string Fichier;
        std::string Titre;
        int NbMots = 0;
        std::map<std::string, SFrequence> Frequences;
    };

    // Trier par TF-IDF
    static void TrierDocuments(const std::string& mot, std::vector<SDoc*>& docs)
    {
        std::sort(docs.begin(), docs.end(),
            [&mot](const SDoc* a, const SDoc* b)
            {
                double ta = a->Frequences.at(mot).TfIdf;
                double tb = b->Frequences.at(mot).TfIdf;

                if (ta != tb)
                    return ta > tb;

                return a->Fichier < b->Fichier;
            });
    }

    // Q1 : Liste des stop words
    std::set<std::string> StopWords;

    // Q4 : Liste des documents
    std::vector<SDoc*> Docs;

    // Q5 : Index inverse
    std::unordered_map<std::string, std::vector<SDoc*>> Index;
};
