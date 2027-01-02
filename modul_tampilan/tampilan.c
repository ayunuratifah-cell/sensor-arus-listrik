
#include <stdio.h>

#include "tampilan.h"

/* Nama Modul : Modul Tampilan
   Kontributor: Aisyah Ayu Nur Atiffah*/

// FUNGSI TAMPILAN JENIS SENSOR
void tampilJenisSensor(void) {
    printf("====================================================\n");
    printf("       SISTEM MONITORING SENSOR ARUS LISTRIK\n");
    printf("====================================================\n");

    printf("\nJenis Sensor\n");
    printf("Kode   Jenis Sensor                  Karakteristik\n");

    printf("1      Current Transformer (CT)      Keluaran rasio arus\n");
    printf("2      Hall Effect Sensor            Nilai arus langsung\n");
    printf("3      Rogowski Coil                 Pembacaan arus AC\n");
}

// FUNGSI TAMPILAN MENU
void tampilMenu(void) {
    printf("\n============================================\n");
    printf("                 MENU UTAMA\n");
    printf("============================================\n");
    printf("1. Input Data\n");
    printf("2. Cetak Data\n");
    printf("3. Keluar Program\n");
    printf("--------------------------------------------\n");
}
