#ifndef BANKA_H
#define BANKA_H

// maksimum müşteri sayısı
#define MAX_MUSTERI 100

// global değişkenler 
extern char musteri_adi[MAX_MUSTERI][50];
extern char sifre[MAX_MUSTERI][20];
extern double bakiye[MAX_MUSTERI];
extern int musteri_id[MAX_MUSTERI];
extern int toplam_musteri;

// foonksiyonlar
void verileriYukle();
void verileriKaydet();

void musteriEkle();
void musteriSil();
void musteriListele();
void paraYatir();
void paraCek();

#endif
