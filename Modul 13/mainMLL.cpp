#include "multilist.h"
#include <iostream>
using namespace std;

int main() {
    listinduk L;
    address P, Q, R, Prec;
    address_anak A, B, C, D, E;


    cout << "\n1. MEMBUAT LIST KOSONG" << endl;

    CreateList(L);

    if (ListEmpty(L)) {
        cout << "List induk berhasil dibuat kosong." << endl;
    }


    cout << "\n2. INSERT ELEMEN INDUK" << endl;

    P = alokasi(10);
    Q = alokasi(20);
    R = alokasi(30);

    insertFirst(L, P);
    insertAfter(L, R, P);
    insertLast(L, Q);

    cout << "Insert First  : 10" << endl;
    cout << "Insert After  : 30 setelah 10" << endl;
    cout << "Insert Last   : 20" << endl;

    cout << "Isi list induk: ";
    printInfo(L);

    cout << "Jumlah induk  : " << nbList(L) << endl;


    cout << "\n3. INSERT ELEMEN ANAK" << endl;

    // Anak untuk induk 10
    A = alokasiAnak(101);
    B = alokasiAnak(102);
    C = alokasiAnak(103);

    insertFirstAnak(P->lanak, A);
    insertLastAnak(P->lanak, B);
    insertAfterAnak(P->lanak, C, A);

    // Anak untuk induk 30
    D = alokasiAnak(301);
    E = alokasiAnak(302);

    insertFirstAnak(R->lanak, D);
    insertLastAnak(R->lanak, E);

    cout << "Anak induk 10: ";
    printInfoAnak(P->lanak);

    cout << "Anak induk 30: ";
    printInfoAnak(R->lanak);

    cout << "Anak induk 20: ";
    printInfoAnak(Q->lanak);

    cout << "Jumlah anak induk 10: "
         << nbListAnak(P->lanak) << endl;

    cout << "Jumlah anak induk 30: "
         << nbListAnak(R->lanak) << endl;


    cout << "\n4. PENCARIAN ELEMEN" << endl;

    Prec = findElm(L, 20);

    if (Prec != Nil) {
        cout << "Induk 20 ditemukan." << endl;
    } else {
        cout << "Induk 20 tidak ditemukan." << endl;
    }

    A = findElm(P->lanak, 102);

    if (A != Nil) {
        cout << "Anak 102 ditemukan." << endl;
    } else {
        cout << "Anak 102 tidak ditemukan." << endl;
    }

    if (fFindElm(L, P)) {
        cout << "Alamat induk 10 ditemukan." << endl;
    }

    if (fFindElmanak(P->lanak, B)) {
        cout << "Alamat anak 102 ditemukan." << endl;
    }


    cout << "\n5. PENCARIAN ELEMEN SEBELUMNYA" << endl;

    Prec = findBefore(L, R);

    if (Prec != Nil) {
        cout << "Elemen sebelum 30: "
             << Prec->info << endl;
    }

    address_anak PrecAnak = findBeforeAnak(P->lanak, 0, C);

    if (PrecAnak != Nil) {
        cout << "Elemen sebelum 103: "
             << PrecAnak->info << endl;
    }


    cout << "\n6. PENGHAPUSAN ELEMEN ANAK" << endl;

    delPAnak(P->lanak, 102);

    cout << "Setelah menghapus anak 102: ";
    printInfoAnak(P->lanak);

    delFirstAnak(R->lanak, A);
    dealokasiAnak(A);

    cout << "Setelah menghapus anak pertama induk 30: ";
    printInfoAnak(R->lanak);


    cout << "\n7. PENGHAPUSAN ELEMEN INDUK" << endl;

    delP(L, 30);

    cout << "Setelah menghapus induk 30: ";
    printInfo(L);

    cout << "Jumlah induk: " << nbList(L) << endl;


    cout << "\n8. PENGUJIAN DEL AFTER" << endl;

    Prec = findElm(L, 10);

    if (Prec != Nil) {
        delAfter(L, P, Prec);
        dealokasi(P);
    }

    cout << "Setelah menghapus elemen setelah 10: ";
    printInfo(L);

    cout << "\n9. PENGUJIAN DEL LAST" << endl;

    delLast(L, P);
    dealokasi(P);

    cout << "Setelah menghapus elemen terakhir: ";
    printInfo(L);

    cout << "Jumlah induk: " << nbList(L) << endl;

    cout << "\n10. PENGUJIAN DEL ALL" << endl;

    // Tambahkan kembali beberapa elemen
    P = alokasi(40);
    Q = alokasi(50);

    insertFirst(L, P);
    insertLast(L, Q);

    insertLastAnak(P->lanak, alokasiAnak(401));
    insertLastAnak(P->lanak, alokasiAnak(402));

    insertLastAnak(Q->lanak, alokasiAnak(501));

    cout << "Sebelum delAll: ";
    printInfo(L);

    delAll(L);

    cout << "Setelah delAll: ";
    printInfo(L);

    cout << "Jumlah induk: " << nbList(L) << endl;

    if (ListEmpty(L)) {
        cout << "DelAll berhasil. List sudah kosong." << endl;
    }

    return 0;
}
