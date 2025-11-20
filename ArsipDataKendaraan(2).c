#include <stdio.h>
#include <string.h>

#define max_students 100
    typedef struct {
        int id;
        char name[100];
        int tahun;
        char plat[50];
    }datakendaraan;

void addkendaraan();
void lihatdata();
void hapusdata();
void ubahdata();

void main() {
    int pilih;

    do {
        printf("=== DATA KENDARAAN ===\n");
        printf("[1] Tambah data kendaraan\n");
        printf("[2] Lihat data kendaraan\n");
        printf("[3] Ubah data kendaraan\n");
        printf("[4] Hapus data kendaraan\n");
        printf("[5] keluar program\n");
        printf("=======================\n");

        printf("Pilih angka : ");
        if (scanf("%d", &pilih) != 1) {
            printf("input angka tidak valdi! pilih 1-5\n");
            while (getchar() != '\n');
            continue;
        }
        switch (pilih) {
            case 1:
                addkendaraan();
                break;
            case 2:
                lihatdata();
                break;
            case 3:
                ubahdata();
                break;
            case 4:
                hapusdata();
                break;
            case 5:
                printf("keluar program");
                break;
            default:
                printf("pilih dari 1-5\n");

        }
    } while (pilih != 5);
}
void addkendaraan() {
    int i, n;
    datakendaraan akendaraan;
    FILE *kendaraanFile;

    kendaraanFile = fopen("Kendaraan.dat", "ab");
    if (kendaraanFile == NULL) {
        printf("Gagal buka file!\n");
        while (getchar() != '\n');
    } while (getchar() != '\n');

    for (i = 0; i < n; i++) {
        printf("Input ID Kendaraan : ");
        while (scanf("%d", &akendaraan.id) != 1) {
            printf("Input tidak valdi masukkan angka!");
            while (getchar() != '\n');
        }

        if (akendaraan.id == 9999) {
            printf("Input berhenti\n");
            // break;
        }

        printf("\nNomor plat : ");
        scanf(" %[^\n]", akendaraan.plat);

        printf("\nJenis kendaraan : ");
        scanf("%s", &akendaraan.name);

        printf("\nTahun produksi : ");
        scanf("%d", &akendaraan.tahun);

        fwrite(&akendaraan, sizeof(datakendaraan), 1, kendaraanFile);
        printf("data tersimpan!\n");
    }
    fclose(kendaraanFile);
    printf("\ndata berhasil disimpan kedalam kendaraanFile.dat\n");
}

void lihatdata() {
    FILE *kendaraanFile;
    datakendaraan kendaraan;

    kendaraanFile = fopen("kendaraan.dat", "rb");
    if (kendaraanFile == NULL) {
        printf("Gagal buka file!\n");
        return;
    }
    printf("\n=== LIHAT DATA KENDARAAN ===\n");
    printf("\n");
    while (fread(&kendaraan, sizeof(datakendaraan), 1, kendaraanFile) == 1) {
        // printf("ID Kendaraan : %d | Plat Nomor : %s | Jenis Kendaraan : %s | Tahun produksi : %d", kendaraan.id, kendaraan.plat, kendaraan.name, kendaraan.tahun);
        printf("ID Kendaraan : %d\n", kendaraan.id);
        printf("Nomor plat : %s\n", kendaraan.plat);
        printf("Jenis kendaraan : %s\n", kendaraan.name);
        printf("Tahun produksi : %d\n", kendaraan.tahun);
        printf("\n");
    }
    printf("=========================\n");
    printf("\n");
    fclose(kendaraanFile);
}
void hapusdata() {
    FILE *kendaraanFile, *tempFile;
    datakendaraan kendaraan;
    int found = 0;
    int idhapus;

    printf("Masukkan ID yang ingin dihapus: ");
    scanf("%d", &idhapus);

    kendaraanFile = fopen("Kendaraan.dat", "rb");
    tempFile = fopen("Temp.dat", "wb");

    if (!kendaraanFile || !tempFile) {
        printf("File tidak ditemukan\n");
        return;
    }

    while (fread(&kendaraan, sizeof(datakendaraan), 1, kendaraanFile) == 1) {
        if (kendaraan.id == idhapus) {
            found = 1;
            printf("\n=== ID %d ditemukan dan akan dihapus ===\n", idhapus);
        } else {
            fwrite(&kendaraan, sizeof(datakendaraan), 1, tempFile);
        }
    }

    fclose(kendaraanFile);
    fclose(tempFile);

    if (found) {
        remove("Kendaraan.dat");
        rename("Temp.dat", "Kendaraan.dat");
        printf("Data dengan ID %d berhasil dihapus!\n", idhapus);
        printf("\n");
    } else {
        remove("Temp.dat");
        printf("Data dengan ID %d tidak ditemukan.\n", idhapus);
        printf("\n");
    }
}
void ubahdata() {
    FILE *kendaraanFile, *tempFile;
    datakendaraan kendaraan;
    int cariid;
    int found = 0;

    printf("Masukkan ID yang ingin diedit: ");
    scanf("%d", &cariid);

    kendaraanFile = fopen("Kendaraan.dat", "rb");
    if (!kendaraanFile) {
        printf("file tidak ditemukan!\n");
        return;
    }

    tempFile = fopen("Temp.dat", "wb");
    if (!tempFile) {
        printf("tidak bisa buat file temporary!\n");
        fclose(kendaraanFile);
        return;
    }

    while (fread(&kendaraan, sizeof(datakendaraan), 1, kendaraanFile) == 1) {

        if (kendaraan.id == cariid) {
            found = 1;

            printf("\n=== DATA DITEMUKAN ===\n");
            printf("Plat lama : %s\n", kendaraan.plat);
            printf("\n");

            printf("Masukkan plat baru : ");
            scanf(" %[^\n]", kendaraan.plat);

            printf("Data berhasil diubah!\n");
        }

        fwrite(&kendaraan, sizeof(datakendaraan), 1, tempFile);
    }

    fclose(kendaraanFile);
    fclose(tempFile);

    if (!found) {
        printf("\nID %d tidak ditemukan!\n", cariid);
        remove("Temp.dat");
        return;
    }

    remove("Kendaraan.dat");
    rename("Temp.dat", "Kendaraan.dat");

    printf("\nPerubahan berhasil disimpan!\n");
}