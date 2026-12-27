
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>


struct Barang {
    char kelompok[30];
    char nama[50];
    char deskripsi[100];
    int harga;
};


struct Barang data[100];
int jumlah = 0;


void tampilkanMenu(int pilihan);
int navigasiMenu();

int pilihKelompok();
void tambahData();

void ubahData();
void hapusData();
void tampilkanData();

void bacaData();
void simpanData();


int main() {
    int pilihan;

    bacaData();

    do {
        pilihan = navigasiMenu();

        switch (pilihan) {
            case 0:
                tambahData();
                break;

            case 1:
                ubahData();
                break;

            case 2:
                hapusData();
                break;

            case 3:
                tampilkanData();
                break;

            case 4:
                printf("\nProgram selesai.\n");
                break;
        }

    } while (pilihan != 4);

    return 0;
}


void tampilkanMenu(int pilihan) {
    system("cls");

    printf("================================\n");
    printf("     INVENTORY TOKO BANGUNAN\n");
    printf("================================\n\n");

    printf("%s Tambah Data\n", pilihan == 0 ? ">" : " ");
    printf("%s Ubah Data\n", pilihan == 1 ? ">" : " ");
    printf("%s Hapus Data\n", pilihan == 2 ? ">" : " ");
    printf("%s Tampilkan Data\n", pilihan == 3 ? ">" : " ");
    printf("%s Keluar\n", pilihan == 4 ? ">" : " ");

    printf("\n================================\n");
    printf("Gunakan tombol PANAH dan ENTER\n");
    printf("================================\n");
}

int navigasiMenu() {
    int pilihan = 0;
    int tombol;

    while (1) {
        tampilkanMenu(pilihan);

        tombol = getch();

        if (tombol == 224) {
            tombol = getch();

            if (tombol == 72) {
                pilihan--;

                if (pilihan < 0) {
                    pilihan = 4;
                }
            }
            else if (tombol == 80) {
                pilihan++;

                if (pilihan > 4) {
                    pilihan = 0;
                }
            }
        }
        else if (tombol == 13) {
            return pilihan;
        }

        else {
    switch (tombol) {
        case 't':
        case 'T':
            return 0;

        case 'u':
        case 'U':
            return 1;

        case 'h':
        case 'H':
            return 2;

        case 'l':
        case 'L':
            return 3;

        case 'k':
        case 'K':
            return 4;
    }
}
    }
}


int pilihKelompok() {
    int pilihan = 0;
    int tombol;

    char *kelompok[] = {
        "Semen",
        "Cat",
        "Keramik",
        "Sanitasi",
        "Elektronik"
    };

    while (1) {
        system("cls");

        printf("================================\n");
        printf("       PILIH KELOMPOK BARANG\n");
        printf("================================\n\n");

        for (int i = 0; i < 5; i++) {
            printf("%s %s\n",
                pilihan == i ? ">" : " ",
                kelompok[i]);
        }

        printf("\nPanah: Pilih | ENTER: Konfirmasi");
        printf("\nESC: Kembali");

        tombol = getch();

        if (tombol == 224) {
            tombol = getch();

            if (tombol == 72) {
                pilihan--;

                if (pilihan < 0) {
                    pilihan = 4;
                }
            }
            else if (tombol == 80) {
                pilihan++;

                if (pilihan > 4) {
                    pilihan = 0;
                }
            }
        }
        else if (tombol == 13) {
            return pilihan;
        }
        else if (tombol == 27) {
            return -1;
        }
    }
}


void tambahData() {
    int pilihan;

    if (jumlah >= 100) {
        printf("Inventory sudah penuh!\n");
        getch();
        return;
    }

    pilihan = pilihKelompok();

    if (pilihan == -1) {
        return;
    }

    char *kelompok[] = {
        "Semen",
        "Cat",
        "Keramik",
        "Sanitasi",
        "Elektronik"
    };

    strcpy(data[jumlah].kelompok, kelompok[pilihan]);

    system("cls");

    printf("================================\n");
    printf("          TAMBAH DATA\n");
    printf("================================\n");

    printf("Kelompok          : %s\n", kelompok[pilihan]);

    printf("Nama barang       : ");
    scanf(" %49[^\n]", data[jumlah].nama);

    printf("Deskripsi barang  : ");
    scanf(" %99[^\n]", data[jumlah].deskripsi);

    printf("Harga barang      : ");
    scanf("%d", &data[jumlah].harga);

    jumlah++;

    simpanData();

    printf("\nData berhasil ditambahkan!\n");
    printf("Tekan tombol apa saja untuk kembali...");
    getch();
}


void simpanData() {
    FILE *fp;

    fp = fopen("inventory.txt", "w");

    if (fp == NULL) {
        printf("Gagal menyimpan data!\n");
        return;
    }

    for (int i = 0; i < jumlah; i++) {
        fprintf(fp, "%s|%s|%s|%d\n",
            data[i].kelompok,
            data[i].nama,
            data[i].deskripsi,
            data[i].harga);
    }

    fclose(fp);
}


