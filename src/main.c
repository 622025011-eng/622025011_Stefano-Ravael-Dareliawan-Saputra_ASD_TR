
#include <stdio.h>
#include <limits.h>

#define JUMLAH_KOTA 9

char *namaKota[JUMLAH_KOTA] = {
    "Semarang",
    "Kendal",
    "Demak",
    "Kudus",
    "Pati",
    "Purwodadi",
    "Salatiga",
    "Boyolali",
    "Surakarta"
};

long long graph[JUMLAH_KOTA][JUMLAH_KOTA] = {0};

int visited[JUMLAH_KOTA] = {0};
int jalurSekarang[JUMLAH_KOTA];
int jalurTerpendek[JUMLAH_KOTA];

int panjangSekarang = 0;
int panjangTerpendek = 0;

long long jarakTerbaik = LLONG_MAX;


void tambahJalan(int a, int b, int jarak)
{
    graph[a][b] = jarak;
    graph[b][a] = jarak;
}


void DFS(int sekarang, int tujuan, long long totalJarak)
{
    if (sekarang == tujuan)
    {
        if (totalJarak < jarakTerbaik)
        {
            jarakTerbaik = totalJarak;

            panjangTerpendek = panjangSekarang;

            for (int i = 0; i < panjangSekarang; i++)
            {
                jalurTerpendek[i] = jalurSekarang[i];
            }
        }

        return;
    }

    if (totalJarak >= jarakTerbaik)
    {
        return;
    }

    for (int i = 0; i < JUMLAH_KOTA; i++)
    {
        if (graph[sekarang][i] > 0 && !visited[i])
        {
            visited[i] = 1;

            jalurSekarang[panjangSekarang] = i;
            panjangSekarang++;

            DFS(i, tujuan,
                totalJarak + graph[sekarang][i]);

            panjangSekarang--;

            visited[i] = 0;
        }
    }
}


void tampilkanKota()
{
    printf("\n=== DAFTAR KOTA JAWA TENGAH ===\n");

    for (int i = 0; i < JUMLAH_KOTA; i++)
    {
        printf("%d. %s\n", i + 1, namaKota[i]);
    }
}


int main()
{
    int asal, tujuan;

    tambahJalan(0, 1, 32); // Semarang - Kendal
    tambahJalan(0, 2, 27); // Semarang - Demak
    tambahJalan(0, 6, 49); // Semarang - Salatiga
    tambahJalan(0, 5, 64); // Semarang - Purwodadi
    tambahJalan(2, 3, 27); // Demak - Kudus
    tambahJalan(3, 4, 25); // Kudus - Pati
    tambahJalan(4, 5, 45); // Pati - Purwodadi
    tambahJalan(5, 8, 75); // Purwodadi - Surakarta
    tambahJalan(6, 7, 32); // Salatiga - Boyolali
    tambahJalan(7, 8, 26); // Boyolali - Surakarta
    tambahJalan(6, 8, 55); // Salatiga - Surakarta

    printf("====================================\n");
    printf(" SISTEM PENCARIAN RUTE TERPENDEK\n");
    printf("       WILAYAH JAWA TENGAH\n");
    printf("====================================\n");

    tampilkanKota();

    printf("\nMasukkan nomor kota asal: ");
    scanf("%d", &asal);

    printf("Masukkan nomor kota tujuan: ");
    scanf("%d", &tujuan);

    if (asal < 1 || asal > JUMLAH_KOTA ||
        tujuan < 1 || tujuan > JUMLAH_KOTA)
    {
        printf("\nNomor kota tidak valid!\n");
        return 1;
    }

    asal--;
    tujuan--;

    visited[asal] = 1;
    jalurSekarang[panjangSekarang] = asal;
    panjangSekarang++;

    DFS(asal, tujuan, 0);

    printf("\n====================================\n");
    printf("           HASIL PENCARIAN\n");
    printf("====================================\n");

    if (panjangTerpendek == 0)
    {
        printf("Rute tidak ditemukan!\n");
    }
    else
    {
        printf("Kota asal   : %s\n", namaKota[asal]);
        printf("Kota tujuan : %s\n", namaKota[tujuan]);

        printf("\nRute terpendek:\n");

        for (int i = 0; i < panjangTerpendek; i++)
        {
            printf("%s", namaKota[jalurTerpendek[i]]);

            if (i < panjangTerpendek - 1)
            {
                printf(" -> ");
            }
        }

        printf("\n\nTotal jarak: %lld km\n", jarakTerbaik);
    }

    printf("====================================\n");

    return 0;
}