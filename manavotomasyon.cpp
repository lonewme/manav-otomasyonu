#include <cstdlib>
#include <cstring>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

const int maxUrun = 100;
const char dosyaAdi[] = "manav.dat";

struct Urun
{
    char ad[40];
    int tur;   
    double stok;    
    double fiyat;  
};

Urun urunler[maxUrun];
int adet = 0;

const int beyaz = 7, mavi = 9, yesil = 10, turkuaz = 11, kirmizi = 12, sari = 14; 
const int genislik = 56;

void Renk(int renk)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), renk);
}
//meyve,sebze,yesillik kategorilerini vurgulamak icin terminalden yaziya renk verme 
int TurRengi(int tur)
{
    if (tur == 1) return kirmizi;   
    if (tur == 2) return mavi;  
    return yesil;                  
}

void Mesaj(const char* yazi, int renk)
{
    Renk(renk);
    cout << "  " << yazi << endl;
    Renk(beyaz);
}

void Cizgi()
{
    cout << "  " << string(genislik, '-') << endl;
}

void Baslik(const char* yazi)
{
    system("cls");
    //  vscde bozuk satirlar icin cozum:
    SetConsoleMode(GetStdHandle(STD_OUTPUT_HANDLE),
                   ENABLE_PROCESSED_OUTPUT | ENABLE_WRAP_AT_EOL_OUTPUT);
    Renk(turkuaz);
    Cizgi();
    cout << "    " << yazi << endl;
    Cizgi();
    Renk(beyaz);
}

void Secenek(char tus, const char* yazi, int renk = beyaz)
{
    Renk(sari);
    cout << "     [" << tus << "]  ";
    Renk(renk);
    cout << yazi << endl;
    Renk(beyaz);
}


void MetinAl(const char* mesaj, char* metin, int uzunluk)
{
    do
    {
        cout << "  " << mesaj;
        cin.getline(metin, uzunluk);
        if (cin.eof()) exit(0);
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
        }
    } while (strlen(metin) == 0);
}

double SayiAl(const char* mesaj)
{
    char girilen[40];
    while (true)
    {
        MetinAl(mesaj, girilen, sizeof(girilen));

        bool dogru = true;
        int nokta = 0;
        for (int i = 0; girilen[i] != '\0'; i++)
        {
            if (girilen[i] == ',') girilen[i] = '.';

            if (girilen[i] == '.') nokta++;
            else if (girilen[i] < '0' || girilen[i] > '9') dogru = false;
        }

        if (dogru && nokta <= 1)
            return atof(girilen);

        Mesaj("Hatali giris yaptin!!", kirmizi);
    }
}

char SecimAl()
{
    char girilen[10];
    MetinAl("> Tuslayiniz: ", girilen, sizeof(girilen));
    return girilen[0];
}

void Bekle()
{
    cout << "\n  Devam etmek icin Enter tusuna basin.";
    cin.ignore(10000, '\n');
}

const char* TurAdi(int t)
{
    if (t == 1) return "Meyve";
    if (t == 2) return "Sebze";
    return "Yesillik";
}

void DosyaOku()
{
    ifstream oku(dosyaAdi, ios::binary);
    adet = 0;
    while (adet < maxUrun && oku.read((char*)&urunler[adet], sizeof(Urun)))
        adet++;
}

void Kaydet()
{
    ofstream yaz(dosyaAdi, ios::binary | ios::trunc);
    if (!yaz)
    {
        cout << "Dosya kaydedilemedi!!!!" << endl;
        return;
    }
    yaz.write((char*)urunler, adet * sizeof(Urun));
}

// buyuk-kucuk ve Turkce harfleri ayni hale getiriyor.
char Sade(unsigned char c)
{
    switch (c)
    {
        case 0x8D: case 0x98: return 'i';   // ı İ
        case 0x80: case 0x87: return 'c';   // Ç ç
        case 0xA6: case 0xA7: return 'g';   // Ğ ğ
        case 0x94: case 0x99: return 'o';   // ö Ö
        case 0x9E: case 0x9F: return 's';   // Ş ş
        case 0x81: case 0x9A: return 'u';   // ü Ü
    }
    return tolower(c);                      
}

