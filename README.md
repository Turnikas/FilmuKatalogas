# Filmų katalogas

## 1. Projekto pavadinimas
Filmų katalogas – C++ konsolinė programa filmų sąrašui tvarkyti.

## 2. Projekto tikslas
Sukurti konsolinę programą, kuri leidžia tvarkyti filmų katalogą (pridėti, peržiūrėti,
redaguoti, šalinti) ir saugoti duomenis tekstiniame faile.

## 3. Pasirinktos temos aprašymas
Kiekvienas filmas saugomas struktūroje `Filmas`, kurioje yra:
- pavadinimas (`string`),
- žanras (`string`),
- metai (`int`),
- reitingas 0–10 (`double`).

Visi filmai laikomi `vector<Filmas>` kolekcijoje. Pradiniai duomenys nuskaitomi iš
failo `filmai.txt`.

## 4. Programos funkcionalumo aprašymas

CRUD operacijos:
- **Create** – pridėti naują filmą (1).
- **Read** – peržiūrėti visus filmus (2) arba vieną pagal numerį (3).
- **Update** – redaguoti filmą (4). Pasirinkus filmą, galima keisti tik norimą lauką,
  nereikia visko vesti iš naujo.
- **Delete** – pašalinti filmą (5).

Įvesties tikrinimas:
- Jei įvedamas ne skaičius arba reikšmė ne intervale, programa prašo įvesti iš naujo.
- Pasirinkus neegzistuojantį meniu veiksmą, parašoma „Tokio veiksmo nera.".

Visi pakeitimai iškart išsaugomi į `filmai.txt`, todėl duomenys išlieka ir paleidus
programą iš naujo.

## 5. Naudojamų failų aprašymas
- `main.cpp` – programos kodas.
- `filmai.txt` – duomenys. Viena eilutė = vienas filmas, laukai atskirti `;`:
  ```
  Pavadinimas;Zanras;Metai;Reitingas
  ```
  Pavyzdys: `Matrica;Fantastika;1999;8.7`
- `ataskaita.txt` – ataskaitos failas (sukuriamas paspaudus 8 punktą).

## 6. Programos paleidimo instrukcija
1. Tame pačiame aplanke turi būti `main.cpp` ir `filmai.txt`.
2. Kompiliuoti: `g++ -std=c++17 main.cpp -o filmai`
3. Paleisti: `filmai.exe` (Windows) arba `./filmai` (Linux/macOS).
4. Valdoma įvedant meniu punkto numerį (1–9).

## 7. Papildomų funkcijų aprašymas
- **Paieška pagal žanrą** (6) – parodo visus esamus žanrus, tada suranda nurodyto žanro
  filmus. Neskiria didžiųjų/mažųjų raidžių (`drama` = `Drama`).
- **Rikiavimas pagal reitingą** (7) – surikiuoja filmus nuo didžiausio reitingo
  (bubble sort algoritmas) ir išsaugo naują tvarką į failą.
- **Vidurkis ir ataskaita** (8) – apskaičiuoja vidutinį reitingą, randa geriausią filmą
  ir įrašo rezultatus į `ataskaita.txt`.