void bacaData() {
    FILE *fp;

    fp = fopen("inventory.txt", "r");

    if (fp == NULL) {
        return;
    }

    jumlah = 0;

    while (jumlah < 100 &&
        fscanf(fp, "%29[^|]|%49[^|]|%99[^|]|%d\n",
        data[jumlah].kelompok,
        data[jumlah].nama,
        data[jumlah].deskripsi,
        &data[jumlah].harga) == 4) {

        jumlah++;
    }

    fclose(fp);
}


void ubahData() {
    int nomor;
    int pilihan;

    system("cls");

    printf("================================\n");
    printf("            UBAH DATA\n");
    printf("================================\n");

    if (jumlah == 0) {
        printf("Belum ada data barang.\n");
        printf("Tekan tombol apa saja...");
        getch();
        return;
    }


    for (int i = 0; i < jumlah; i++) {
        printf("%d. %s - %s\n",
            i + 1,
            data[i].kelompok,
            data[i].nama);
    }

    printf("\nPilih nomor barang: ");
    scanf("%d", &nomor);


    if (nomor < 1 || nomor > jumlah) {
        printf("Nomor barang tidak ditemukan!\n");
        getch();
        return;
    }

    nomor--;

    system("cls");

    printf("================================\n");
    printf("         UBAH DATA BARANG\n");
    printf("================================\n");

    printf("Nama      : %s\n", data[nomor].nama);
    printf("Deskripsi : %s\n", data[nomor].deskripsi);
    printf("Harga     : %d\n", data[nomor].harga);

    printf("\nApa yang ingin diubah?\n");
    printf("1. Nama Barang\n");
    printf("2. Deskripsi\n");
    printf("3. Harga\n");
    printf("4. Kembali\n");

    printf("\nPilihan: ");
    scanf("%d", &pilihan);


    switch (pilihan) {
        case 1:
            printf("Nama baru: ");
            scanf(" %49[^\n]", data[nomor].nama);
            break;

        case 2:
            printf("Deskripsi baru: ");
            scanf(" %99[^\n]", data[nomor].deskripsi);
            break;

        case 3:
            printf("Harga baru: ");
            scanf("%d", &data[nomor].harga);
            break;

        case 4:
            return;

        default:
            printf("Pilihan tidak valid!\n");
            getch();
            return;
    }

    simpanData();

    printf("\nData berhasil diperbarui!\n");
    printf("Tekan tombol apa saja untuk kembali...");
    getch();
}


void hapusData() {
    int nomor;
    int konfirmasi;

    system("cls");

    printf("================================\n");
    printf("            HAPUS DATA\n");
    printf("================================\n");

    if (jumlah == 0) {
        printf("Belum ada data barang.\n");
        printf("Tekan tombol apa saja...");
        getch();
        return;
    }

    for (int i = 0; i < jumlah; i++) {
        printf("%d. %s - %s\n",
            i + 1,
            data[i].kelompok,
            data[i].nama);
    }

    printf("\nPilih nomor barang: ");
    scanf("%d", &nomor);

    if (nomor < 1 || nomor > jumlah) {
        printf("Nomor barang tidak ditemukan!\n");
        getch();
        return;
    }

    nomor--;

    printf("\nBarang yang dipilih: %s\n",
        data[nomor].nama);

    printf("\nYakin ingin menghapus barang ini?\n");
    printf("1. Ya\n");
    printf("2. Tidak\n");
    printf("Pilihan: ");
    scanf("%d", &konfirmasi);

    if (konfirmasi == 1) {

        for (int i = nomor; i < jumlah - 1; i++) {
            data[i] = data[i + 1];
        }

        jumlah--;

        simpanData();

        printf("\nData berhasil dihapus!\n");

    }
    else {
        printf("\nPenghapusan dibatalkan.\n");
    }

    printf("Tekan tombol apa saja untuk kembali...");
    getch();
}




void tampilkanData() {
    char *kelompok[] = {
        "Semen",
        "Cat",
        "Keramik",
        "Sanitasi",
        "Elektronik"
    };

    system("cls");

    printf("========================================\n");
    printf("       INVENTORY TOKO BANGUNAN\n");
    printf("========================================\n");

    for (int i = 0; i < 5; i++) {

        printf("\n[ KELOMPOK: %s ]\n", kelompok[i]);
        printf("----------------------------------------\n");

        printf("%-4s %-20s %s\n",
            "No.", "Nama Barang", "Harga");

        int nomor = 1;
        int ditemukan = 0;

        for (int j = 0; j < jumlah; j++) {

            if (strcmp(data[j].kelompok, kelompok[i]) == 0) {

                printf("%-4d %-20s Rp%d\n",
                    nomor,
                    data[j].nama,
                    data[j].harga);

                nomor++;
                ditemukan = 1;
            }
        }

        if (ditemukan == 0) {
            printf("Belum ada barang.\n");
        }
    }

    printf("\n========================================\n");
    printf("Tekan tombol apa saja untuk kembali...");
    getch();
}
