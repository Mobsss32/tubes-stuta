#include <iostream>
#include <string>
using namespace std;

// ==========================================
// 1. DEFINISI STRUCT (3 ATRIBUT & TIPE INT)
// ==========================================
struct Siswa {
    string nisn;
    string nama;
    int kelas; // Atribut numeric (int)
};

struct Ekskul {
    string kodeEkskul;
    string namaEkskul;
    int kuotaMaksimal; // Atribut numeric (int)
};

struct NodeChild {
    Ekskul info;
    NodeChild* next;
};

struct NodeRelasi {
    NodeChild* toChild;
    NodeRelasi* next;
};

struct NodeParent {
    Siswa info;
    NodeRelasi* firstRel;
    NodeParent* next;
};

NodeParent* firstP = NULL;
NodeChild* firstC = NULL;

// ==========================================
// 2. OPERASI PARENT (Claudya Cindyana)
// ==========================================

// (g) Find Element Parent
NodeParent* findParent(string nisn) {
    for (NodeParent* P = firstP; P != NULL; P = P->next) {
        if (P->info.nisn == nisn) return P;
    }
    return NULL;
}

// (a) Insert Element Parent (ditolak jika NISN sudah ada)
void addParent(string nisn, string nama, int kelas) {
    if (findParent(nisn) != NULL) {
        cout << "[GAGAL] NISN " << nisn << " sudah terdaftar." << endl;
        return;
    }
    Siswa dataSiswa = {nisn, nama, kelas};
    firstP = new NodeParent{dataSiswa, NULL, firstP};
}

// (j) Show All Data di List Parent
void showAllParent() {
    cout << "=== LIST SISWA (PARENT) ===" << endl;
    for (NodeParent* P = firstP; P != NULL; P = P->next) {
        cout << "[" << P->info.nisn << "] " << P->info.nama
             << " (Kelas " << P->info.kelas << ")" << endl;
    }
}

// (d) Delete Element Parent
void delParent(string nisn) {
    NodeParent *P = firstP, *prev = NULL;
    while (P != NULL && P->info.nisn != nisn) {
        prev = P;
        P = P->next;
    }
    if (P != NULL) {
        // Hapus semua relasi milik parent ini terlebih dahulu
        while (P->firstRel != NULL) {
            NodeRelasi* tempRel = P->firstRel;
            P->firstRel = P->firstRel->next;
            delete tempRel;
        }
        // Lepas node parent dari list
        if (prev == NULL) firstP = P->next;
        else prev->next = P->next;
        delete P;
    }
}

// ==========================================
// 3. OPERASI CHILD & RELASI DASAR (Rabani & Reihan)
// ==========================================

// (h) Find Element Child
NodeChild* findChild(string kode) {
    for (NodeChild* C = firstC; C != NULL; C = C->next) {
        if (C->info.kodeEkskul == kode) return C;
    }
    return NULL;
}

// (b) Insert Element Child (ditolak jika kode sudah ada)
void addChild(string kode, string nama, int kuota) {
    if (findChild(kode) != NULL) {
        cout << "[GAGAL] Kode ekskul " << kode << " sudah terdaftar." << endl;
        return;
    }
    Ekskul dataEkskul = {kode, nama, kuota};
    firstC = new NodeChild{dataEkskul, firstC};
}

// (k) Show All Data di List Child
void showAllChild() {
    cout << "=== LIST EKSTRAKURIKULER (CHILD) ===" << endl;
    for (NodeChild* C = firstC; C != NULL; C = C->next) {
        cout << "[" << C->info.kodeEkskul << "] " << C->info.namaEkskul
             << " (Kuota: " << C->info.kuotaMaksimal << ")" << endl;
    }
}

// (i) Find Element Relation
NodeRelasi* findRelasi(NodeParent* P, string kodeEkskul) {
    if (!P) return NULL;
    for (NodeRelasi* R = P->firstRel; R != NULL; R = R->next) {
        if (R->toChild->info.kodeEkskul == kodeEkskul) return R;
    }
    return NULL;
}

// (q) Count relation yang dimiliki child tertentu (jumlah anggota)
int countRelationChild(string kodeEkskul) {
    int jumlah = 0;
    for (NodeParent* P = firstP; P != NULL; P = P->next) {
        if (findRelasi(P, kodeEkskul) != NULL) jumlah++;
    }
    return jumlah;
}

// Hitung peserta ekskul (dipakai untuk validasi kuota)
int hitungPeserta(string kodeEkskul) {
    return countRelationChild(kodeEkskul);
}

