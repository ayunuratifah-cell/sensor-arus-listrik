#ifndef LAPORAN_H
#define LAPORAN_H

#include "sensor.h"
#include "rekap.h"

// Fungsi
void cetakLaporan(
    const Sensor data[],
    int jumlah,
    const Rekapitulasi *rekap
);

#endif