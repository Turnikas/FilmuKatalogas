#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <cctype>
using namespace std;

// ============================================================
// STRUKTURA: vienas filmas
// ============================================================

// Cia laikoma viso vieno filmo informacija.
// Visi filmai saugomi vector<Filmas> kolekcijoje.
struct Filmas
{
    string pavadinimas;
    string zanras;
    int metai;
    double reitingas;
};

const string FAILAS = "filmai.txt";

// ============================================================
// PAGALBINES FUNKCIJOS
// ============================================================

void linija()
{
    cout << "**************************************************\n";
}

// paverciam teksta i mazasias raides, kad paieska nebutu case sensitive
string iMazasias(string tekstas)
{
    for (int i = 0; i < (int)tekstas.size(); i++)
    {
        tekstas[i] = tolower(tekstas[i]);
    }
    return tekstas;
}

// nuskaito viena sveika skaiciu is eilutes.
// jei ivesta ne skaicius (pvz. raides ar 1995.5) - grazina -1.
int nuskaitytiSkaiciu()
{
    string eilute;
    getline(cin, eilute);

    stringstream ss(eilute);
    int skaicius;
    char likutis;

    // tinka tik tada, kai nuskaitomas skaicius ir po jo nieko nebelieka
    if (ss >> skaicius && !(ss >> likutis))
    {
        return skaicius;
    }

    return -1;
}

// prasinejam sveiko skaiciaus tol, kol vartotojas iveda teisingai ir intervale
int ivestiSveika(string klausimas, int min, int max)
{
    while (true)
    {
        cout << klausimas << "\n> ";
        int skaicius = nuskaitytiSkaiciu();

        if (skaicius >= min && skaicius <= max)
        {
            return skaicius;
        }

        linija();
        cout << "Bloga ivestis. Reikia sveiko skaiciaus nuo " << min << " iki " << max << ".\n";
        linija();
    }
}

// tas pats kaip ivestiSveika, tik trupmeniniam skaiciui (pvz. reitingui 8.5)
double ivestiDecimal(string klausimas, double min, double max)
{
    while (true)
    {
        cout << klausimas << "\n> ";

        string eilute;
        getline(cin, eilute);

        stringstream ss(eilute);
        double skaicius;
        char likutis;

        if (ss >> skaicius && !(ss >> likutis) && skaicius >= min && skaicius <= max)
        {
            return skaicius;
        }

        linija();
        cout << "Bloga ivestis. Reikia skaiciaus nuo " << min << " iki " << max << " (pvz. 8.5).\n";
        linija();
    }
}

// ============================================================
// DARBAS SU FAILU
// ============================================================

// nuskaito visus filmus is failo i vector'iu
// formatas vienoje eiluteje: pavadinimas;zanras;metai;reitingas
void nuskaitytiFilmus(vector<Filmas>& filmai)
{
    ifstream fin(FAILAS);

    if (!fin)
    {
        linija();
        cout << "Nepavyko atidaryti " << FAILAS << " failo.\n";
        linija();
        return;
    }

    string eilute;
    while (getline(fin, eilute))
    {
        if (eilute.empty()) continue; // praleidziam tuscias eilutes

        // su stringstream patogu skaidyti eilute pagal skirtuka ;
        stringstream ss(eilute);
        Filmas f;
        string metaiStr, reitingasStr;

        getline(ss, f.pavadinimas, ';');
        getline(ss, f.zanras, ';');
        getline(ss, metaiStr, ';');
        getline(ss, reitingasStr, ';');

        // tekstas is failo paverciamas i skaicius
        f.metai = stoi(metaiStr);
        f.reitingas = stod(reitingasStr);

        filmai.push_back(f);
    }

    fin.close();
}

// issaugo visa kolekcija atgal i faila (perrasom visa faila is naujo)
void issaugotiFilmus(const vector<Filmas>& filmai)
{
    ofstream fout(FAILAS);

    int kiekis = filmai.size();
    for (int i = 0; i < kiekis; i++)
    {
        fout << filmai[i].pavadinimas << ";"
             << filmai[i].zanras << ";"
             << filmai[i].metai << ";"
             << filmai[i].reitingas << "\n";
    }

    fout.close();
}