// (c) Insert Element Relation (validasi: data ada, tidak ganda, kuota)
void addRelasi(string nisn, string kodeEkskul) {
    NodeParent* P = findParent(nisn);
    NodeChild* C = findChild(kodeEkskul);
    if (!P || !C) {
        cout << "[GAGAL] Siswa atau ekskul tidak ditemukan." << endl;
        return;
    }
    if (findRelasi(P, kodeEkskul)) {
        cout << "[GAGAL] " << P->info.nama << " sudah terdaftar di "
             << C->info.namaEkskul << "." << endl;
        return;
    }
    if (hitungPeserta(kodeEkskul) >= C->info.kuotaMaksimal) {
        cout << "[GAGAL] Kuota " << C->info.namaEkskul << " sudah penuh." << endl;
        return;
    }
    P->firstRel = new NodeRelasi{C, P->firstRel};
}

// (f) Delete Element Relation
void delRelasi(string nisn, string kodeEkskul) {
    NodeParent* P = findParent(nisn);
    if (!P) return;

    NodeRelasi *R = P->firstRel, *prev = NULL;
    while (R != NULL && R->toChild->info.kodeEkskul != kodeEkskul) {
        prev = R;
        R = R->next;
    }
    if (R != NULL) {
        if (prev == NULL) P->firstRel = R->next;
        else prev->next = R->next;
        delete R;
    }
}

// (e) Delete Element Child
void delChild(string kodeEkskul) {
    NodeChild *C = firstC, *prev = NULL;
    while (C != NULL && C->info.kodeEkskul != kodeEkskul) {
        prev = C;
        C = C->next;
    }
    if (C != NULL) {
        // Putus relasi di semua parent yang terhubung ke child ini
        for (NodeParent* P = firstP; P != NULL; P = P->next) {
            delRelasi(P->info.nisn, kodeEkskul);
        }
        // Lepas node child dari list
        if (prev == NULL) firstC = C->next;
        else prev->next = C->next;
        delete C;
    }
}

// ==========================================
// 4. OPERASI SHOW RELASI DUA ARAH (Reihan)
// ==========================================

// (l) Show Data Child dari Parent Tertentu
void showChildOfParent(string nisn) {
    NodeParent* P = findParent(nisn);
    if (!P) {
        cout << "Siswa tidak ditemukan." << endl;
        return;
    }
    cout << "Ekskul milik " << P->info.nama << ": ";
    if (!P->firstRel) cout << "(Kosong)";
    for (NodeRelasi* R = P->firstRel; R != NULL; R = R->next) {
        cout << R->toChild->info.namaEkskul << " ";
    }
    cout << endl;
}

// (m) Show Setiap Parent Beserta Child yang Berelasi
void showAllRelation() {
    cout << "=== DATA SISWA & EKSKULNYA ===" << endl;
    for (NodeParent* P = firstP; P != NULL; P = P->next) {
        cout << P->info.nama << " (Kelas " << P->info.kelas << ") -> ";
        if (!P->firstRel) {
            cout << "(Belum daftar ekskul)";
        } else {
            for (NodeRelasi* R = P->firstRel; R != NULL; R = R->next) {
                cout << R->toChild->info.namaEkskul << " ";
            }
        }
        cout << endl;
    }
}

// (o) Show Data Parent yang Berelasi dengan Child Tertentu
void showParentOfChild(string kodeEkskul) {
    NodeChild* C = findChild(kodeEkskul);
    if (!C) {
        cout << "Ekskul tidak ditemukan." << endl;
        return;
    }
    cout << "Anggota ekskul " << C->info.namaEkskul << ": ";
    bool ada = false;
    for (NodeParent* P = firstP; P != NULL; P = P->next) {
        if (findRelasi(P, kodeEkskul) != NULL) {
            cout << P->info.nama << " ";
            ada = true;
        }
    }
    if (!ada) cout << "(Belum ada anggota)";
    cout << endl;
}

// (n) Show Setiap Child Beserta Parent yang Berelasi
void showAllChildWithParents() {
    cout << "=== DATA EKSKUL & DAFTAR ANGGOTANYA ===" << endl;
    for (NodeChild* C = firstC; C != NULL; C = C->next) {
        cout << C->info.namaEkskul << " (Kuota " << C->info.kuotaMaksimal << ") -> ";
        bool ada = false;
        for (NodeParent* P = firstP; P != NULL; P = P->next) {
            if (findRelasi(P, C->info.kodeEkskul) != NULL) {
                cout << P->info.nama << " ";
                ada = true;
            }
        }
        if (!ada) cout << "(Belum ada anggota)";
        cout << endl;
    }
}