int UrunAra(const char* ad)
{
    for (int i = 0; i < adet; i++)
    {
        int j = 0;
        while (ad[j] != '\0' && Sade(ad[j]) == Sade(urunler[i].ad[j]))
            j++;
        if (ad[j] == '\0' && urunler[i].ad[j] == '\0')
            return i;
    }
    return -1;
}

void UrunListele()
{
    if (adet == 0)
    {
        Mesaj("Kayitli urun henuz mevcut degil. Lutfen en az bir urun kaydedin!", kirmizi);
        return;
    }

    cout << fixed << setprecision(2);
    Renk(turkuaz);
    cout << "  " << left << setw(5) << "No" << setw(18) << "Urun" << setw(11) << "Tur"
         << right << setw(10) << "Stok (kg)" << setw(12) << "TL/kg" << endl;
    Renk(beyaz);
    Cizgi();

    for (int i = 0; i < adet; i++)
    {
        cout << "  " << left << setw(5) << i + 1
             << setw(18) << urunler[i].ad;
        Renk(TurRengi(urunler[i].tur));
        cout << setw(11) << TurAdi(urunler[i].tur);
        Renk(beyaz);
        if (urunler[i].stok < 5) Renk(sari);    
        cout << right << setw(10) << urunler[i].stok;
        Renk(beyaz);
        cout << setw(12) << urunler[i].fiyat << left << endl;
    }
    Cizgi();
}

int UrunSec()
{
    while (true)
    {
        double no = SayiAl("(geri donmek icin 0 giriniz!) \n Urun no: ");
        if (no == 0) return -1;
        if (no == (int)no && no <= adet) return (int)no - 1;
        Mesaj("Yanlis urun numarasi girdiniz!.", kirmizi);
    }
}

void UrunEkle()
{
    Baslik("URUN / STOK EKLE");
    Secenek('1', "Meyve", TurRengi(1));
    Secenek('2', "Sebze", TurRengi(2));
    Secenek('3', "Yesillik", TurRengi(3));
    Secenek('0', "Geri");
    cout << endl;
    char k = SecimAl();
    if (k < '1' || k > '3') return;

    char ad[40];
    MetinAl("Urun adi: ", ad, sizeof(ad));
    int i = UrunAra(ad);

    if (i == -1)    // listede yoksa yeni urun
    {
        if (adet == maxUrun)
        {
            Mesaj("Urun listesi dolu!", kirmizi);
            Bekle();
            return;
        }
        i = adet;
        strcpy(urunler[i].ad, ad);
        urunler[i].tur = k - '0';
        urunler[i].stok = 0;
        urunler[i].fiyat = SayiAl("Kg fiyati (TL): ");
        adet++;
    }
    else if (urunler[i].tur != k - '0')
    {
        Renk(sari);
        cout << "  Bu urun zaten " << TurAdi(urunler[i].tur) << " kategorisinde kayitli." << endl;
        Renk(beyaz);
        while (SayiAl("Geri donmek icin 0 tuslayin: ") != 0);
        return;
    }

    urunler[i].stok += SayiAl("Eklenecek miktar (kg): ");
    Kaydet();
    Renk(yesil);
    cout << fixed << setprecision(2)
         << "\n  " << urunler[i].ad << " toplam stok: " << urunler[i].stok << " kg" << endl;
    Renk(beyaz);
    Bekle();
}

void StokGoster()
{
    Baslik("STOK DURUMU");
    UrunListele();

    double toplam[4] = {0};
    double toplamPara = 0;
    for (int i = 0; i < adet; i++)
    {
        toplam[urunler[i].tur] += urunler[i].stok;
        toplamPara += urunler[i].stok * urunler[i].fiyat;
    }

    cout << fixed << setprecision(2) << endl;
    for (int k = 1; k <= 3; k++)
    {
        cout << "  Toplam ";
        Renk(TurRengi(k));
        cout << left << setw(10) << TurAdi(k);
        Renk(beyaz);
        cout << right << setw(10) << toplam[k] << " kg" << left << endl;
    }
    Renk(sari);
    cout << "\n  Stoktaki mallarin toplam satis degeri: " << toplamPara << " TL" << endl;
    Renk(beyaz);
}