// ============================================================
// RODYMO FUNKCIJOS
// ============================================================

// vieno filmo atspausdinimas vienoje eiluteje
void rodytiFilma(const Filmas& f, int numeris)
{
    cout << numeris << ". " << f.pavadinimas
         << " (" << f.metai << ") | "
         << f.zanras << " | reitingas: "
         << fixed << setprecision(1) << f.reitingas << "\n";
}

// visu filmu sarasas
void rodytiVisus(const vector<Filmas>& filmai)
{
    if (filmai.empty())
    {
        linija();
        cout << "Kataloge nera filmu.\n";
        linija();
        return;
    }

    cout << "\n=============== VISI FILMAI ===============\n";

    int kiekis = filmai.size();
    for (int i = 0; i < kiekis; i++)
    {
        rodytiFilma(filmai[i], i + 1); // +1 nes vartotojas mato nuo 1
    }
    linija();
}

// isveda visus skirtingus zanrus, kurie yra kataloge
// (kad vartotojas zinotu is ko rinktis pries paieska)
void rodytiZanrus(const vector<Filmas>& filmai)
{
    cout << "Esami zanrai: ";

    vector<string> matyti; // cia kaupiam jau parodytus zanrus, kad nesikartotu
    int kiekis = filmai.size();
    for (int i = 0; i < kiekis; i++)
    {
        bool jauYra = false;
        for (int j = 0; j < (int)matyti.size(); j++)
        {
            if (matyti[j] == filmai[i].zanras)
            {
                jauYra = true;
                break;
            }
        }

        if (!jauYra)
        {
            if (!matyti.empty()) cout << ", "; // kableli dedam tik tarp zanru
            cout << filmai[i].zanras;
            matyti.push_back(filmai[i].zanras);
        }
    }

    cout << "\n";
}

// parodo visus filmus ir papraso pasirinkti numeri.
// grazina filmo indeksa (nuo 0), arba -1 jei tokio filmo nera.
// sita naudojam visur, kur reikia pasirinkti filma (perziura, redagavimas, salinimas).
int pasirinktiFilma(const vector<Filmas>& filmai, string klausimas)
{
    if (filmai.empty())
    {
        linija();
        cout << "Kataloge nera filmu.\n";
        linija();
        return -1;
    }

    rodytiVisus(filmai);

    cout << klausimas << "\n> ";
    int numeris = nuskaitytiSkaiciu();
    numeris = numeris - 1; // vartotojas mato nuo 1, o vector prasideda nuo 0

    if (numeris < 0 || numeris >= (int)filmai.size())
    {
        linija();
        cout << "Tokio filmo nera.\n";
        linija();
        return -1;
    }

    return numeris;
}

// ============================================================
// CREATE - naujo filmo pridejimas
// ============================================================

void pridetiFilma(vector<Filmas>& filmai)
{
    Filmas f;

    cout << "Iveskite filmo pavadinima (pvz. Matrica):\n> ";
    getline(cin, f.pavadinimas);

    cout << "Iveskite zanra (pvz. Drama):\n> ";
    getline(cin, f.zanras);

    f.metai = ivestiSveika("Iveskite metus (pvz. 1999)", 1888, 2100);
    f.reitingas = ivestiDecimal("Iveskite reitinga nuo 0 iki 10 (pvz. 8.5)", 0, 10);

    filmai.push_back(f);
    issaugotiFilmus(filmai); // iskart issaugom i faila

    linija();
    cout << "Filmas sekmingai pridetas.\n";
    linija();
}

// ============================================================
// READ - vieno filmo perziura
// ============================================================

void rodytiKonkretu(const vector<Filmas>& filmai)
{
    int indeksas = pasirinktiFilma(filmai, "Iveskite filmo numeri (pvz. 1):");
    if (indeksas == -1) return;

    linija();
    rodytiFilma(filmai[indeksas], indeksas + 1);
    linija();
}

// ============================================================
// UPDATE - filmo redagavimas
// ============================================================

