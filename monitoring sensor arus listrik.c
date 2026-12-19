//lIBRARY//
#include <stdio.h> 
#include <string.h>
#include <stdlib.h>

//DEFINE//
#define MAX_SENSOR 20
#define PJG_NAMA 50

//DEKLARASI STRUCT//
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

//VARIABEL GLOBAL//
Sensor dataSensor[MAX_SENSOR];
int targetN;
int jumlahTersimpan = 0;

//FUNGSI//
void bacaTeks(char teks[], int ukuran);
void bacaInteger(int *angka);
void bacaDesimal(float *angka);
int  dataValid(char nama[], int jenis, float nilai, float faktor, float batas);


void tampilJenisSensor(void);
void tampilMenu(void);
void inputData(void);
void cetakData(void);

//FUNGSI BACA TEKS//
void bacaTeks(char teks[], int ukuran){ 
	if (fgets(teks, ukuran, stdin)!= NULL){
		int panjang = strlen(teks);
		if (panjang > 0 && teks[panjang - 1] == '\n'){
			teks[panjang - 1 ] = "\0";
		}
	} else{
		teks[0] = "\0";
	}
}
//FUNGSI BACA INT//
void bacaInteger(int *angka) {
    char input[100];
    char sisa;

    if (fgets(input, sizeof(input), stdin) == NULL ||
        sscanf(input, " %d %c", angka, &sisa) != 1) {
        *angka = 0;
    }
} 
//FUNGSI BACA DESIMAL//
void bacaDesimal(float *angka) {
    char input[100];
    char sisa;

    if (fgets(input, sizeof(input), stdin) == NULL ||
        sscanf(input, " %f %c", angka, &sisa) != 1) {
        *angka = 0;
    }
}
//FUNGSI VALIDASI//
int dataValid(char nama[], int jenis, float nilai, float faktor, float batas) {
    if (nama[0] == '\0') {
        return 0;              
    }
    if (jenis < 1 || jenis > 3) {
        return 0;               
    }
    if (nilai <= 0 || faktor <= 0 || batas <= 0) {
        return 0;               
    }
    return 1;
}

//FUNGSI TAMPILAN JENIS SENSOR//
void tampilJenisSensor(void) {
    printf("============================================\n");
    printf("SISTEM MONITORING SENSOR ARUS LISTRIK INDUSTRI\n");
    printf("============================================\n");
    
    printf("\nJenis Kelistrikan\n");
	printf("\nKode       Jenis Sensor                                    Karakteristik\n");
    printf("1          Current Transformer (CT)                        Menghasilkan keluaran rasio arus \n");
    printf("2          Hall Effect Sensor                              Menghasilkan nilai arus langsung \n");
    printf("3          Rogowski Coil                                   Menghasilkan pembacaan arus AC \n");
}

//FUNGSI TAMPILAN MENU//
void tampilMenu(void){
    printf("Menu\n");
    printf("1. Input Data\n");
    printf("2. Cetak Data\n");
    printf("3. Keluar Program\n");
}

//FUNGSI INPUT DATA//
void inputData(void) {
    char kode[10];
    char nama[PJG_NAMA];

    int jenis;
    int valid;
    int ch;

    float nilai;
    float faktor;
    float batas;

    // Cek apakah jumlah sensor sudah mencapai target
    if (jumlahTersimpan >= targetN) {
        printf("\nJumlah sensor sudah terpenuhi!\n");
        return;
    }

    // Membersihkan sisa Enter dari input menu
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }

    // Membuat kode sensor otomatis
    sprintf(kode, "C%02d", jumlahTersimpan + 1);

    printf("\nMasukkan data sensor:\n");

    do {
        jenis = 0;
        nilai = 0;
        faktor = 0;
        batas = 0;
        nama[0] = '\0';

        printf("\nKode Sensor      : %s\n", kode);

        printf("Nama Jalur       : ");
        bacaTeks(nama, PJG_NAMA);

        printf("Jenis Sensor (1-3): ");
        bacaInteger(&jenis);

        printf("Nilai Sensor     : ");
        bacaDesimal(&nilai);

        printf("Faktor Kalibrasi : ");
        bacaDesimal(&faktor);

        printf("Batas Arus (A)   : ");
        bacaDesimal(&batas);

       valid = dataValid(nama, jenis, nilai, faktor, batas);

        if (!valid) {
            printf("\nData Sensor tidak Valid!\n");
            printf("Ulangi pengisian data.\n");
        }

    } while (!valid);

    strcpy(dataSensor[jumlahTersimpan].kodeSensor, kode);
    strcpy(dataSensor[jumlahTersimpan].namaJalur, nama);
    dataSensor[jumlahTersimpan].jenisSensor     = jenis;
    dataSensor[jumlahTersimpan].nilaiSensor     = nilai;
    dataSensor[jumlahTersimpan].faktorKalibrasi = faktor;
    dataSensor[jumlahTersimpan].batasArus       = batas;

    jumlahTersimpan++;

    printf("\nData sensor berhasil disimpan!\n");
}

//FUNGSI CETAK DATA//
void cetakData(void) {
int i;

    if (jumlahTersimpan == 0) {
        printf("\nBelum ada data sensor.\n");
        return;
}
 printf("\nKode  Nama Jalur            Jenis  Nilai    Faktor   Batas(A)\n");
    for (i = 0; i < jumlahTersimpan; i++) {
        printf("%-5s %-20s %-6d %-8.2f %-8.2f %-8.2f\n",
               dataSensor[i].kodeSensor,
               dataSensor[i].namaJalur,
               dataSensor[i].jenisSensor,
               dataSensor[i].nilaiSensor,
               dataSensor[i].faktorKalibrasi,
               dataSensor[i].batasArus);
    }
}
//MAIN PROGRAM//
int main(void) {
    int pilihan;

    //tampilJenisSensor();

    do {
        printf("\nJumlah sensor (1-%d): ", MAX_SENSOR);
        bacaInteger(&targetN);
        if (targetN < 1 || targetN > MAX_SENSOR) {
            printf("Jumlah tidak valid!\n");
        }
    } while (targetN < 1 || targetN > MAX_SENSOR);

	tampilJenisSensor();
	printf("\nMasukkan data sensor:\n");
    do {
        tampilMenu();
        bacaInteger(&pilihan);
	int pilihan = 0;
    int ok;

    do {
        printf("Pilihan : ");
        if (pilihan == 1) {
            inputData();
        } else if (pilihan == 2) {
            cetakData();
        } else if (pilihan == 3) {
            printf("\nTERIMA KASIHHH, program selesai YA.\n");
        } else {
            printf("\nPilihan tidak ada! COBA LAGI!\n");
        }
    } while (pilihan != 3);

    return 0;
}