void FiyatDegistir()
{
    Baslik("FIYAT GUNCELLE");
    UrunListele();
    if (adet == 0) return;
    int i = UrunSec();
    if (i == -1) return;
    urunler[i].fiyat = SayiAl("Yeni kg fiyati (TL): ");
    Kaydet();
    Mesaj("Fiyat basariyla guncellendi.", yesil);
}

void UrunSil()
{
    Baslik("URUN SIL");
    UrunListele();
    if (adet == 0) return;
    int i = UrunSec();
    if (i == -1) return;

    cout << "  " << urunler[i].ad << " silinsin mi? (E/H)" << endl;
    char c = SecimAl();
    if (c != 'e' && c != 'E') return;

    for (int j = i; j < adet - 1; j++)   // alttakileri yukari cek
        urunler[j] = urunler[j + 1];
    adet--;
    Kaydet();
    Mesaj("Urun silindi.", yesil);
}
void AramaYap()
{
    Baslik("URUN ARAMA");
    char ad[40];
    MetinAl("Hangi urunu ariyorsun?: ", ad, sizeof(ad));

    int i = UrunAra(ad);
    if (i == -1)
    {
        Mesaj("Boyle bir urun yok.", kirmizi);
        return;
    }

    cout << fixed << setprecision(2);
    cout << "\n  Urun  : " << urunler[i].ad << endl;
    cout << "  Tur   : " << TurAdi(urunler[i].tur) << endl;
    cout << "  Stok  : " << urunler[i].stok << " kg" << endl;
    cout << "  Fiyat : " << urunler[i].fiyat << " TL/kg" << endl;
}
void ManavEkrani()
{
    char secim;
    do
    {
        Baslik("MANAV SAHIBI");
        Secenek('1', "Urun / Stok Ekle");
        Secenek('2', "Stok Durumu");
        Secenek('3', "Fiyat Guncelle");
        Secenek('4', "Urun Sil");
        Secenek('5', "Urun Ara");
        Secenek('0', "Ana Menu");
        cout << endl;
        secim = SecimAl();

        switch (secim)
        {
            case '1': UrunEkle(); break;
            case '2': StokGoster(); Bekle(); break;
            case '3': FiyatDegistir(); Bekle(); break;
            case '4': UrunSil(); Bekle(); break;
            case '5': AramaYap(); Bekle(); break;
        }
    } while (secim != '0');
}

void MusteriEkrani()
{
    double sepet = 0;

    while (true)
    {
        Baslik("MUSTERI");
        UrunListele();
        Renk(sari);
        cout << "  Sepet tutari: " << fixed << setprecision(2) << sepet << " TL\n" << endl;
        Renk(beyaz);
        if (adet == 0) break;

        int i = UrunSec();
        if (i == -1) break;

        double kg = SayiAl("Kac kg alacaksin? ");
        if (kg > urunler[i].stok + 0.0001)
        {
            Renk(kirmizi);
            cout << "  Yeterli stok yok!! Mevcut: " << urunler[i].stok << " kg" << endl;
            Renk(beyaz);
        }
        else if (kg > 0)
        {
            urunler[i].stok -= kg;
            if (urunler[i].stok < 0.0001) urunler[i].stok = 0;
            double tutar = kg * urunler[i].fiyat;
            sepet += tutar;
            Kaydet();
            Renk(yesil);
            cout << "  " << kg << " kg " << urunler[i].ad << " alindi. Toplam tutar:  " << tutar << " TL" << endl;
            Renk(beyaz);
        }
        Bekle();
    }

    Renk(yesil);
    cout << "\n  Odenecek toplam: " << fixed << setprecision(2) << sepet << " TL" << endl;
    Renk(beyaz);
    Bekle();
}

int main()
{
    SetConsoleCP(857);          // Turkce karakter*
    SetConsoleOutputCP(857);
    DosyaOku();
    char secim;
    do
    {
        Baslik("MANAV OTOMASYONU");
        Secenek('1', "Manav Sahibi");
        Secenek('2', "Musteri");
        Secenek('0', "Cikis");
        cout << endl;
        secim = SecimAl();

        if (secim == '1') ManavEkrani();
        else if (secim == '2') MusteriEkrani();
    } while (secim != '0');

    return 0;
}