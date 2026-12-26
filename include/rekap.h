#ifndef REKAP_H
#define REKAP_H

#include "sensor.h"

// Struktur hasil rekapitulasi
typedef struct {
    float rataRataArus;
    float totalKelebihanArus;

    int jumlahNormal;
    int jumlahWarning;
    int jumlahOverload;

    int indeksArusTertinggi;
} Rekapitulasi;

// Fungsi
void hitungRekapitulasi(
    const Sensor data[],
    int jumlah,
    Rekapitulasi *rekap
);

#endif