#include <stdio.h>
#include <stddef.h>
#include "laporan.h"

/*
 * MODUL LAPORAN
 * Kontributor: [Nama lengkap Ojan]
 *
 * Tugas:
 * 1. Menampilkan seluruh data sensor.
 * 2. Menampilkan hasil perhitungan sensor.
 * 3. Menampilkan hasil rekapitulasi.
 * 4. Menampilkan detail sensor dengan arus terbesar.
 *
 * Implementasi dikerjakan oleh kontributor.
 */

#define LEBAR_GARIS 100

// Mengubah kode jenis sensor menjadi nama jenisnya
static const char *namaJenis(int jenis) {
    switch (jenis) {
        case 1:  return "CT";
        case 2:  return "Hall Effect";
        case 3:  return "Rogowski Coil";
        default: return "-";
    }
}

// Mencetak garis pemisah dari karakter tertentu
static void cetakGaris(char karakter) {
    int i;

    for (i = 0; i < LEBAR_GARIS; i++) {
        putchar(karakter);
    }
    putchar('\n');
}

// 1. Menampilkan seluruh data sensor (data hasil input)
static void tampilDataSensor(const Sensor data[], int jumlah) {
    int i;

    printf("DATA SENSOR\n");
    cetakGaris('-');
    printf("%-6s %-24s %-14s %12s %16s %11s\n",
           "Kode", "Nama Jalur", "Jenis Sensor",
           "Nilai Sensor", "Faktor Kalibrasi", "Batas Arus");
    cetakGaris('-');

    for (i = 0; i < jumlah; i++) {
        printf("%-6s %-24.24s %-14s %12.2f %16.2f %11.2f\n",
               data[i].kodeSensor,
               data[i].namaJalur,
               namaJenis(data[i].jenisSensor),
               data[i].nilaiSensor,
               data[i].faktorKalibrasi,
               data[i].batasArus);
    }
    cetakGaris('-');
}

// 2. Menampilkan hasil perhitungan setiap sensor
static void tampilHasilPerhitungan(const Sensor data[], int jumlah) {
    int i;

    printf("HASIL PERHITUNGAN SETIAP SENSOR\n");
    cetakGaris('-');
    printf("%-6s %-24s %12s %14s %16s  %-8s\n",
           "Kode", "Nama Jalur", "Arus Aktual",
           "Beban (%)", "Kelebihan Arus", "Status");
    cetakGaris('-');

    for (i = 0; i < jumlah; i++) {
        printf("%-6s %-24.24s %12.2f %14.2f %16.2f  %-8s\n",
               data[i].kodeSensor,
               data[i].namaJalur,
               data[i].arusAktual,
               data[i].persentaseBeban,
               data[i].kelebihanArus,
               data[i].status);
    }
    cetakGaris('-');
}

// 3. Menampilkan hasil rekapitulasi
static void tampilRekapitulasi(const Rekapitulasi *rekap) {
    printf("REKAPITULASI\n");
    printf("  Rata-rata Arus  : %.2f A\n", rekap->rataRataArus);
    printf("  Total Kelebihan : %.2f A\n", rekap->totalKelebihanArus);
    printf("  Jumlah Sensor:\n");
    printf("    NORMAL   : %d\n", rekap->jumlahNormal);
    printf("    WARNING  : %d\n", rekap->jumlahWarning);
    printf("    OVERLOAD : %d\n", rekap->jumlahOverload);
}

// 4. Menampilkan detail sensor dengan arus terbesar
static void tampilArusTertinggi(
    const Sensor data[],
    const Rekapitulasi *rekap
) {
    const Sensor *tertinggi;

    if (rekap->indeksArusTertinggi < 0) {
        return;
    }

    tertinggi = &data[rekap->indeksArusTertinggi];

    printf("SENSOR DENGAN ARUS TERTINGGI\n");
    printf("  Kode Sensor           : %s\n", tertinggi->kodeSensor);
    printf("  Nama Jalur Distribusi : %s\n", tertinggi->namaJalur);
    printf("  Jenis Sensor          : %s\n",
           namaJenis(tertinggi->jenisSensor));
    printf("  Arus Aktual           : %.2f A\n", tertinggi->arusAktual);
    printf("  Batas Arus            : %.2f A\n", tertinggi->batasArus);
    printf("  Kelebihan Arus        : %.2f A\n", tertinggi->kelebihanArus);
}

// Modul laporan utama, dipanggil dari program utama (menu 2)
void cetakLaporan(
    const Sensor data[],
    int jumlah,
    const Rekapitulasi *rekap
) {
    // Memeriksa parameter dan data
    if (data == NULL || rekap == NULL || jumlah <= 0) {
        printf("\nBelum ada data sensor.\n");
        return;
    }

    printf("\n");
    cetakGaris('=');
    printf("%*s\n", (LEBAR_GARIS + 39) / 2,
           "MONITORING SENSOR ARUS LISTRIK INDUSTRI");
    cetakGaris('=');

    tampilDataSensor(data, jumlah);
    printf("\n");
    tampilHasilPerhitungan(data, jumlah);
    printf("\n");
    tampilRekapitulasi(rekap);
    printf("\n");
    tampilArusTertinggi(data, rekap);

    cetakGaris('=');
}
