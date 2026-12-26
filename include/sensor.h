

#ifndef SENSOR_H
#define SENSOR_H

#define MAX_SENSOR 20
#define PJG_NAMA 50

// Struktur data
typedef struct {
    char kodeSensor[10];
    char namaJalur[PJG_NAMA];
    int jenisSensor;

    float nilaiSensor;
    float faktorKalibrasi;
    float batasArus;

    float arusAktual;
    float persentaseBeban;
    float kelebihanArus;

    char status[15];
} Sensor;

#endif
