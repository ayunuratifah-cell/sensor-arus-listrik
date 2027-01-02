#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "input.h"

/* Nama Modul : Input Data Sensor
   Kontributor: Aisyah Ayu Nur Atiffah*/

//Fungsi baca teks
void bacaTeks(char teks[], int ukuran) {
    int karakter;
    size_t panjang;

    // Memeriksa parameter
    if (teks == NULL || ukuran <= 0) {
        return;
    }

    // Membaca teks dari keyboard
    if (fgets(teks, ukuran, stdin) == NULL) {
        teks[0] = '\0';
        return;
    }

    panjang = strlen(teks);

    // Menghapus karakter newline
    if (panjang > 0 && teks[panjang - 1] == '\n') {
        teks[panjang - 1] = '\0';
    } else {
        // Membersihkan sisa input jika terlalu panjang
        while ((karakter = getchar()) != '\n' &&
               karakter != EOF) {
        }
    }
}

//Fungsi baca int
void bacaInteger(int *angka) {
    char input[100];
    char sisa;

    if (angka == NULL) {
        return;
    }

    if (fgets(input, sizeof(input), stdin) == NULL ||
        sscanf(input, " %d %c", angka, &sisa) != 1) {
        *angka = 0;
    }
}

//Fungsi baca desimal
void bacaDesimal(float *angka) {
    char input[100];
    char sisa;

    if (angka == NULL) {
        return;
    }

    if (fgets(input, sizeof(input), stdin) == NULL ||
        sscanf(input, " %f %c", angka, &sisa) != 1) {
        *angka = 0;
    }
}

//Fungsi validasi data
int dataValid(
    const char nama[],
    int jenis,
    float nilai,
    float faktor,
    float batas
) {
    int i;
    int hanyaSpasi = 1;

    // Memeriksa nama jalur
    if (nama == NULL) {
        return 0;
    }

    // Memeriksa apakah nama hanya berisi spasi
    for (i = 0; nama[i] != '\0'; i++) {
        if (!isspace((unsigned char)nama[i])) {
            hanyaSpasi = 0;
            break;
        }
    }

    if (hanyaSpasi) {
        return 0;
    }

    // Memeriksa jenis sensor
    if (jenis < 1 || jenis > 3) {
        return 0;
    }

    // Memeriksa nilai sensor, kalibrasi, dan batas arus
    if (nilai <= 0 || faktor <= 0 || batas <= 0) {
        return 0;
    }

    return 1;
}

//Fungsi input data
int inputData(
    Sensor data[],
    int *jumlahTersimpan,
    int targetN
) {
    char kode[10];
    char nama[PJG_NAMA];

    int jenis;
    int valid;

    float nilai;
    float faktor;
    float batas;

    // Pemeriksaan parameter
    if (data == NULL || jumlahTersimpan == NULL) {
        return 0;
    }

    // Memeriksa jumlah sensor
    if (*jumlahTersimpan >= targetN) {
        printf("\nJumlah sensor sudah terpenuhi!\n");
        return 0;
    }

    // Membuat kode sensor otomatis
int nomorSensor = *jumlahTersimpan + 1;

// Memastikan nomor sensor berada dalam rentang
if (nomorSensor < 1 || nomorSensor > MAX_SENSOR) {
    return 0;
}

// Membentuk kode C01 sampai C20
kode[0] = 'C';
kode[1] = '0' + (nomorSensor / 10);
kode[2] = '0' + (nomorSensor % 10);
kode[3] = '\0';

    printf("\nMasukkan data sensor:\n");

    do {
        jenis = 0;
        nilai = 0;
        faktor = 0;
        batas = 0;
        nama[0] = '\0';

        printf("\nKode Sensor       : %s\n", kode);

        printf("Nama Jalur        : ");
        bacaTeks(nama, PJG_NAMA);

        printf("Jenis Sensor (1-3): ");
        bacaInteger(&jenis);

        printf("Nilai Sensor      : ");
        bacaDesimal(&nilai);

        printf("Faktor Kalibrasi  : ");
        bacaDesimal(&faktor);

        printf("Batas Arus (A)    : ");
        bacaDesimal(&batas);

        valid = dataValid(
            nama,
            jenis,
            nilai,
            faktor,
            batas
        );

        if (!valid) {
            printf("\nData Sensor tidak Valid!\n");
            printf("Ulangi pengisian data.\n");
        }

    } while (!valid);

    // Menyimpan data ke array of record
    strcpy(data[*jumlahTersimpan].kodeSensor, kode);
    strcpy(data[*jumlahTersimpan].namaJalur, nama);

    data[*jumlahTersimpan].jenisSensor = jenis;
    data[*jumlahTersimpan].nilaiSensor = nilai;
    data[*jumlahTersimpan].faktorKalibrasi = faktor;
    data[*jumlahTersimpan].batasArus = batas;

    // Inisialisasi hasil perhitungan
    data[*jumlahTersimpan].arusAktual = 0;
    data[*jumlahTersimpan].persentaseBeban = 0;
    data[*jumlahTersimpan].kelebihanArus = 0;
    data[*jumlahTersimpan].status[0] = '\0';

    // Memperbarui jumlah data
    (*jumlahTersimpan)++;

    printf("\nData sensor berhasil disimpan!\n");

    return 1;
}
