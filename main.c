
#include <stdio.h> 
#include <string.h>
#include <stdlib.h>

#define MAX_SENSOR 20

typedef struct {
    char kodeSensor[10];
    char namaJalur[50];
    int jenisSensor;

    float nilaiSensor;
    float faktorKalibrasi;
    float batasArus;

    float arusAktual;
    float persentaseBeban;
    float kelebihanArus;

    char status[15];
} Sensor; 

Sensor dataSensor[MAX_SENSOR];

int targetN;
int jumlahTersimpan = 0;

int main(void) {
    printf("============================================\n");
    printf("MONITORING SENSOR ARUS LISTRIK INDUSTRI\n");
    printf("============================================\n");
 printf("hello wordl");
	printf("\nJENIS SENSOR\n");
    printf("1. Current Transformer (CT)\n");
    printf("2. Hall Effect Sensor\n");
    printf("3. Rogowski Coil\n");

do {
    printf("\nMasukkan jumlah sensor (1-20): ");
    scanf("%d", &targetN);

    if (targetN < 1 || targetN > MAX_SENSOR) {
        printf("Jumlah sensor tidak valid! Masukkan jumlah sensor antara 1 sampai 20\n");
    }
} while (targetN < 1 || targetN > MAX_SENSOR);
    return 0;
} 
