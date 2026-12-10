#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "telemetry.h"

int main() {

    srand(time(NULL));
    float sicaklik;
    int sarj;
    char kapi_durumu;
    int fren_pedali;

    printf("--- ELEKTROMOBIL GUVENLIK KONTROLU ---\n");

    printf("Batarya Sicakligi (C): ");
    if (scanf("%f", &sicaklik) != 1) {
    printf("Hatali sicaklik girisi!\n");
    return 1;
}

    printf("Sarj Yuzdesi (0-100): ");
    if (scanf("%d", &sarj) != 1) {
    printf("Hatali sarj girisi!\n");
    return 1;
}

    printf("Kapi Durumu (A/K): ");
    if (scanf(" %c", &kapi_durumu) != 1) {
    printf("Hatali kapi girisi!\n");
    return 1;
}

    printf("Fren Pedali (1: Basili, 0: Basili Degil): ");
    if (scanf("%d", &fren_pedali) != 1) {
    printf("Hatali fren girisi!\n");
    return 1;
}

    if (sicaklik < -100 || sicaklik > 200) {
    printf("Hatali sicaklik sensor verisi!\n");
    return 1;
}

if (sarj < 0 || sarj > 100) {
    printf("Hatali sensor verisi!\n");
    return 1;
}

if (sicaklik > 60) {
    printf("KRITIK HATA: Motor Asiri Isindi! Surus Engellendi.\n");
    return 1;
}
else if (sarj < 10) {
    printf("UYARI: Batarya Kritik Seviyede! Surus Baslatilamaz.\n");
    return 1;
}
else if (kapi_durumu == 'A' || kapi_durumu == 'a') {
    printf("HATA: Kapilar Acik! Lutfen Kapatiniz.\n");
    return 1;
}
else if (fren_pedali == 0) {
    printf("BILGI: Guvenlik icin frene basarak tekrar deneyin.\n");
    return 1;
}
else if (kapi_durumu != 'K' && kapi_durumu != 'k') {
    printf("Gecersiz kapi durumu!\n");
    return 1;
}
else if (fren_pedali != 1) {
    printf("Gecersiz fren pedali bilgisi!\n");
    return 1;
}
else {
    printf("\nBASARILI: SISTEM HAZIR. MOTOR BASLATILIYOR...\n");
}

sistemi_kur(sicaklik, sarj);

int secim;

    // Ana menu

    do {
        printf("\n--- ELEKTROMOBIL TELEMETRI SISTEMI ---\n");
        printf("1. Gaza Bas\n");
        printf("2. Frene Bas\n");
        printf("3. Rejeneratif Frenleme\n");
        printf("4. Telemetri ve Istatistikleri Goruntule\n");
        printf("5. Sistemi Kapat\n");
        printf("Seciminiz: ");

        if (scanf("%d", &secim) != 1) {
        printf("Hatali giris! Lutfen sayi giriniz.\n");

        while (getchar() != '\n');

        secim = 0;
        }

        switch (secim) {

            case 1:
                gaza_bas();
                break;

            case 2:
                frene_bas();
                break;

            case 3:
                rejen_fren();
                break;

            case 4:
                telemetri_ve_istatistik_yazdir();
                break;

            case 5:
                telemetri_ve_istatistik_yazdir();
                sistemi_kapat();
                break;

            default:
                printf("Gecersiz secim!\n");
        }

    } while (secim != 5);

    return 0;
}