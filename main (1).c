#include <stdio.h>
#include <string.h>
#define MAX_KAYIT  1000

// Dosyadaki her bir satırın bilgilerini bir arada tutan struct
typedef struct {
    char ay[20];
    int gun;
    double uploadMB;
    double downloadMB;
} Kayit;

// Dosyayı açıp içindeki verileri kayitlar dizisine aktaran fonksiyon
int dosyaOku(const char dosyaAdi[], Kayit kayitlar[]) {
    FILE *dosya = fopen(dosyaAdi, "r");

    // Dosya bulunmazssa veya açılmazsa hata mesajı verip -1 döndürüyoruz
    if (dosya == NULL) {
        printf("%s dosyasi acilamadi!\n", dosyaAdi);
        return -1;
    }
    int kayitSayisi=0;

    // Dizi sınırı aşılmadığı ve satırdaki 4 veri de okunduğu sürece devam eder
    while (kayitSayisi < MAX_KAYIT && fscanf(dosya, "%s %d %lf %lf",
        kayitlar[kayitSayisi].ay,
        &kayitlar[kayitSayisi].gun,
        &kayitlar[kayitSayisi].uploadMB,
        &kayitlar[kayitSayisi].downloadMB) == 4) {
        kayitSayisi++;   // Bir sonraki kayıt için sayacı artırır
    }
    fclose(dosya);      // İşimiz bitince dosyayı kapatıyoruz
    return kayitSayisi; // Toplam okunan satır sayısını geri döndürür
}
void kayitEkle (const char *istenenAy,   // Kullanıcının istediği ay bilgisini alır.
    const char *okunanAy,               // Dosyadan okunan ay bilgisini alır.
    double yukleme, double indirme,    // Yükleme ve indirme miktarlarını alır.
    double *TopyuklemeMB, double *TopindirmeMB, // Toplam yükleme ve indirme miktarlarının adreslerini alır.
    int *EslesenKayit) {                       // Eşleşen kayıt sayısının adresini alır.
    if (strcmp (okunanAy, istenenAy) == 0) {  /* Dosyadan okunan ay ile kullanıcının istediği ayın aynı
                                               olup olmadığını kontrol eder.*/
        *TopyuklemeMB= *TopyuklemeMB +yukleme;  // Toplam yükleme miktarına yeni yükleme miktarını ekler.
        *TopindirmeMB= *TopindirmeMB +indirme; // Toplam indirme miktarına yeni indirme miktarını ekler.
        *EslesenKayit= *EslesenKayit+1;       // Eşleşen kayıt sayısını 1 artırır.
    }
}
void faturahesapla (const double *topindirmeMB,double *kotaAsimMB, double *ucret) { /*Kota aşımını ve ücretini
                                                                                   hesaplayan fonksiyondur.*/
    const double kotaMB = 6.0 * 1024.0; // 6 GB olan internet kotasını MB cinsine çevirir.
    *kotaAsimMB= *topindirmeMB- kotaMB;// Toplam indirme miktarından kota miktarını çıkarır.
    if (*kotaAsimMB < 0.0) {          // Kota aşım miktarının sıfırdan küçük olup olmadığını kontrol eder.
        *kotaAsimMB= 0.0;            // Kota aşımı negatifse sıfıra eşitler.
    }
    *ucret=(*kotaAsimMB) * 0.011719; // Kota aşım miktarını MB başına ücretle çarparak toplam ücreti hesaplar.
}

