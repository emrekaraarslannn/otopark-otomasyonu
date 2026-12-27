#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

struct Arac {
    string plaka;
    int tip;
};

const int KAPASITE = 20;
Arac araclar[KAPASITE];
int kazanc = 0;

string oku(string mesaj) {
    string s;
    cout << mesaj;
    if (!getline(cin, s)) exit(0);
    return s;
}

int bul(string plaka) {
    for (int i = 0; i < KAPASITE; i++)
        if (araclar[i].plaka == plaka) return i;
    return -1;
}

void kaydet() {
    ofstream dosya("araclar.txt");
    for (int i = 0; i < KAPASITE; i++)
        if (araclar[i].plaka != "")
            dosya << i << " " << araclar[i].plaka << " " << araclar[i].tip << endl;
    ofstream para("kazanc.txt");
    para << kazanc;
}

void yukle() {
    ifstream dosya("araclar.txt");
    int yer, tip;
    string plaka;
    while (dosya >> yer >> plaka >> tip) {
        araclar[yer].plaka = plaka;
        araclar[yer].tip = tip;
    }
    ifstream para("kazanc.txt");
    para >> kazanc;
}

void yazdir(int i) {
    cout << "Yer: " << i + 1 << " | Plaka: " << araclar[i].plaka << " | Tip: " << araclar[i].tip << endl;
}

void ekle() {
    int yer = bul("");
    if (yer == -1) { cout << "Otopark dolu!" << endl; return; }
    string plaka = oku("Plaka (boþluksuz): ");
    if (plaka == "" || plaka.find(' ') != string::npos) { cout << "Geçersiz plaka!" << endl; return; }
    if (bul(plaka) != -1) { cout << "Bu araç zaten otoparkta!" << endl; return; }
    int tip = atoi(oku("Araç tipi (1-Motosiklet 2-Otomobil 3-Minibüs): ").c_str());
    if (tip < 1 || tip > 3) { cout << "Geçersiz araç tipi!" << endl; return; }
    araclar[yer].plaka = plaka;
    araclar[yer].tip = tip;
    kaydet();
    cout << "Araç eklendi. Park yeri: " << yer + 1 << endl;
}

void ara() {
    string plaka = oku("Aranacak plaka: ");
    int i = bul(plaka);
    if (plaka == "" || i == -1) cout << "Araç bulunamadý." << endl;
    else yazdir(i);
}

void listele() {
    int dolu = 0;
    for (int i = 0; i < KAPASITE; i++)
        if (araclar[i].plaka != "") {
            yazdir(i);
            dolu++;
        }
    cout << "Dolu: " << dolu << " / Boþ: " << KAPASITE - dolu << endl;
}

void cikis() {
    string plaka = oku("Çýkýþ yapacak plaka: ");
    int i = bul(plaka);
    if (plaka == "" || i == -1) { cout << "Araç bulunamadý." << endl; return; }
    int saat = atoi(oku("Kaç saat kaldý: ").c_str());
    if (saat < 1) { cout << "Geçersiz saat!" << endl; return; }
    int ucret = 50;
    if (araclar[i].tip == 1) ucret = 20;
    if (araclar[i].tip == 2) ucret = 30;
    kazanc += saat * ucret;
    araclar[i].plaka = "";
    kaydet();
    cout << "Ücret: " << saat * ucret << " TL. Araç kaydý silindi." << endl;
}

void doluluk() {
    for (int i = 0; i < KAPASITE; i++) {
        cout << "Yer " << i + 1 << ": ";
        if (araclar[i].plaka == "") cout << "Boþ" << endl;
        else cout << araclar[i].plaka << endl;
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(1254);
    SetConsoleCP(1254);
#endif
    yukle();
    while (true) {
        cout << endl << "===== OTOPARK OTOMASYONU =====" << endl;
        cout << "1. Araç Ekle" << endl;
        cout << "2. Araç Ara" << endl;
        cout << "3. Araçlarý Listele" << endl;
        cout << "4. Araç Çýkýþý (Sil)" << endl;
        cout << "5. Doluluk Durumu" << endl;
        cout << "6. Toplam Kazanç" << endl;
        cout << "0. Programdan Çýk" << endl;
        string secim = oku("Seçiminiz: ");
        if (secim == "1") ekle();
        else if (secim == "2") ara();
        else if (secim == "3") listele();
        else if (secim == "4") cikis();
        else if (secim == "5") doluluk();
        else if (secim == "6") cout << "Toplam kazanç: " << kazanc << " TL" << endl;
        else if (secim == "0") break;
        else cout << "Geçersiz seçim!" << endl;
    }
}