// ==========================================
// 5. OPERASI HITUNG & EDIT
// ==========================================

// (p) Count relation dari setiap element parent
void countRelationParent() {
    cout << "=== JUMLAH EKSKUL SETIAP SISWA ===" << endl;
    for (NodeParent* P = firstP; P != NULL; P = P->next) {
        int jumlah = 0;
        for (NodeRelasi* R = P->firstRel; R != NULL; R = R->next) jumlah++;
        cout << P->info.nama << ": " << jumlah << " ekskul" << endl;
    }
}

// (r) Count element child yang tidak memiliki relasi
int countChildNoRelation() {
    int jumlah = 0;
    for (NodeChild* C = firstC; C != NULL; C = C->next) {
        if (countRelationChild(C->info.kodeEkskul) == 0) jumlah++;
    }
    return jumlah;
}

// (s) Edit relasi: ganti ekskul lama milik siswa dengan ekskul baru
void editRelasi(string nisn, string kodeLama, string kodeBaru) {
    NodeParent* P = findParent(nisn);
    if (!P) { cout << "[GAGAL] Siswa tidak ditemukan." << endl; return; }
    NodeRelasi* R = findRelasi(P, kodeLama);
    if (!R) { cout << "[GAGAL] Relasi lama tidak ditemukan." << endl; return; }
    NodeChild* baru = findChild(kodeBaru);
    if (!baru) { cout << "[GAGAL] Ekskul baru tidak ditemukan." << endl; return; }
    if (findRelasi(P, kodeBaru)) {
        cout << "[GAGAL] Siswa sudah terdaftar di ekskul baru." << endl;
        return;
    }
    if (hitungPeserta(kodeBaru) >= baru->info.kuotaMaksimal) {
        cout << "[GAGAL] Kuota " << baru->info.namaEkskul << " sudah penuh." << endl;
        return;
    }
    R->toChild = baru; // arahkan ulang pointer toChild
}

// Bebaskan seluruh memori di akhir program
void freeAll() {
    while (firstP != NULL) delParent(firstP->info.nisn);
    while (firstC != NULL) {
        NodeChild* tmp = firstC;
        firstC = firstC->next;
        delete tmp;
    }
}

// ==========================================
// 6. MAIN PROGRAM (FINAL)
// ==========================================
int main() {
    // 1. Insert Data (a, b, c)
    addParent("101", "Budi Santoso", 10);
    addParent("102", "Siti Aminah", 11);
    addParent("103", "Rizky Pratama", 12);
    addParent("101", "Duplikat", 10); // ditolak: NISN ganda

    addChild("EKS01", "Basket", 20);
    addChild("EKS02", "Pramuka", 50);
    addChild("EKS03", "Robotik", 1);  // kuota 1 untuk demo validasi
    addChild("EKS04", "Musik", 10);   // belum punya anggota

    addRelasi("101", "EKS01"); // Budi -> Basket
    addRelasi("101", "EKS03"); // Budi -> Robotik (kuota jadi penuh)
    addRelasi("102", "EKS02"); // Siti -> Pramuka
    addRelasi("103", "EKS01"); // Rizky -> Basket
    addRelasi("102", "EKS03"); // ditolak: kuota Robotik penuh
    addRelasi("101", "EKS01"); // ditolak: relasi ganda
    cout << endl;

    // 2. Show semua data (j, k)
    showAllParent();
    cout << endl;
    showAllChild();
    cout << endl;

    // 3. Show dua arah (m, n)
    showAllRelation();
    cout << endl;
    showAllChildWithParents();
    cout << endl;

    // 4. Show spesifik (l, o)
    showChildOfParent("101");
    showParentOfChild("EKS01");
    cout << endl;

    // 5. Count (p, q, r)
    countRelationParent();
    cout << "Jumlah anggota Basket (EKS01): " << countRelationChild("EKS01") << endl;
    cout << "Jumlah ekskul tanpa anggota  : " << countChildNoRelation() << endl;
    cout << endl;

    // 6. Edit relasi (s)
    cout << "--- Edit relasi: Siti pindah dari Pramuka ke Musik ---" << endl;
    editRelasi("102", "EKS02", "EKS04");
    showAllRelation();
    cout << endl;

    // 7. Delete (d, e, f)
    cout << "--- Menghapus relasi Budi-Robotik, Ekskul Pramuka, dan Siswa Rizky ---" << endl;
    delRelasi("101", "EKS03");
    delChild("EKS02");
    delParent("103");
    cout << endl;
    showAllRelation();
    cout << endl;
    showAllChildWithParents();

    freeAll();
    return 0;
}