int main() {
    Kayit kayitlar[MAX_KAYIT];
    int kayitSayisi = dosyaOku("adsl.txt", kayitlar);

    // Dosya açılmadıysa (-1 döndüyse) programı sonlandırır
    if (kayitSayisi==-1) {
        return 1;
    }
    FILE *fatura;        // ADSL ve fatura dosyaları için dosya pointerları tanımlar
    FILE *pFatura;     // ADSL ve fatura dosyalarının adreslerini tutacak pointerları tanımlar.
    char ay[20]; // Kullanıcının girdiği ayı ve dosyadan okunan ayı tutan karakter dizilerini tanımlar
    double topyuklemeMB=0.0, topindirmeMB=0.0, kotaAsimMB=0.0, ucret=0.0; /* Toplam yükleme, indirme, kota aşımı ve
                                                                          ücret değişkenlerini sıfırdan başlatır.*/
    int EslesenKayit=0;  // Eşleşen kayıt sayısını sıfırdan başlatır.
    char *pAy=ay;

    printf ("Faturasini istediginiz ayi giriniz:");  // Kullanıcıdan faturasını istediği ayı girmesini ister.
    if (scanf ("%19s", pAy)!=1) {                   /* Kullanıcıdan ay bilgisini alır ve girişin
                                                            başarılı olup olmadığını kontrol eder.*/
        printf ("Gecersiz bilgi girisi!\n");    // Geçersiz giriş yapılırsa hata mesajı yazdırır.
        return 1;                                    // Programı hatayla sonlandırır.
    }
        if (strcmp(pAy, "Ocak") != 0 &&      // Girilen ay Ocak değilse kontrol eder.
    strcmp(pAy, "Subat") != 0 &&            // Girilen ay Şubat değilse kontrol eder.
    strcmp(pAy, "Mart") != 0 &&            // Girilen ay Mart değilse kontrol eder.
    strcmp(pAy, "Nisan") != 0 &&          // Girilen ay Nisan değilse kontrol eder.
    strcmp(pAy, "Mayis") != 0 &&         // Girilen ay Mayıs değilse kontrol eder.
    strcmp(pAy, "Haziran") != 0 &&      // Girilen ay Haziran değilse kontrol eder.
    strcmp(pAy, "Temmuz") != 0 &&      // Girilen ay Temmuz değilse kontrol eder.
    strcmp(pAy, "Agustos") != 0 &&    // Girilen ay Ağustos değilse kontrol eder.
    strcmp(pAy, "Eylul") != 0 &&     // Girilen ay Eylül değilse kontrol eder.
    strcmp(pAy, "Ekim") != 0 &&     // Girilen ay Ekim değilse kontrol eder.
    strcmp(pAy, "Kasim") != 0 &&   // Girilen ay Kasım değilse kontrol eder.
    strcmp(pAy, "Aralik") != 0) {
            // Girilen ay Aralık değilse kontrol eder.
            printf("Gecersiz ay girdiniz!\n");  // Girilen ay geçerli değilse hata mesajı yazdırır.
            return 1;                                // Programı hatayla sonlandırır.
    }
     for (int i = 0; i < kayitSayisi; i++) { /* Dizi üzerindeki kayıtları dolaşarak seçilen aya ait olanları
                                                   kayitEkle fonksiyonuna gönderir. */
        kayitEkle(pAy, kayitlar[i].ay, kayitlar[i].uploadMB, kayitlar[i].downloadMB,
                  &topyuklemeMB, &topindirmeMB, &EslesenKayit);
    }
    faturahesapla(&topindirmeMB, &kotaAsimMB, &ucret); /* Toplam indirme miktarını kullanarak kota aşımını
                                                          ve ücretini hesaplar.*/
    fatura = fopen("fatura.txt", "w");// fatura.txt dosyasını yazma modunda açar, dosya yoksa oluşturur
    pFatura = fatura;                              // fatura pointerındaki dosya adresini pFatura pointerına aktarır.
    if (pFatura == NULL) {                        // Fatura dosyasının başarıyla açılıp açılmadığını kontrol eder.
        printf("fatura.txt dosyasi olusturulamadi!\n");  //Dosya oluşturulamazsa hata mesajı yazdırır.
        return 1;                                             // Programı hatayla sonlandırır.
    }
    fprintf (pFatura,"%s 2012\n", pAy);                    // Fatura dosyasına seçilen ayı ve 2012 yılını yazar.
    fprintf (pFatura,"Toplam yukleme(upload):\n");        // Fatura dosyasına toplam yükleme başlığını yazar.
    fprintf (pFatura,"%.2f GB\n", topyuklemeMB / 1024.0);/*Toplam yükleme miktarını MB'den GB'ye çevirerek
                                                               iki ondalık basamak ile yazar*/
   fprintf (pFatura,"Toplam indirme(download):\n");    // Fatura dosyasına toplam indirme başlığını yazar
    fprintf (pFatura,"%.2f GB\n", topindirmeMB / 1024.0); /*Toplam indirme miktarını MB'den GB'ye çevirerek
                                                                   iki ondalık basamak ile yazar.*/
    fprintf (pFatura,"Kota asim ucreti:\n");          // Fatura dosyasına kota aşım ücreti başlığını yazar.

    if (kotaAsimMB == 0.0) {                              //Kota aşımı olup olmadığını kontrol eder.
        fprintf (pFatura,"0 TL\n");                //Kota aşımı yoksa 0 TL yazar.
    }
    else {
        fprintf(pFatura, "%.2f TL\n", ucret); //Kota aşımı varsa hesaplanan ücreti iki ondalık basamak ile yazar.
    }

    fclose(pFatura);                             // Fatura dosyasını kapatır
    printf("%s ayinin 2012 faturasi olusturulmustur:\n", pAy); // Faturanın oluşturulduğunu bildirir
    return 0;
}