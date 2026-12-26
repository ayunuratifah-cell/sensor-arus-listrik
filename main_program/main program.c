
#include <stdio.h>

#include "sensor.h"
#include "input.h"
#include "tampilan.h"
#include "perhitungan.h"
#include "rekap.h"
#include "laporan.h"

/* Nama Modul : Program Utama
   Kontributor: Aisyah Ayu Nur Atiffah
   Deskripsi  : Mengatur alur program dan menghubungkan
                seluruh modul monitoring sensor arus.*/

int main(void) {

    // Variabel lokal program
    Sensor dataSensor[MAX_SENSOR];

    int targetN;
    int jumlahTersimpan = 0;
    int pilihan = 0;

    Rekapitulasi hasilRekap;

    // INPUT JUMLAH SENSOR
    do {
        printf("\nJumlah sensor (1-%d): ", MAX_SENSOR);
        bacaInteger(&targetN);

        if (targetN < 1 || targetN > MAX_SENSOR) {
            printf("Jumlah sensor tidak valid!\n");
            printf("Masukkan jumlah sensor antara 1 sampai 20.\n");
        }

    } while (targetN < 1 || targetN > MAX_SENSOR);

    // MENAMPILKAN JENIS SENSOR
    tampilJenisSensor();

    // MENU UTAMA
    do {
        tampilMenu();

        printf("Pilihan: ");
        bacaInteger(&pilihan);

        switch (pilihan) {
            case 1:
                // INPUT DATA SENSOR
                if (inputData(
                    dataSensor,
                    &jumlahTersimpan,
                    targetN
                )) {

                    // MENGHITUNG DATA SENSOR BARU
                    hitungDataSensor(
                        &dataSensor[jumlahTersimpan - 1]
                    );

                    // MEMPERBARUI REKAPITULASI
                    hitungRekapitulasi(
                        dataSensor,
                        jumlahTersimpan,
                        &hasilRekap
                    );
                }
                break;
            case 2:
                // CETAK LAPORAN
                if (jumlahTersimpan == 0) {
                    printf("\nBelum ada data sensor.\n");
                } else {

                    hitungRekapitulasi(
                        dataSensor,
                        jumlahTersimpan,
                        &hasilRekap
                    );

                    cetakLaporan(
                        dataSensor,
                        jumlahTersimpan,
                        &hasilRekap
                    );
                }
                break;
            case 3:
                printf("\nProgram selesai. Terima kasih!\n");
                break;

            default:
                printf("\nNilai opsi menu tidak valid!\n");
                printf("Masukkan nilai 1, 2 atau 3.\n");
                break;
        }

    } while (pilihan != 3);

    return 0;
}
