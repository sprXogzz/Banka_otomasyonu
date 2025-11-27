#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "banka.h"

// harf kontrolü
int sadeceHarfMi(const char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (!isalpha(str[i])) {
            return 0; // harf değil
        }
    }
    return 1; // sadece harf
}

//  müşteri ekleme 
void musteriEkle() {
    if (toplam_musteri >= MAX_MUSTERI) {
        printf("Maksimum müşteri sayısına ulaşıldı!\n");
        return;
    }

    // müşteri adı
    do {
        printf("Musteri adi (yalnizca harf): ");
        scanf("%s", musteri_adi[toplam_musteri]);
        if (!sadeceHarfMi(musteri_adi[toplam_musteri])) {
            printf("Hata: Sadece harf kullanabilirsiniz!\n");
        }
    } while (!sadeceHarfMi(musteri_adi[toplam_musteri]));

    // şifre
    do {
        printf("Sifre (min 6 karakter): ");
        scanf("%s", sifre[toplam_musteri]);
        if (strlen(sifre[toplam_musteri]) < 6) {
            printf("Hata: Sifre en az 6 karakter olmalidir!\n");
        }
    } while (strlen(sifre[toplam_musteri]) < 6);

    // ilk bakiye ve id atama
    bakiye[toplam_musteri] = 0;
    musteri_id[toplam_musteri] = (toplam_musteri == 0) ? 1 : musteri_id[toplam_musteri - 1] + 1;

    printf("Musteri oluşturuldu! ID: %03d\n", musteri_id[toplam_musteri]);

    toplam_musteri++;

    verileriKaydet(); 
}

// main dosyası
int main() {
    verileriYukle(); 

    int secim;

    while (1) {
        printf("\n====== BANKA SISTEMI ======\n");
        printf("1) Musteri Ekle\n");
        printf("2) Musteri Sil\n");
        printf("3) Musteri Listele\n");
        printf("4) Para Yatir\n");
        printf("5) Para Cek\n");
        printf("6) Cikis\n");
        printf("Secim: ");
        if (scanf("%d", &secim) != 1) {
            while(getchar() != '\n'); // hatalı girişi temizliyor
            printf("Hatalı giriş! Sadece sayi giriniz.\n");
            continue;
        }

        switch (secim) {
            case 1: musteriEkle(); break;
            case 2: musteriSil(); break;
            case 3: musteriListele(); break;
            case 4: paraYatir(); break;
            case 5: paraCek(); break;
            case 6:
                printf("Veriler kaydediliyor...\n");
                verileriKaydet();
                printf("Cikis yapildi.\n");
                return 0;
            default:
                printf("Geçersiz secim! Tekrar deneyin.\n");
        }
    }
}
