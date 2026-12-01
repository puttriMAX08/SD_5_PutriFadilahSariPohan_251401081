#include <iostream>
#include <vector>
using namespace std;

void gabung(vector<int>& data, int kiri, int tengah, int kanan) {
    int panjangKiri  = tengah - kiri + 1;
    int panjangKanan = kanan - tengah;

    vector<int> bagianKiri(data.begin() + kiri, data.begin() + tengah + 1);
    vector<int> bagianKanan(data.begin() + tengah + 1, data.begin() + kanan + 1);

    int a = 0;
    int b = 0;
    int posisi = kiri;

    while (a < panjangKiri && b < panjangKanan) {
        if (bagianKiri[a] <= bagianKanan[b]) {
            data[posisi++] = bagianKiri[a++];
        } else {
            data[posisi++] = bagianKanan[b++];
        }
    }

    while (a < panjangKiri) {
        data[posisi++] = bagianKiri[a++];
    }
    while (b < panjangKanan) {
        data[posisi++] = bagianKanan[b++];
    }
}

void urutkan(vector<int>& data, int kiri, int kanan) {
    if (kiri >= kanan) {
        return;
    }

    int tengah = kiri + (kanan - kiri) / 2;

    urutkan(data, kiri, tengah);
    urutkan(data, tengah + 1, kanan);
    gabung(data, kiri, tengah, kanan);
}

void tampilkan(const vector<int>& data) {
    for (int angka : data) {
        cout << angka << " ";
    }
    cout << endl;
}

int main() {
    system("cls");
    int pilihan;
    cout << " PROGRAM MERGE SORT " << endl;
    cout << "1. Pakai data contoh" << endl;
    cout << "2. Input data sendiri" << endl;
    cout << "Pilih (1/2): ";
    cin >> pilihan;

    vector<int> angka;

    if (pilihan == 2) {
        int jumlah;
        cout << "Jumlah data: ";
        cin >> jumlah;

        angka.resize(jumlah);
        cout << "Masukkan " << jumlah << " angka : ";
        for (int i = 0; i < jumlah; i++) {
            cin >> angka[i];
        }
    } else {
        angka = {45, 22, 71, 9, 88, 15, 12, 18};
    }

    cout << "\nData sebelum diurutkan : ";
    tampilkan(angka);

    if (!angka.empty()) {
        urutkan(angka, 0, (int)angka.size() - 1);
    }

    cout << "Data setelah diurutkan : ";
    tampilkan(angka);

    return 0;
}