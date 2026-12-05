#include <stdio.h>

#define BOYUT 7
#define MAKS_ADIM 100

// Yönler: 0 = Kuzey, 1 = Doğu, 2 = Güney, 3 = Batı
const int d_satir[4] = {-1, 0, 1, 0};
const int d_sutun[4] = {0, 1, 0, -1};
const char* yon_adi[4] = {"Kuzey", "Dogu", "Guney", "Bati"};

// Hücrenin duvar olup olmadığını ve sınır içinde kaldığını kontrol eder
int yol_acik_mi(char harita[BOYUT][BOYUT], int r, int c) {
    if (r < 0 || r >= BOYUT || c < 0 || c >= BOYUT) {
        return 0;
    }
    return (harita[r][c] != '#');
}

// Labirentin güncel durumunu konsola basar
void haritayi_yazdir(char harita[BOYUT][BOYUT], int r, int c) {
    for (int i = 0; i < BOYUT; i++) {
        for (int j = 0; j < BOYUT; j++) {
            if (i == r && j == c) {
                printf("R "); // Robotun güncel konumu
            } else {
                printf("%c ", harita[i][j]);
            }
        }
        printf("\n");
    }
    printf("--------------\n");
}

void duvar_takip_coz(char orijinal_harita[BOYUT][BOYUT], int bas_r, int bas_c, int bas_yon) {
    char harita[BOYUT][BOYUT];
    for (int i = 0; i < BOYUT; i++) {
        for (int j = 0; j < BOYUT; j++) {
            harita[i][j] = orijinal_harita[i][j];
        }
    }

    int r = bas_r;
    int c = bas_c;
    int yon = bas_yon;
    int adim = 0;

    printf("Baslangic Konumu: (%d, %d) | Yon: %s\n", r, c, yon_adi[yon]);

    while (adim < MAKS_ADIM) {
        if (harita[r][c] == 'E') {
            printf("\nSONUC: Cikis (E) bulundu! Toplam Adim: %d\n", adim);
            haritayi_yazdir(harita, r, c);
            return;
        }

        // Geçilen yerleri iz bırakmak için '.' yap (Başlangıç 'S' hariç)
        if (harita[r][c] == ' ') {
            harita[r][c] = '.';
        }

        // Sağ El Kuralı öncelik sırası: Sağ (1), Düz (0), Sol (3), Geri (2)
        int oncelik[4] = {1, 0, 3, 2};
        int hareket_edildi = 0;

        for (int i = 0; i < 4; i++) {
            int denenen_yon = (yon + oncelik[i]) % 4;
            int yeni_r = r + d_satir[denenen_yon];
            int yeni_c = c + d_sutun[denenen_yon];

            if (yol_acik_mi(harita, yeni_r, yeni_c)) {
                yon = denenen_yon;
                r = yeni_r;
                c = yeni_c;
                adim++;
                hareket_edildi = 1;
                printf("Adim %2d -> Konum: (%d, %d) | Yon: %s\n", adim, r, c, yon_adi[yon]);
                break;
            }
        }

        if (!hareket_edildi) {
            printf("HATA: Robot tamamen kapali bir alanda sikisti!\n");
            return;
        }
    }

    printf("\nSONUC: Maksimum adim (%d) asildi! (Sonsuz dongu / Ada durumu)\n", MAKS_ADIM);
    haritayi_yazdir(harita, r, c);
}

int main() {
    int secim;

    // TEST 1: Standart Koridorlu Labirent
    char labirent1[BOYUT][BOYUT] = {
        {'#', '#', '#', '#', '#', '#', '#'},
        {'#', 'S', ' ', '#', ' ', ' ', '#'},
        {'#', '#', ' ', '#', ' ', '#', '#'},
        {'#', ' ', ' ', ' ', ' ', ' ', '#'},
        {'#', ' ', '#', '#', '#', ' ', '#'},
        {'#', ' ', ' ', ' ', '#', 'E', '#'},
        {'#', '#', '#', '#', '#', '#', '#'}
    };

    // TEST 2: Çıkmaz Sokaklı (Geri Dönüş Gerektiren) Labirent
    char labirent2[BOYUT][BOYUT] = {
        {'#', '#', '#', '#', '#', '#', '#'},
        {'#', 'S', ' ', ' ', ' ', ' ', '#'},
        {'#', '#', '#', '#', ' ', '#', '#'},
        {'#', 'E', ' ', ' ', ' ', ' ', '#'},
        {'#', '#', '#', '#', '#', ' ', '#'},
        {'#', ' ', ' ', ' ', ' ', ' ', '#'},
        {'#', '#', '#', '#', '#', '#', '#'}
    };

    // TEST 3: Ortada Ada (Kopuk Duvar) Bulunan Sınırlılık Testi
    char labirent3[BOYUT][BOYUT] = {
        {'#', '#', '#', '#', '#', '#', '#'},
        {'#', 'S', ' ', ' ', ' ', ' ', '#'},
        {'#', ' ', '#', '#', '#', ' ', '#'},
        {'#', ' ', '#', 'E', '#', ' ', '#'},
        {'#', ' ', '#', '#', '#', ' ', '#'},
        {'#', ' ', ' ', ' ', ' ', ' ', '#'},
        {'#', '#', '#', '#', '#', '#', '#'}
    };

    printf("=== DUVAR TAKIP ALGORITMASI (SAG EL KURALI) ===\n");
    printf("1 - Test 1: Standart Labirent\n");
    printf("2 - Test 2: Cikmaz Sokakli Labirent\n");
    printf("3 - Test 3: Ada Problemi (Sinirlilik Testi)\n");
    printf("Seciminiz (1-3): ");
    scanf("%d", &secim);

    if (secim == 1) {
        duvar_takip_coz(labirent1, 1, 1, 1); // (1,1) noktasından Doğu yönünde başla
    } else if (secim == 2) {
        duvar_takip_coz(labirent2, 1, 1, 1);
    } else if (secim == 3) {
        duvar_takip_coz(labirent3, 1, 1, 2); // Güney yönünde başla, dış duvarı takip edip döngüye girer
    } else {
        printf("Gecersiz secim!\n");
    }

    return 0;
}
