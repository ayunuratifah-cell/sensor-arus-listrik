#include <stddef.h>
#include <string.h>
#include "rekap.h"

/*
 * MODUL REKAPITULASI
 * Kontributor: [Nama lengkap Ojan]
 *
 * Tugas:
 * 1. Menghitung rata-rata arus.
 * 2. Menghitung total kelebihan arus.
 * 3. Menghitung jumlah NORMAL, WARNING, OVERLOAD.
 * 4. Menentukan sensor dengan arus terbesar.
 *
 * Implementasi dikerjakan oleh kontributor.
 */

// Menghitung rata-rata arus aktual seluruh sensor
// Rata-rata = total arus aktual / jumlah sensor
static float hitungRataRataArus(const Sensor data[], int jumlah) {
    float total = 0;
    int i;

    if (jumlah <= 0) {
        return 0;
    }

    for (i = 0; i < jumlah; i++) {
        total += data[i].arusAktual;
    }

    return total / jumlah;
}

// Menghitung total kelebihan arus
// Hanya sensor berstatus OVERLOAD yang dijumlahkan
static float hitungTotalKelebihanArus(const Sensor data[], int jumlah) {
    float total = 0;
    int i;

    for (i = 0; i < jumlah; i++) {
        if (strcmp(data[i].status, "OVERLOAD") == 0) {
            total += data[i].kelebihanArus;
        }
    }

    return total;
}

// Menghitung jumlah sensor dengan status tertentu
// Dipakai untuk "NORMAL", "WARNING", dan "OVERLOAD"
static int hitungJumlahStatus(
    const Sensor data[],
    int jumlah,
    const char status[]
) {
    int hitung = 0;
    int i;

    for (i = 0; i < jumlah; i++) {
        if (strcmp(data[i].status, status) == 0) {
            hitung++;
        }
    }

    return hitung;
}

// Mencari sensor dengan arus aktual terbesar
// Mengembalikan indeks sensor tersebut (-1 jika data kosong)
static int cariIndeksArusTertinggi(const Sensor data[], int jumlah) {
    int indeks = 0;
    int i;

    if (jumlah <= 0) {
        return -1;
    }

    for (i = 1; i < jumlah; i++) {
        if (data[i].arusAktual > data[indeks].arusAktual) {
            indeks = i;
        }
    }

    return indeks;
}

// Menjalankan seluruh perhitungan rekapitulasi
// Hasilnya disimpan ke record Rekapitulasi (passing by address)
void hitungRekapitulasi(
    const Sensor data[],
    int jumlah,
    Rekapitulasi *rekap
) {
    // Memeriksa parameter
    if (data == NULL || rekap == NULL) {
        return;
    }

    rekap->rataRataArus       = hitungRataRataArus(data, jumlah);
    rekap->totalKelebihanArus = hitungTotalKelebihanArus(data, jumlah);

    rekap->jumlahNormal   = hitungJumlahStatus(data, jumlah, "NORMAL");
    rekap->jumlahWarning  = hitungJumlahStatus(data, jumlah, "WARNING");
    rekap->jumlahOverload = hitungJumlahStatus(data, jumlah, "OVERLOAD");

    rekap->indeksArusTertinggi = cariIndeksArusTertinggi(data, jumlah);
}
