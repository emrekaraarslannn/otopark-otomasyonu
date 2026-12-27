#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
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
    string plaka = oku("Plaka (bosluksuz): ");
    if (plaka == "" || plaka.find(' ') != string::npos) { cout << "Gecersiz plaka!" << endl; return; }
    if (bul(plaka) != -1) { cout << "Bu arac zaten otoparkta!" << endl; return; }
    int tip = atoi(oku("Arac tipi (1-Motosiklet 2-Otomobil 3-Minibus): ").c_str());
    if (tip < 1 || tip > 3) { cout << "Gecersiz arac tipi!" << endl; return; }
    araclar[yer].plaka = plaka;
    araclar[yer].tip = tip;
    kaydet();
    cout << "Arac eklendi. Park yeri: " << yer + 1 << endl;
}

void ara() {
    string plaka = oku("Aranacak plaka: ");
    int i = bul(plaka);
    if (plaka == "" || i == -1) cout << "Arac bulunamadi." << endl;
    else yazdir(i);
}

void listele() {
    int dolu = 0;
    for (int i = 0; i < KAPASITE; i++)
        if (araclar[i].plaka != "") {
            yazdir(i);
            dolu++;
        }
    cout << "Dolu: " << dolu << " / Bos: " << KAPASITE - dolu << endl;
}

void cikis() {
    string plaka = oku("Cikis yapacak plaka: ");
    int i = bul(plaka);
    if (plaka == "" || i == -1) { cout << "Arac bulunamadi." << endl; return; }
    int saat = atoi(oku("Kac saat kaldi: ").c_str());
    if (saat < 1) { cout << "Gecersiz saat!" << endl; return; }
    int ucret = 50;
    if (araclar[i].tip == 1) ucret = 20;
    if (araclar[i].tip == 2) ucret = 30;
    kazanc += saat * ucret;
    araclar[i].plaka = "";
    kaydet();
    cout << "Ucret: " << saat * ucret << " TL. Arac kaydi silindi." << endl;
}

void doluluk() {
    for (int i = 0; i < KAPASITE; i++) {
        cout << "Yer " << i + 1 << ": ";
        if (araclar[i].plaka == "") cout << "Bos" << endl;
        else cout << araclar[i].plaka << endl;
    }
}

int main() {
    yukle();
    while (true) {
        cout << endl << "===== OTOPARK OTOMASYONU =====" << endl;
        cout << "1. Arac Ekle" << endl;
        cout << "2. Arac Ara" << endl;
        cout << "3. Araclari Listele" << endl;
        cout << "4. Arac Cikisi (Sil)" << endl;
        cout << "5. Doluluk Durumu" << endl;
        cout << "6. Toplam Kazanc" << endl;
        cout << "0. Programdan Cik" << endl;
        string secim = oku("Seciminiz: ");
        if (secim == "1") ekle();
        else if (secim == "2") ara();
        else if (secim == "3") listele();
        else if (secim == "4") cikis();
        else if (secim == "5") doluluk();
        else if (secim == "6") cout << "Toplam kazanc: " << kazanc << " TL" << endl;
        else if (secim == "0") break;
        else cout << "Gecersiz secim!" << endl;
    }
}
