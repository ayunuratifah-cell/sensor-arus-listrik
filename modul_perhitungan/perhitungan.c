
#include <stddef.h>
#include <string.h>

#include "perhitungan.h"

/* Nama Modul : Perhitungan Sensor
   Kontributor: [Nama anggota]
   Deskripsi  : Menghitung arus aktual, persentase beban,
              status operasi, dan kelebihan arus.*/

//Fungsi hitung data
void hitungDataSensor(Sensor *sensor) {

    // Memeriksa alamat data sensor
    if (sensor == NULL) {
        return;
    }

    // Memeriksa batas arus
    if (sensor->batasArus <= 0) {
        sensor->arusAktual = 0;
        sensor->persentaseBeban = 0;
        sensor->kelebihanArus = 0;
        sensor->status[0] = '\0';
        return;
    }

    // Menghitung arus aktual
    sensor->arusAktual =
        sensor->nilaiSensor * sensor->faktorKalibrasi;

    // Menghitung persentase beban
    sensor->persentaseBeban =
        (sensor->arusAktual / sensor->batasArus) * 100;

    // Menentukan status sensor
    if (sensor->persentaseBeban < 80) {

        strcpy(sensor->status, "NORMAL");
        sensor->kelebihanArus = 0;

    } else if (sensor->persentaseBeban <= 100) {

        strcpy(sensor->status, "WARNING");
        sensor->kelebihanArus = 0;

    } else {

        strcpy(sensor->status, "OVERLOAD");

        // Menghitung kelebihan arus
        sensor->kelebihanArus =
            sensor->arusAktual - sensor->batasArus;
    }
}
