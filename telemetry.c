
#include <stdio.h>
#include <stdlib.h>
#include "telemetry.h"

// Aracın anlık durum bilgileri
static float hiz = 0.0f;
static int batarya = 0;
static float motor_sicakligi = 0.0f;
static float batarya_sicakligi = 0.0f;

// Ortam sıcaklığı
static const float ortam_sicakligi = 20.0f;

// İşlem geçmişi dizileri
static float hizlanma_kayitlari[MAX_KAYIT];
static float yavaslama_kayitlari[MAX_KAYIT];
static float rejen_kayitlari[MAX_KAYIT];

// Dizilerin doluluk sayaçları
static int hizlanma_sayisi = 0;
static int yavaslama_sayisi = 0;
static int rejen_sayisi = 0;


// Aracın başlangıç ayarlarını yapan fonksiyon
void sistemi_kur(float baslangic_sicaklik, int baslangic_sarj)
{
    hiz = 0.0f;

    batarya = baslangic_sarj;

    motor_sicakligi = baslangic_sicaklik;

    batarya_sicakligi = baslangic_sicaklik;

    // İşlem sayaçlarını sıfırla
    hizlanma_sayisi = 0;
    yavaslama_sayisi = 0;
    rejen_sayisi = 0;

    printf("\n[BILGI] Telemetri sistemi baslatildi.\n");
}


// Gaza basma fonksiyonu
void gaza_bas()
{
    float artis;

    // Batarya kontrolu
    if (batarya <= 1)
    {
        batarya = 0;
        printf("[UYARI] Batarya Tukendi! Arac hareket ettirilemez.\n");
        return;
    }

    // Rastgele hizlanma miktari (2.0 - 10.0)
    artis = (rand() % 81 + 20) / 10.0f;

    // Maksimum hiz kontrolu
    if (hiz + artis > 70.0f)
    {
        artis = 70.0f - hiz;
    }

    hiz += artis;

    // Batarya tuketimi
    batarya -= 2;

    if (batarya < 0)
    {
        batarya = 0;
    }

    // Sicaklik artislari
    motor_sicakligi += 5.0f;
    batarya_sicakligi += 2.0f;

    // Hizlanma verisini diziye kaydet
    if (hizlanma_sayisi < MAX_KAYIT)
    {
        hizlanma_kayitlari[hizlanma_sayisi] = artis;
        hizlanma_sayisi++;
    }

    printf("[BILGI] Gaza basildi. Arac %.1f km/s hizlandi. Motor: %.1f C, Batarya: %.1f C\n",
       artis, motor_sicakligi, batarya_sicakligi);

    // Kritik sicaklik kontrolu
    if (motor_sicakligi > 90.0f || batarya_sicakligi > 70.0f)
    {
        printf("KRITIK HATA: Asiri Isinma! Sistem kapatiliyor.\n");
        exit(EXIT_FAILURE);
    }
}


// Frene basma fonksiyonu
void frene_bas()
{
    float azalis;

    // Arac duruyor mu kontrol et
    if (hiz <= 0.0f)
    {
        printf("[UYARI] Arac zaten duruyor!\n");
        return;
    }

    // Rastgele yavaslama miktari (5.0 - 15.0)
    azalis = (rand() % 101 + 50) / 10.0f;

    // Hiz negatif olamaz
    if (azalis > hiz)
    {
        azalis = hiz;
    }

    hiz -= azalis;

    // Sicaklik azalmalari
    motor_sicakligi -= 3.0f;
    batarya_sicakligi -= 1.0f;

    // Ortam sicakliginin altina dusmesini engelle
    if (motor_sicakligi < ortam_sicakligi)
    {
        motor_sicakligi = ortam_sicakligi;
    }

    if (batarya_sicakligi < ortam_sicakligi)
    {
        batarya_sicakligi = ortam_sicakligi;
    }

    // Yavaslama verisini diziye kaydet
    if (yavaslama_sayisi < MAX_KAYIT)
    {
        yavaslama_kayitlari[yavaslama_sayisi] = azalis;
        yavaslama_sayisi++;
    }

    printf("[BILGI] Frene basildi. Arac %.1f km/s yavasladi. Motor: %.1f C, Batarya: %.1f C\n",
       azalis, motor_sicakligi, batarya_sicakligi);
}


 // Rejeneratif frenleme fonksiyonu
