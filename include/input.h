
#ifndef INPUT_H
#define INPUT_H

#include "sensor.h"

// Fungsi pembacaan input
void bacaTeks(char teks[], int ukuran);
void bacaInteger(int *angka);
void bacaDesimal(float *angka);

// Fungsi validasi data
int dataValid(
    const char nama[],
    int jenis,
    float nilai,
    float faktor,
    float batas
);

// Fungsi input data sensor
int inputData(
    Sensor data[], //akses melalui alamat array
    int *jumlahTersimpan, //passing by address
    int targetN //passing by value
);

#endif
