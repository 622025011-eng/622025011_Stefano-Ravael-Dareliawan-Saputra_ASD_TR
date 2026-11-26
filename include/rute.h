
#ifndef RUTE_H
#define RUTE_H

#define JUMLAH_KOTA 9

extern char *namaKota[JUMLAH_KOTA];
extern long long graph[JUMLAH_KOTA][JUMLAH_KOTA];

void tambahJalan(int a, int b, int jarak);

void DFS(int sekarang, int tujuan,
         long long totalJarak);

#endif