void redaguotiFilma(vector<Filmas>& filmai)
{
    int indeksas = pasirinktiFilma(filmai, "Iveskite filmo numeri, kuri norite redaguoti (pvz. 1):");
    if (indeksas == -1) return;

    Filmas& f = filmai[indeksas]; // dirbam tiesiai su pasirinktu filmu

    // submeniu - kad nereiketu visko vesti is naujo, klausiam ka tiksliai keisti
    while (true)
    {
        linija();
        cout << "Redaguojamas filmas: " << f.pavadinimas << "\n";
        linija();
        cout << "Ka norite redaguoti?\n";
        cout << "1. Pavadinima\n";
        cout << "2. Zanra\n";
        cout << "3. Metus\n";
        cout << "4. Reitinga\n";
        cout << "5. Baigti redagavima\n";
        cout << "Pasirinkite veiksma (skaiciu nuo 1 iki 5)\n> ";

        int pasirinkimas = nuskaitytiSkaiciu();

        if (pasirinkimas == 5)
        {
            break;
        }

        switch (pasirinkimas)
        {
            case 1:
                cout << "Naujas pavadinimas (pvz. Matrica):\n> ";
                getline(cin, f.pavadinimas);
                break;
            case 2:
                cout << "Naujas zanras (pvz. Drama):\n> ";
                getline(cin, f.zanras);
                break;
            case 3:
                f.metai = ivestiSveika("Nauji metai (pvz. 1999)", 1888, 2100);
                break;
            case 4:
                f.reitingas = ivestiDecimal("Naujas reitingas nuo 0 iki 10 (pvz. 8.5)", 0, 10);
                break;
            default:
                linija();
                cout << "Tokio veiksmo nera.\n";
                linija();
                continue; // nieko nepakeitem, gristam i submeniu
        }

        issaugotiFilmus(filmai); // issaugom po kiekvieno pakeitimo
        linija();
        cout << "Pakeitimas issaugotas.\n";
        linija();
    }
}

// ============================================================
// DELETE - filmo pasalinimas
// ============================================================

void pasalintiFilma(vector<Filmas>& filmai)
{
    int indeksas = pasirinktiFilma(filmai, "Iveskite filmo numeri, kuri norite pasalinti (pvz. 1):");
    if (indeksas == -1) return;

    // su vector galima patogiai istrinti per erase
    filmai.erase(filmai.begin() + indeksas);
    issaugotiFilmus(filmai);

    linija();
    cout << "Filmas sekmingai pasalintas.\n";
    linija();
}

// ============================================================
// PAPILDOMA 1 - paieska pagal zanra
// ============================================================

void ieskotiPagalZanra(const vector<Filmas>& filmai)
{
    if (filmai.empty())
    {
        linija();
        cout << "Kataloge nera filmu.\n";
        linija();
        return;
    }

    // pirma parodom is kokiu zanru galima rinktis
    rodytiZanrus(filmai);

    string zanras;
    cout << "Iveskite zanra, kurio ieskote (didziosios/mazosios raides nesvarbu):\n> ";
    getline(cin, zanras);

    cout << "\n===== RASTI FILMAI (" << zanras << ") =====\n";

    int rasta = 0;
    int kiekis = filmai.size();
    for (int i = 0; i < kiekis; i++)
    {
        // lyginam abu zanrus mazosiomis raidemis, kad "drama" == "Drama"
        if (iMazasias(filmai[i].zanras) == iMazasias(zanras))
        {
            rodytiFilma(filmai[i], i + 1);
            rasta++;
        }
    }

    if (rasta == 0)
    {
        cout << "Tokio zanro filmu nerasta.\n";
    }
    linija();
}

// ============================================================
// PAPILDOMA 2 - rikiavimas pagal reitinga (nuo didziausio)
// ============================================================

