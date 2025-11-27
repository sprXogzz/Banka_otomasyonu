#include <stdio.h>
#include <string.h>
#include "banka.h"

char musteri_adi[MAX_MUSTERI][50];
char sifre[MAX_MUSTERI][20];
double bakiye[MAX_MUSTERI];
int musteri_id[MAX_MUSTERI];
int toplam_musteri = 0;


// dosya kaydetme
void verileriKaydet() {
    FILE *fp = fopen("musteri.db", "wb");
    if (!fp) {
        printf("Dosya olusturulamadi!\n");
        return;
    }

    fwrite(&toplam_musteri, sizeof(int), 1, fp);
    fwrite(musteri_id, sizeof(int), toplam_musteri, fp);
    fwrite(musteri_adi, sizeof(char[50]), toplam_musteri, fp);
    fwrite(sifre, sizeof(char[20]), toplam_musteri, fp);
    fwrite(bakiye, sizeof(double), toplam_musteri, fp);

    fclose(fp);
}

// dosya yükleme
void verileriYukle() {
    FILE *fp = fopen("musteri.db", "rb");
    if (!fp) return; // dosya var yok bakıyor yoksa atlıyor

    fread(&toplam_musteri, sizeof(int), 1, fp);
    fread(musteri_id, sizeof(int), toplam_musteri, fp);
    fread(musteri_adi, sizeof(char[50]), toplam_musteri, fp);
    fread(sifre, sizeof(char[20]), toplam_musteri, fp);
    fread(bakiye, sizeof(double), toplam_musteri, fp);

    fclose(fp);
}

// para yatırma
void paraYatir() {
    int id;
    double miktar;
    printf("\nMusteri ID: ");
    scanf("%d", &id);

    int index = -1;
    for (int i = 0; i < toplam_musteri; i++)
        if (musteri_id[i] == id)
            index = i;

    if (index == -1) {
        printf("Musteri bulunamadi!\n");
        return;
    }

    printf("Yatirilacak miktar: ");
    scanf("%lf", &miktar);

    bakiye[index] += miktar;
    printf("Yeni bakiye: %.2f TL\n", bakiye[index]);

    verileriKaydet(); 
}

//para çekme
void paraCek() {
    int id;
    double miktar;
    printf("\nMusteri ID: ");
    scanf("%d", &id);

    int index = -1;
    for (int i = 0; i < toplam_musteri; i++)
        if (musteri_id[i] == id)
            index = i;

    if (index == -1) {
        printf("Musteri bulunamadi!\n");
        return;
    }

    printf("Cekilecek miktar: ");
    scanf("%lf", &miktar);

    if (bakiye[index] < miktar) {
        printf("Yetersiz bakiye!\n");
        return;
    }

    bakiye[index] -= miktar;
    printf("Yeni bakiye: %.2f TL\n", bakiye[index]);

    verileriKaydet();
}

//müşteri listeleme
void musteriListele() {
    printf("\n--- Musteriler ---\n");
    for (int i = 0; i < toplam_musteri; i++) {
        printf("ID: %03d | Ad: %-10s | Bakiye: %.2f TL\n",
               musteri_id[i], musteri_adi[i], bakiye[i]);
    }
}

// müşteri silme
void musteriSil() {
    int id;
    printf("Silinecek Musteri ID: ");
    scanf("%d", &id);

    int index = -1;
    for (int i = 0; i < toplam_musteri; i++)
        if (musteri_id[i] == id) {
            index = i;
            break;
        }

    if (index == -1) {
        printf("Musteri bulunamadi!\n");
        return;
    }

    char onay;
    printf("Musteri '%s' silinecek. Emin misiniz? (E/H): ", musteri_adi[index]);
    scanf(" %c", &onay);

    if (onay == 'H' || onay == 'h') {
        printf("Silme islemi iptal edildi.\n");
        return;
    }

    for (int i = index; i < toplam_musteri - 1; i++) {
        strcpy(musteri_adi[i], musteri_adi[i + 1]);
        strcpy(sifre[i], sifre[i + 1]);
        bakiye[i] = bakiye[i + 1];
        musteri_id[i] = musteri_id[i + 1];
    }

    toplam_musteri--;
    printf("Musteri basariyla silindi.\n");

    verileriKaydet();
}
