#include <stdio.h>

// 1. STRUCT (tipe data buatan user)
struct Kendaraan {
    int id;           // tipe data integer
    char jenis[10];   // array karakter (string)
    int jam;          // tipe data integer
};

// 2. VARIABEL GLOBAL
struct Kendaraan parkir[10];  // array of struct
int total = 0;                // variabel integer
int uang = 0;                 // variabel integer

// 3. FUNGSI untuk menambah data
void masuk() {
    if(total >= 10) {  // if statement
        printf("Parkiran penuh!\n");
        return;
    }
    
    printf("ID: ");
    scanf("%d", &parkir[total].id);  // akses struct
    
    printf("Jenis (mobil/motor): ");
    scanf("%s", parkir[total].jenis);  // input string
    
    printf("Jam masuk: ");
    scanf("%d", &parkir[total].jam);
    
    total++;
    printf("Berhasil!\n");
}

// 4. FUNGSI untuk mengeluarkan kendaraan
void keluar() {
    int cari, jam_keluar;
    printf("ID kendaraan: ");
    scanf("%d", &cari);
    
    // for loop dengan pointer ke struct
    for(int i = 0; i < total; i++) {
        if(parkir[i].id == cari) {  // if statement
            printf("Jam keluar: ");
            scanf("%d", &jam_keluar);
            
            int durasi = jam_keluar - parkir[i].jam;
            int bayar;
            
            // pointer ke struct untuk akses data
            struct Kendaraan *k = &parkir[i];  
            
            if(k->jenis[0] == 'm' && k->jenis[1] == 'o' && k->jenis[2] == 'b') {  // string comparison
                bayar = durasi * 5000;
            } else {
                bayar = durasi * 2000;
            }
            
            uang += bayar;
            printf("Bayar: Rp %d\n", bayar);
            
            // geser data array untuk "hapus"
            for(int j = i; j < total - 1; j++) {
                parkir[j] = parkir[j + 1];  // array manipulation
            }
            total--;
            return;
        }
    }
    printf("Tidak ditemukan!\n");
}

// 5. FUNGSI untuk menampilkan data
void lihat() {
    if(total == 0) {
        printf("Parkiran kosong\n");
        return;
    }
    
    printf("No\tID\tJenis\tJam\n");
    // while loop
    int i = 0;
    while(i < total) {
        printf("%d\t%d\t%s\t%d\n", 
               i + 1, 
               parkir[i].id, 
               parkir[i].jenis, 
               parkir[i].jam);
        i++;
    }
}

int main() {
    int pilih;
    
    // 6. do-while loop
    do {
        printf("\n=== PARKIR ===\n");
        printf("1. Masuk\n");
        printf("2. Keluar\n");
        printf("3. Lihat\n");
        printf("4. Selesai\n");
        printf("Pilih: ");
        scanf("%d", &pilih);
        
        // 7. switch statement
        switch(pilih) {
            case 1: masuk(); break;
            case 2: keluar(); break;
            case 3: lihat(); break;
            case 4: printf("Uang: Rp %d\n", uang); break;
            default: printf("Salah!\n");
        }
    } while(pilih != 4);
    
    return 0;
}