void rikiuotiPagalReitinga(vector<Filmas>& filmai)
{
    if (filmai.empty())
    {
        linija();
        cout << "Kataloge nera filmu.\n";
        linija();
        return;
    }

    int kiekis = filmai.size();

    // paprastas burbuliuko (bubble sort) rikiavimas mazejimo tvarka
    for (int i = 0; i < kiekis - 1; i++)
    {
        for (int j = 0; j < kiekis - 1 - i; j++)
        {
            if (filmai[j].reitingas < filmai[j + 1].reitingas)
            {
                swap(filmai[j], filmai[j + 1]); // sukeiciam vietomis
            }
        }
    }

    issaugotiFilmus(filmai); // issaugom jau surikiuota tvarka

    linija();
    cout << "Filmai surikiuoti pagal reitinga (nuo didziausio).\n";
    rodytiVisus(filmai);
}

// ============================================================
// PAPILDOMA 3 - vidurkis ir ataskaita i faila
// ============================================================

void skaiciuotiVidurki(const vector<Filmas>& filmai)
{
    if (filmai.empty())
    {
        linija();
        cout << "Kataloge nera filmu.\n";
        linija();
        return;
    }

    double suma = 0;
    int geriausioIndeksas = 0;
    int kiekis = filmai.size();

    for (int i = 0; i < kiekis; i++)
    {
        suma += filmai[i].reitingas;

        // ieskom geriausio filmo
        if (filmai[i].reitingas > filmai[geriausioIndeksas].reitingas)
        {
            geriausioIndeksas = i;
        }
    }

    double vidurkis = suma / kiekis;

    // rezultatus issaugom i atskira ataskaitos faila
    ofstream fout("ataskaita.txt");
    fout << fixed << setprecision(2);
    fout << "==== FILMU KATALOGO ATASKAITA ====\n";
    fout << "Filmu skaicius: " << kiekis << "\n";
    fout << "Vidutinis reitingas: " << vidurkis << "\n";
    fout << "Geriausias filmas: " << filmai[geriausioIndeksas].pavadinimas
         << " (" << filmai[geriausioIndeksas].reitingas << ")\n";
    fout.close();

    linija();
    cout << fixed << setprecision(2);
    cout << "Filmu skaicius: " << kiekis << "\n";
    cout << "Vidutinis reitingas: " << vidurkis << "\n";
    cout << "Geriausias filmas: " << filmai[geriausioIndeksas].pavadinimas
         << " (" << filmai[geriausioIndeksas].reitingas << ")\n";
    linija();
    cout << "Ataskaita issaugota i ataskaita.txt\n";
    linija();
}

// ============================================================
// PAGRINDINE PROGRAMA - meniu
// ============================================================

int main()
{
    vector<Filmas> filmai;
    nuskaitytiFilmus(filmai); // pradiniai duomenys is failo

    while (true)
    {
        linija();
        cout << "========== FILMU KATALOGAS ==========\n";
        cout << "1. Prideti nauja filma\n";
        cout << "2. Perziureti visus filmus\n";
        cout << "3. Perziureti konkretu filma\n";
        cout << "4. Redaguoti filma\n";
        cout << "5. Pasalinti filma\n";
        cout << "6. Ieskoti pagal zanra\n";
        cout << "7. Rikiuoti pagal reitinga\n";
        cout << "8. Skaiciuoti vidurki ir issaugoti ataskaita\n";
        cout << "9. Iseiti\n";
        linija();
        cout << "Pasirinkite veiksma (skaiciu nuo 1 iki 9)\n> ";

        int pasirinkimas = nuskaitytiSkaiciu(); // -1 jei ivesta ne skaicius

        switch (pasirinkimas)
        {
            case 1:
                pridetiFilma(filmai);
                break;
            case 2:
                rodytiVisus(filmai);
                break;
            case 3:
                rodytiKonkretu(filmai);
                break;
            case 4:
                redaguotiFilma(filmai);
                break;
            case 5:
                pasalintiFilma(filmai);
                break;
            case 6:
                ieskotiPagalZanra(filmai);
                break;
            case 7:
                rikiuotiPagalReitinga(filmai);
                break;
            case 8:
                skaiciuotiVidurki(filmai);
                break;
            case 9:
                linija();
                cout << "Aciu viso gero\n";
                linija();
                return 0;
            default:
                linija();
                cout << "Tokio veiksmo nera.\n";
                linija();
                break;
        }
    }

    return 0;
}