void rejen_fren()
{
    float azalis;

    // Arac duruyor mu kontrol et
    if (hiz <= 0.0f)
    {
        printf("[UYARI] Arac zaten duruyor!\n");
        return;
    }

    // Rastgele yavaslama miktari (2.0 - 10.0)
    azalis = (rand() % 81 + 20) / 10.0f;

    // Hiz negatif olamaz
    if (azalis > hiz)
    {
        azalis = hiz;
    }

    hiz -= azalis;

    // Batarya sarjini %1 artir
    if (batarya < 100)
    {
        batarya += 1;
    }

    // Sicaklik degisimleri
    motor_sicakligi -= 2.0f;
    batarya_sicakligi += 1.0f;

    if (motor_sicakligi < ortam_sicakligi)
{
    motor_sicakligi = ortam_sicakligi;
}

if (batarya_sicakligi < ortam_sicakligi)
{
    batarya_sicakligi = ortam_sicakligi;
}

    // Rejeneratif frenleme verisini kaydet
    if (rejen_sayisi < MAX_KAYIT)
    {
        rejen_kayitlari[rejen_sayisi] = azalis;
        rejen_sayisi++;
    }

    printf("[BILGI] Rejeneratif fren devrede. Arac %.1f km/s yavasladi. Batarya sarj oluyor.\n", azalis);

    if (motor_sicakligi > 90.0f || batarya_sicakligi > 70.0f)
{
    printf("KRITIK HATA: Asiri Isinma! Sistem kapatiliyor.\n");
    exit(EXIT_FAILURE);
}
}


// Telemetri ve istatistikleri yazdirma fonksiyonu
void telemetri_ve_istatistik_yazdir()
{
    int i;

    float toplam_hizlanma = 0;
    float toplam_yavaslama = 0;
    float toplam_rejen = 0;

    printf("\n--- ARAC TELEMETRI BILGILERI ---\n");

    // Guncel arac bilgileri
    printf("Arac Hizi: %.1f km/s\n", hiz);
    printf("Batarya Seviyesi: %d %%\n", batarya);
    printf("Motor Sicakligi: %.1f C\n", motor_sicakligi);
    printf("Batarya Sicakligi: %.1f C\n", batarya_sicakligi);

    // Hizlanma verilerinin toplami
    for (i = 0; i < hizlanma_sayisi; i++)
    {
        toplam_hizlanma += hizlanma_kayitlari[i];
    }

    // Yavaslama verilerinin toplami
    for (i = 0; i < yavaslama_sayisi; i++)
    {
        toplam_yavaslama += yavaslama_kayitlari[i];
    }

    // Rejeneratif frenleme verilerinin toplami
    for (i = 0; i < rejen_sayisi; i++)
    {
        toplam_rejen += rejen_kayitlari[i];
    }

    printf("\n--- ISTATISTIKLER ---\n");

    printf("Toplam Hizlanma Sayisi: %d\n", hizlanma_sayisi);
    printf("Toplam Yavaslama Sayisi: %d\n", yavaslama_sayisi);
    printf("Toplam Rejeneratif Frenleme Sayisi: %d\n", rejen_sayisi);

    // Ortalamalari hesapla
    if (hizlanma_sayisi > 0)
        printf("Ortalama Hizlanma: %.2f\n", toplam_hizlanma / hizlanma_sayisi);
    else
        printf("Hizlanma kaydi bulunmuyor.\n");

    if (yavaslama_sayisi > 0)
        printf("Ortalama Yavaslama: %.2f\n", toplam_yavaslama / yavaslama_sayisi);
    else
        printf("Yavaslama kaydi bulunmuyor.\n");

    if (rejen_sayisi > 0)
        printf("Ortalama Rejeneratif Frenleme: %.2f\n", toplam_rejen / rejen_sayisi);
    else
        printf("Rejeneratif frenleme kaydi bulunmuyor.\n");
}


 // Sistemi kapatma fonksiyonu
void sistemi_kapat()
{
    hiz = 0.0f;

    printf("\n[SISTEM] Elektromobil telemetri sistemi kapatiliyor.\n");
    printf("[BILGI] Arac durduruldu.\n");
    printf("[BILGI] Sistem guvenli sekilde kapatildi.\n");
}
