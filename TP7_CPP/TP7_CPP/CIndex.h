
#pragma once
#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <locale>
#include <map>
#include <set>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>
#include "ExtractWords.hpp"

class CIndex
{
public:
    // Q1 : Charger stop words
    explicit CIndex(const char* fichierStopWords)
    {
        std::ifstream flux(fichierStopWords);
        if (!flux)
        {
            std::cerr << "Impossible d'ouvrir " << fichierStopWords << std::endl;
            return;
        }

        std::string mot;
        while (std::getline(flux, mot))
            if (!mot.empty())
                StopWords.insert(EnMinuscules(mot));
    }

    // Q4 : Liberer documents
    ~CIndex()
    {
        for (SDoc* doc : Docs)
            delete doc;
    }

    CIndex(const CIndex&) = delete;
    CIndex& operator=(const CIndex&) = delete;

    // Q4 : Traiter fichiers
    void operator()(const char* fichier)
    {
        SDoc* doc = new SDoc;
        doc->Fichier = fichier;
        Docs.push_back(doc);

        ExtractWords(fichier, *this);
    }

    // Q2, Q4, Q5 : Traiter mots
    bool operator()(const std::string& ligne, int numLigne, int numMot, const std::string& mot)
    {
        SDoc* doc = Docs.back();

        // Identifier le titre
        if (numLigne == 0 && numMot == 0)
            doc->Titre = ligne;

        // Ignorer stop words
        if (StopWords.count(mot) != 0)
            return true;

        // Q4 : Compter occurrences
        SFrequence& freq = doc->Frequences[mot];

        // Q5 : Construire index
        if (freq.Nb == 0)
            Index[mot].push_back(doc);

        freq.Nb++;
        doc->NbMots++;

        return true;
    }

    // Q6 : Calculer TF-IDF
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

        // Q3 : Sauvegarder index
        IndexAvantTri = Index;

        // Q1 : Trier avec threads
        ThreadCalc();

        // Q4 : Sauvegarder reference
        IndexReference = Index;
    }

    // Partie 4 : Parallelisme

    // Q1, Q5 : Tri parallele
    void ThreadCalc(int nbThreads = 1, int numThread = 0)
    {
        int i = 0;
        for (auto& entree : Index)
        {
            if (i % nbThreads == numThread)
                TrierDocuments(entree.first, entree.second);
            i++;
        }
    }

    // Q4 : Lancer threads
    void LaunchThreadCalc(int n)
    {
        std::vector<std::thread> threads;

        for (int t = 0; t < n; t++)
        {
            threads.push_back(std::thread([this, n, t]() {
                ThreadCalc(n, t);
                }));
        }

        // Attendre les threads
        for (std::thread& th : threads)
            th.join();
    }

    // Q2, Q3 : Mesurer performances
    double MesurerTri(int n, int nbMesures)
    {
        double total = 0.0;

        for (int m = 0; m < nbMesures; m++)
        {
            // Q3 : Restaurer index
            Index = IndexAvantTri;

            // Q2 : Mesurer temps
            auto debut = std::chrono::high_resolution_clock::now();
            LaunchThreadCalc(n);
            auto fin = std::chrono::high_resolution_clock::now();

            total += std::chrono::duration<double, std::milli>(fin - debut).count();
        }

        // Q3 : Calculer moyenne
        return total / nbMesures;
    }

    // Q4 : Verifier resultat
    bool ResultatIdentique() const
    {
        return Index == IndexReference;
    }

    // Verifier les resultats
    size_t NbStopWords() const { return StopWords.size(); }
    size_t NbDocuments() const { return Docs.size(); }
    size_t NbMots() const { return Index.size(); }

    // Rechercher les documents
    size_t NbDocumentsAvec(const std::string& motCherche) const
    {
        auto it = Index.find(EnMinuscules(motCherche));
        return it == Index.end() ? 0 : it->second.size();
    }

    // Partie 3, Q1 : Afficher documents
    void PrintDocs(const std::string& motCherche) const
    {
        std::string mot = EnMinuscules(motCherche);
        std::cout << "--- " << motCherche << " ---" << std::endl;

        auto it = Index.find(mot);
        if (it == Index.end())
        {
            if (StopWords.count(mot) != 0)
                std::cout << "   mot ignore : il fait partie de la stop words list" << std::endl;
            else
                std::cout << "   aucun document ne contient ce mot" << std::endl;
            return;
        }

        const std::vector<SDoc*>& docs = it->second;

        std::cout << "   " << docs.size()
            << " document(s), du plus pertinent au moins pertinent :"
            << std::endl;

        for (size_t i = 0; i < docs.size(); i++)
        {
            const SFrequence& freq = docs[i]->Frequences.at(mot);

            std::cout << "   " << i + 1 << ". " << docs[i]->Fichier
                << "  (" << freq.Nb << " fois, tfidf = " << freq.TfIdf << ")  "
                << docs[i]->Titre << std::endl;
        }
    }

private:
    // Convertir en minuscules
    static std::string EnMinuscules(std::string mot)
    {
        std::locale loc;
        std::transform(mot.begin(), mot.end(), mot.begin(),
            [&loc](char c) { return std::tolower(c, loc); });

        return mot;
    }

    // Q6 : Stocker frequences
    struct SFrequence
    {
        int Nb = 0;
        double TfIdf = 0.0;
    };

    // Q3 : Structure document
    struct SDoc
    {
        std::string Fichier;
        std::string Titre;
        int NbMots = 0;
        std::map<std::string, SFrequence> Frequences;
    };

    // Trier par pertinence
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

    // Q1 : Stop words
    std::set<std::string> StopWords;

    // Q4 : Documents
    std::vector<SDoc*> Docs;

    // Q5 : Index inverse
    std::unordered_map<std::string, std::vector<SDoc*>> Index;

    // Q3 : Index initial
    std::unordered_map<std::string, std::vector<SDoc*>> IndexAvantTri;

    // Q4 : Index reference
    std::unordered_map<std::string, std::vector<SDoc*>> IndexReference;
};
