# <h1 align="center">Laporan Praktikum Modul 13 - MULTI LINKED LIST</h1>

<p align="center">Johanson Leeroy - 109082500017</p>

## Dasar Teori

### A. Binary Search Tree (BST)
Multi Linked List (MLL) adalah salah satu struktur data yang terdiri dari beberapa linked list yang saling berhubungan. Pada MLL terdapat dua tingkatan list, yaitu list induk (parent) dan list anak (child). Setiap node induk memiliki sebuah list anak sendiri, sehingga satu data induk dapat memiliki banyak data anak yang saling terhubung di dalamnya. Contohnya adalah kategori makanan sebagai induk dan daftar menu makanan sebagai anaknya.

Setiap node pada list induk memiliki tiga bagian utama, yaitu info atau isidata untuk menyimpan data, pointer next dan prev untuk menunjuk ke node induk sebelum dan sesudahnya, serta list anak yang berisi first dan last yang menunjuk ke node anak pertama dan terakhir. Sementara itu, node anak memiliki info untuk menyimpan data serta pointer next dan prev untuk menghubungkan antar node anak. Pada praktikum ini digunakan konsep Double Linked List sehingga penelusuran data dapat dilakukan dari dua arah.

MLL memiliki beberapa operasi utama, yaitu:
1. createList() untuk membuat list induk atau list anak yang masih kosong.
2. alokasi() dan dealokasi() untuk membuat node baru dan mengembalikan memori node yang sudah tidak digunakan.
3. insertFirst(), insertAfter(), dan insertLast() untuk menambahkan node ke awal, setelah node tertentu, dan akhir list.
4. deleteFirst(), deleteAfter(), dan deleteLast() untuk menghapus node pada awal, setelah node tertentu, dan akhir list.
5. findElm() untuk mencari data tertentu di dalam list induk maupun list anak.
6. updateData() untuk mengubah isi data pada node yang dicari.
7. printInfo() untuk menampilkan seluruh data induk beserta anak-anaknya.
8. delAll() untuk menghapus seluruh isi list beserta semua list anaknya.

Pada implementasinya, penghapusan node induk harus disertai dengan penghapusan seluruh node anaknya agar tidak terjadi kebocoran memori. Dengan struktur ini, data yang memiliki hubungan bertingkat dapat disimpan dan dikelola dengan lebih teratur.

### B. Circular Linked List
Circular Linked List adalah linked list yang node terakhirnya menunjuk kembali ke node pertama, sehingga membentuk lingkaran dan tidak ada pointer yang bernilai NULL. Oleh karena itu, proses penelusuran list menggunakan perulangan do-while dengan kondisi berhenti ketika pointer kembali ke node pertama.

## Guided 1

### 1. Header MLL

```C++
#ifndef MLL_H
#define MLL_H

#include<iostream>
#include<string>

using namespace std;

struct DataMakanan
{
    string idMakanan;
    string namaMakanan;
    float harga;
};

struct KategoriMakanan
{
    string idKategori;
    string namaKategori;
};

typedef struct nodeParent *NodeParent;
typedef struct nodeChild *NodeChild;

struct nodeChild
{
    DataMakanan isidata;
    NodeChild next;
    NodeChild prev;
};

struct listAnak
{
    NodeChild first;
    NodeChild last;
};

struct nodeParent
{
    KategoriMakanan isidata;
    NodeParent next;
    NodeParent prev;
    listAnak L_Anak;
};

struct listInduk
{
    NodeParent first;
    NodeParent last;
};

bool isEmptyInduk(listInduk LInduk);
bool isEmptyAnak(listAnak LAnak);
void createListInduk(listInduk &LInduk);
void createListAnak(listAnak &LAnak);

NodeParent alokasiNodeParent(string idKategori, string namaKategori);
NodeChild alokasiNodeChild(string idMakana, string namaMakanan, float harga);
void dealokasiNodeChild(NodeChild &nodeAnak);
void dealokasiNodeParent(NodeChild &nodeInduk);

void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent);
void deleteFirstParent(listInduk &LInduk);
void deleteLastParent(listInduk &LInduk);
void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev);
void findParentByID(listInduk &LInduk, string IDCari);
void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori);

void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild);
void deleteFirstChild(listAnak &LAnak);
void deleteLastChild(listAnak &LAnak);
void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev);
void findChildByID(listInduk &LInduk, string IDCari);
void updateDataChildByID(listAnak &LAnak, string IDCari, string newNamaKategori, float newHarga);

void printStrukturMLL(listInduk &LInduk);
void printListInduk(listInduk &LInduk);
void printListAnak(listInduk &LInduk, nodeParent nodeInduk);

void hapusListInduk(listInduk &LInduk);
void hapusListAnak(listAnak &LAnak);

#endif
```

penjelasan singkat guided 1

File mll.h berisi deklarasi struktur data dan fungsi-fungsi yang digunakan untuk mengelola Multi Linked List. Struktur DataMakanan dan KategoriMakanan digunakan untuk menyimpan data anak dan data induk. Struktur nodeChild memiliki isidata serta pointer next dan prev, sedangkan nodeParent memiliki isidata, pointer next dan prev, serta L_Anak yang berisi list anak miliknya. Header ini juga mendeklarasikan fungsi untuk membuat list, alokasi dan dealokasi node, insert, delete, pencarian, update, menampilkan data, dan menghapus seluruh list.

### 2. Code Utama MLL

```C++
#include "mll.h"
#include <iostream>
#include <string>

using namespace std;

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk)
{
    if (LInduk.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool isEmptyAnak(listAnak LAnak)
{
    if (LAnak.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createListInduk(listInduk &LInduk)
{
    LInduk.first = LInduk.last = NULL;
}

void createListAnak(listAnak &LAnak)
{
    LAnak.first = LAnak.last = NULL;
}

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori)
{
    NodeParent nodeBaruParent = new nodeParent;
    nodeBaruParent->isidata.idKategori = idKategori;
    nodeBaruParent->isidata.namaKategori = namaKategori;
    nodeBaruParent->next = NULL;
    nodeBaruParent->prev = NULL;
    createListAnak(nodeBaruParent->L_Anak);
    return nodeBaruParent;
}

NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga)
{
    NodeChild nodeBaruChild = new nodeChild;
    nodeBaruChild->isidata.idMakanan = idMakanan;
    nodeBaruChild->isidata.namaMakanan = namaMakanan;
    nodeBaruChild->isidata.harga = harga;
    nodeBaruChild->next = NULL;
    nodeBaruChild->prev = NULL;
    return nodeBaruChild;
}

void dealokasiNodeChild(NodeChild &nodeAnak)
{
    if (nodeAnak != NULL)
    {
        nodeAnak->next = nodeAnak->prev = NULL;
        delete nodeAnak;
        nodeAnak = NULL;
    }
}

void dealokasiNodeParent(NodeParent &nodeInduk)
{
    if (nodeInduk != NULL)
    {
        nodeInduk->next = nodeInduk->prev = NULL;
        delete nodeInduk;
        nodeInduk = NULL;
    }
}

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->next = LInduk.first;
        LInduk.first->prev = nodeBaruParent;
        LInduk.first = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan pertama di list Induk!" << endl;
}

void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->prev = LInduk.last;
        LInduk.last->next = nodeBaruParent;
        LInduk.last = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan terakhir di list Induk!" << endl;
}

void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent)
{
    if (nodePrevParent == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevParent == LInduk.last)
        {
            insertLastParent(LInduk, nodeBaruParent);
            return;
        }
        else
        {
            nodeBaruParent->next = nodePrevParent->next;
            nodeBaruParent->prev = nodePrevParent;
            (nodePrevParent->next)->prev = nodeBaruParent;
            nodePrevParent->next = nodeBaruParent;
            cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam list induk setelah node parent " << nodePrevParent->isidata.namaKategori << endl;
        }
    }
}

void deleteFirstParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.first;
        if (LInduk.first == LInduk.last)
        { // KASUS KHUSUS 1 ELEMEN
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.first = LInduk.first->next;
            LInduk.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node pertama list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteLastParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.last;
        if (LInduk.first == LInduk.last)
        {
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.last = LInduk.last->prev;
            nodeHapus->prev = NULL;
            LInduk.last->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node terakhir list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeParent nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LInduk.last = nodePrev;
            }
            nodeHapus->next = NULL;
            if (nodeHapus->L_Anak.first != NULL)
            {
                hapusListAnak(nodeHapus->L_Anak);
            }
            dealokasiNodeParent(nodeHapus);
            cout << "Node parent setelah node " << nodePrev->isidata.namaKategori << " berhasil dihapus beserta anak-anaknya!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findParentByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        int index = 1;
        int ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                cout << "Data ID parent ditemukan pada list induk posisi ke-" << index << "!" << endl;
                cout << "ID : " << nodeBantu->isidata.idKategori << endl;
                cout << "Posisi dalam list induk : posisi ke-" << index << endl;
                cout << "Nama Kategori : " << nodeBantu->isidata.namaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
                index++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID parent tidak ditemukan didalam list induk!" << endl;
        }
    }
}

void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        bool ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                // Proses Update
                nodeBantu->isidata.namaKategori = newNamaKategori;
                cout << "Update Parent Berhasil!" << endl;
                cout << "Node parent dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                cout << "Nama Kategori baru  : " << newNamaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
            }
        }
        if (!ketemu)
        {
            cout << "Parent dengan ID " << IDCari << " tidak ditemukan" << endl;
        }
    }
}

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->next = LAnak.first;
        LAnak.first->prev = nodeBaruChild;
        LAnak.first = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan pertama di list Anak!" << endl;
}

void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->prev = LAnak.last;
        LAnak.last->next = nodeBaruChild;
        LAnak.last = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan terakhir di list Anak!" << endl;
}

void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild)
{
    if (nodePrevChild == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevChild == LAnak.last)
        {
            insertLastChild(LAnak, nodeBaruChild);
            return;
        }
        else
        {
            nodeBaruChild->next = nodePrevChild->next;
            nodeBaruChild->prev = nodePrevChild;
            (nodePrevChild->next)->prev = nodeBaruChild;
            nodePrevChild->next = nodeBaruChild;
            cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam list anak setelah node child " << nodePrevChild->isidata.namaMakanan << endl;
        }
    }
}

void deleteFirstChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.first;
        if (LAnak.first == LAnak.last)
        { // KASUS KHUSUS 1 ELEMEN
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.first = LAnak.first->next;
            LAnak.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node pertama list anak berhasil dihapus!" << endl;
    }
}

void deleteLastChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.last;
        if (LAnak.first == LAnak.last)
        {
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.last = LAnak.last->prev;
            nodeHapus->prev = NULL;
            LAnak.last->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node terakhir list anak berhasil dihapus!" << endl;
    }
}

void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeChild nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LAnak.last = nodePrev;
            }
            nodeHapus->next = NULL;
            dealokasiNodeChild(nodeHapus);
            cout << "Node child setelah node " << nodePrev->isidata.namaMakanan << " berhasil dihapus!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findChildByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        int ketemu = false;
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            int indexChild = 1;
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    cout << "Data ID child ditemukan pada list anak dari node parent " << nodeBantuParent->isidata.namaKategori << " pada posisi ke-" << indexChild << "!" << endl;
                    cout << "--- Data Child ---" << endl;
                    cout << "ID Child : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "Posisi dalam list anak : posisi ke-" << indexChild << endl;
                    cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                    cout << "---------------------------" << endl;
                    cout << "--- Data Parent ---" << endl;
                    cout << "ID Parent : " << nodeBantuParent->isidata.idKategori << endl;
                    cout << "Posisi dalam list induk : posisi ke-" << indexParent << endl;
                    cout << "Nama kategori : " << nodeBantuParent->isidata.namaKategori << endl;
                    ketemu = true;
                    break;
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            if (ketemu)
            {
                break;
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
                indexParent++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID child tidak ditemukan didalam list anak!" << endl;
        }
    }
}

void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        bool ketemu = false;
        // Loop Parent (karena child ada di dalam parent)
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            // Loop Child
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    // Proses Update
                    nodeBantuChild->isidata.namaMakanan = newNamaMakanan;
                    nodeBantuChild->isidata.harga = newHarga;
                    cout << "Update Child Berhasil!" << endl;
                    cout << "Lokasi : Ada di dalam Parent " << nodeBantuParent->isidata.namaKategori << endl;
                    cout << "Node child dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                    cout << "Nama Makanan Baru  : " << newNamaMakanan << endl;
                    cout << "Harga Baru : " << newHarga << endl;
                    ketemu = true;
                    break; // Break loop child
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                }
            }
            if (ketemu)
            {
                break; // Break loop parent jika sudah ketemu di dalam
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
            }
        }
        if (!ketemu)
        {
            cout << "Child dengan ID " << IDCari << " tidak ditemukan di parent manapun." << endl;
        }
    }
}

// operasi print
void printStrukturMLL(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << indexParent << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;

            // print list anak dari node parentnya
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            if (nodeBantuChild == NULL)
            {
                cout << "  (tidak ada child)" << endl;
            }
            else
            {
                int indexChild = 1;
                while (nodeBantuChild != NULL)
                {
                    cout << "  - Child " << indexChild << " :" << endl;
                    cout << "      ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "      Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "      Harga : " << nodeBantuChild->isidata.harga << endl;
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            indexParent++;
        }
    }
}

void printListInduk(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk Kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int index = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << index << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            index++;
        }
    }
}

void printListAnak(listInduk &LInduk, NodeParent nodeInduk)
{
    if (isEmptyInduk(LInduk) == true || nodeInduk == NULL)
    {
        cout << "List induk kosong atau node induk tidak valid!" << endl;
    }
    else
    {
        NodeChild nodeBantuChild = nodeInduk->L_Anak.first;
        if (nodeBantuChild == NULL)
        {
            cout << "node parent " << nodeInduk->isidata.namaKategori << " tidak memiliki list anak!" << endl;
        }
        else
        {
            cout << "=== List Anak Node Parent " << nodeInduk->isidata.namaKategori << " ===" << endl;
            int index = 1;
            while (nodeBantuChild != NULL)
            {
                cout << "Child " << index << " :" << endl;
                cout << "ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                cout << "---------------------------" << endl;
                nodeBantuChild = nodeBantuChild->next;
                index++;
            }
        }
    }
}

// operasi hapus list
void hapusListInduk(listInduk &LInduk)
{
    NodeParent nodeBantu = LInduk.first;
    while (nodeBantu != NULL)
    {
        NodeParent nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        // panggil prosedur hapusListAnak() untuk menghapus child-child nya
        hapusListAnak(nodeHapus->L_Anak);
        dealokasiNodeParent(nodeHapus);
    }
    LInduk.first = LInduk.last = NULL;
}

void hapusListAnak(listAnak &LAnak)
{
    NodeChild nodeBantu = LAnak.first;
    while (nodeBantu != NULL)
    {
        NodeChild nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        dealokasiNodeChild(nodeHapus);
    }
    LAnak.first = LAnak.last = NULL;
}
```

penjelasan singkat guided 2

File implementasi MLL berisi definisi fungsi-fungsi yang telah dideklarasikan pada mll.h. Fungsi isEmpty() dan createList() digunakan untuk memeriksa dan membuat list kosong, sedangkan alokasiNodeParent() dan alokasiNodeChild() digunakan untuk membuat node baru beserta pengisian datanya. Fungsi insert dan delete pada parent maupun child bekerja dengan mengatur pointer next dan prev, dengan penanganan khusus ketika list kosong atau hanya berisi satu elemen. Pada penghapusan parent, seluruh anaknya ikut dihapus menggunakan hapusListAnak().

Selain itu, terdapat fungsi findParentByID() dan findChildByID() untuk mencari data berdasarkan ID beserta posisinya, serta updateDataParentByID() dan updateDataChildByID() untuk mengubah data. Fungsi printStrukturMLL(), printListInduk(), dan printListAnak() digunakan untuk menampilkan isi list, sedangkan hapusListInduk() dan hapusListAnak() digunakan untuk menghapus seluruh node dan mengembalikan memorinya.

### 3. Main BST

```C++
#include "mll.h"
#include <iostream>

using namespace std;

int main()
{
    // 1. Inisialisasi List
    listInduk L;
    createListInduk(L);
    cout << "=== MENU RESTORAN DIBUAT ===" << endl
         << endl;

    // 2. Membuat Data Parent (Kategori Makanan)
    // Kita simpan pointer-nya agar mudah memasukkan anak nanti
    NodeParent Kat1 = alokasiNodeParent("K01", "Makanan Berat");
    insertFirstParent(L, Kat1);

    NodeParent Kat2 = alokasiNodeParent("K02", "Minuman");
    insertAfterParent(L, Kat2, Kat1);

    NodeParent Kat3 = alokasiNodeParent("K03", "Dessert");
    insertLastParent(L, Kat3);

    cout << endl;

    // 3. Memasukkan Data Child (Menu Makanan) ke Kategori Tertentu

    // --> Isi Kategori Makanan Berat (K01)
    NodeChild Mkn1 = alokasiNodeChild("M01", "Nasi Goreng Spesial", 25000);
    insertFirstChild(Kat1->L_Anak, Mkn1);

    NodeChild Mkn2 = alokasiNodeChild("M02", "Ayam Bakar Madu", 30000);
    insertLastChild(Kat1->L_Anak, Mkn2);

    // --> Isi Kategori Minuman (K02)
    NodeChild Min1 = alokasiNodeChild("D01", "Es Teh Manis", 5000);
    insertLastChild(Kat2->L_Anak, Min1);

    NodeChild Min2 = alokasiNodeChild("D02", "Jus Alpukat", 15000);
    insertFirstChild(Kat2->L_Anak, Min2);

    // --> Isi Kategori Dessert (K03)
    NodeChild Des1 = alokasiNodeChild("S01", "Puding Coklat", 10000);
    insertLastChild(Kat3->L_Anak, Des1);
    cout << endl;

    cout << "=== TAMPILAN AWAL MENU ===" << endl;
    printStrukturMLL(L);
    cout << endl;

    // 4. Test Pencarian (Find)
    cout << "=== TEST PENCARIAN ===" << endl;
    findParentByID(L, "K02"); // Cari Kategori Minuman
    cout << "---------------------------" << endl;
    findChildByID(L, "M01"); // Cari Nasi Goreng
    cout << "---------------------------" << endl;
    findChildByID(L, "X99"); // Cari data ngawur (harus not found)
    cout << "---------------------------" << endl;
    cout << endl;

    // 5. Test Update Data
    cout << "=== TEST UPDATE ===" << endl;
    // Update Nama Kategori (Parent)
    // Mengubah "Dessert" menjadi "Makanan Penutup"
    updateDataParentByID(L, "K03", "Makanan Penutup");
    cout << "---------------------------" << endl;

    // Update Data Makanan (Child)
    // Mengubah "Nasi Goreng Spesial" jadi "Nasgor Gila", harga naik jadi 28000
    updateDataChildByID(L, "M01", "Nasgor Gila", 28000);
    cout << "---------------------------" << endl;

    cout << "\n=== SETELAH UPDATE ===" << endl;
    // Kita cek apakah data berubah
    printListInduk(L); // Cek nama kategori saja
    cout << endl;
    printListAnak(L, Kat1); // Cek list anak di kategori 1
    cout << endl;

    // 6. Test Penghapusan (Delete)
    cout << "=== TEST DELETE ===" << endl;

    // Hapus Child: Hapus Jus Alpukat (D02) dari Minuman
    cout << "> Menghapus Child D02..." << endl;
    deleteFirstChild(Kat2->L_Anak);

    // Hapus Parent: Hapus Kategori Dessert/Makanan Penutup (K03)
    // DeleteLastParent akan menghapus elemen terakhir (K03)
    cout << "> Menghapus Parent Terakhir (K03)..." << endl;
    deleteLastParent(L);

    cout << "\n=== TAMPILAN AKHIR MENU ===" << endl;
    printStrukturMLL(L);

    return 0;
}
```

penjelasan singkat guided 3

File main.cpp digunakan sebagai program utama untuk menjalankan dan menguji fungsi-fungsi MLL. Program diawali dengan membuat list induk kosong, kemudian menambahkan tiga kategori makanan, yaitu Makanan Berat, Minuman, dan Dessert. Setelah itu, program memasukkan data menu makanan ke dalam list anak pada masing-masing kategori menggunakan insertFirstChild() dan insertLastChild().

Program juga menguji pencarian data menggunakan findParentByID() dan findChildByID(), pengubahan data menggunakan updateDataParentByID() dan updateDataChildByID(), serta penghapusan data menggunakan deleteFirstChild() dan deleteLastParent(). Hasil dari setiap proses ditampilkan menggunakan printStrukturMLL() sehingga perubahan pada struktur MLL dapat diamati.

## Unguided

### 1. Multi Linked List

#### Header MLL
```C++
/*file : multilist .h*/
/* contoh ADT list berkait dengan representasi fisik pointer*/
/* representasi address dengan pointer*/
/* info tipe adalah integer */
#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED
#define Nil NULL
typedef int infotypeanak;
typedef int infotypeinduk;
typedef struct elemen_list_induk *address;
typedef struct elemen_list_anak *address_anak;
struct elemen_list_anak{
/* struct ini untuk menyimpan elemen anak dan pointer penunjuk
elemen tetangganya */
    infotypeanak info;
    address_anak next;
    address_anak prev;
};
struct listanak {
/* struct ini digunakan untuk menyimpan list anak itu sendiri */
    address_anak first;
    address_anak last;
};
struct elemen_list_induk{
/* struct ini untuk menyimpan elemen induk dan pointer penunjuk
elemen tetangganya */
    infotypeanak info;
    listanak lanak;
    address next;
    address prev;
};
struct listinduk {
/* struct ini digunakan untuk menyimpan list induk itu sendiri */
    address first;
    address last;
};

/********* pengecekan apakah list kosong ***********/
bool ListEmpty(listinduk L);
/*mengembalikan nilai true jika list induk kosong*/
bool ListEmptyAnak(listanak L);
/*mengembalikan nilai true jika list anak kosong*/

/********* pembuatan list kosong *********/
void CreateList(listinduk &L);
/* I.S. sembarang
F.S. terbentuk list induk kosong*/
void CreateListAnak(listanak &L);
/* I.S. sembarang
F.S. terbentuk list anak kosong*/

/********* manajemen memori *********/
address alokasi(infotypeinduk P);
/* mengirimkan address dari alokasi sebuah elemen induk
jika alokasi berhasil, maka nilai address tidak Nil dan jika gagal
nilai address Nil */
address_anak alokasiAnak(infotypeanak P);
/* mengirimkan address dari alokasi sebuah elemen anak
jika alokasi berhasil, maka nilai address tidak Nil dan jika gagal
nilai address_anak Nil */
void dealokasi(address P);
/* I.S. P terdefinisi
F.S. memori yang digunakan P dikembalikan ke sistem */
void dealokasiAnak(address_anak P);
/* I.S. P terdefinisi
F.S. memori yang digunakan P dikembalikan ke sistem */

/********* pencarian sebuah elemen list *********/
address findElm(listinduk L, infotypeinduk X);
/* mencari apakah ada elemen list dengan P→info = X
jika ada, mengembalikan address elemen tab tsb, dan Nil jika sebaliknya*/
address_anak findElm(listanak Lanak, infotypeanak X);
/* mencari apakah ada elemen list dengan P→info = X
jika ada, mengembalikan address elemen tab tsb, dan Nil jika sebaliknya*/
bool fFindElm(listinduk L, address P);
/* mencari apakah ada elemen list dengan alamat P
mengembalikan true jika ada dan false jika tidak ada */
bool fFindElmanak(listanak Lanak, address_anak P);
/* mencari apakah ada elemen list dengan alamat P
mengembalikan true jika ada dan false jika tidak ada */
address findBefore(listinduk L, address P);
/* mengembalikan address elemen sebelum P
jika P berada pada awal list, maka mengembalikan nilai Nil */
address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P);
/* mengembalikan address elemen sebelum P dimana P→info = X
jika P berada pada awal list, maka mengembalikan nilai Nil */

/********* penambahan elemen **********/
void insertFirst(listinduk &L, address P);
/* I.S. sembarang, P sudah dialokasikan
F.S. menempatkan elemen beralamat P pada awal list */
void insertAfter(listinduk &L, address P, address Prec);
/* I.S. sembarang, P dan Prec alamt salah satu elemen list
F.S. menempatkan elemen beralamat P sesudah elemen beralamat Prec */
void insertLast(listinduk &L, address P);
/* I.S. sembarang, P sudah dialokasikan
F.S. menempatkan elemen beralamat P pada akhir list */
void insertFirstAnak(listanak &L, address_anak P);
/* I.S. sembarang, P sudah dialokasikan
F.S. menempatkan elemen beralamat P pada awal list */
void insertAfterAnak(listanak &L, address_anak P, address_anak Prec);
/* I.S. sembarang, P dan Prec alamt salah satu elemen list
F.S. menempatkan elemen beralamat P sesudah elemen beralamat Prec */
void insertLastAnak(listanak &L, address_anak P);
/* I.S. sembarang, P sudah dialokasikan
F.S. menempatkan elemen beralamat P pada akhir list */

/********* penghapusan sebuah elemen *********/
void delFirst(listinduk &L, address &P);
/* I.S. list tidak kosong
F.S. adalah alamat dari alamat elemen pertama list
sebelum elemen pertama list dihapus
elemen pertama list hilang dan list mungkin menjadi kosong
first elemen yang baru adalah successor first elemen yang lama */
void delLast(listinduk &L, address &P);
/* I.S. list tidak kosong
F.S. adalah alamat dari alamat elemen terakhir list
sebelum elemen terakhir list dihapus
elemen terakhir list hilang dan list mungkin menjadi kosong
last elemen yang baru adalah successor last elemen yang lama */
void delAfter(listinduk &L, address &P, address Prec);
/* I.S. list tidak kosng, Prec alamat salah satu elemen list
F.S. P adalah alamatdari Prec→next, menghapus Prec→next dari list */
void delP (listinduk &L, infotypeinduk X);
/* I.S. sembarang
F.S. jika ada elemen list dengan alamat P, dimana P→info = X,
maka P dihapus dan P di-dealokasi,
jika tidak ada maka list tetap list mungkin akan menjadi kosong
karena penghapusan */
void delFirstAnak(listanak &L, address_anak &P);
/* I.S. list tidak kosong
F.S. adalah alamat dari alamat elemen pertama list
sebelum elemen pertama list dihapus
elemen pertama list hilang dan list mungkin menjadi kosong
first elemen yang baru adalah successor first elemen yang lama */
void delLastAnak(listanak &L, address_anak &P);
/* I.S. list tidak kosong
F.S. adalah alamat dari alamat elemen terakhir list
sebelum elemen terakhir list dihapus
elemen terakhir list hilang dan list mungkin menjadi kosong
last elemen yang baru adalah successor last elemen yang lama */
void delAfterAnak(listanak &L, address_anak &P, address_anak Prec);
/* I.S. list tidak kosng, Prec alamat salah satu elemen list
F.S. P adalah alamatdari Prec→next, menghapus Prec→next dari list */
void delPAnak (listanak &L, infotypeanak X);
/* I.S. sembarang
F.S. jika ada elemen list dengan alamat P, dimana P→info = X,
maka P dihapus dan P di-dealokasi,
jika tidak ada maka list tetap list mungkin akan menjadi kosong
karena penghapusan */

/********** proses semau elemen list *********/
void printInfo(listinduk L);
/* I.S. list mungkin kosong
F.S. jika list tidak kosong menampilkan semua info yang ada pada list*/
int nbList(listinduk L);
/* mengembalikan jumlah elemen pada list */
void printInfoAnak(listanak Lanak);
/* I.S. list mungkin kosong
F.S. jika list tidak kosong menampilkan semua info yang ada pada list*/
int nbListAnak(listanak Lanak);
/* mengembalikan jumlah elemen pada list anak */

/********** proses terhadap list **********/
void delAll(listinduk &L);
/* menghapus semua elemen list dan semua elemen di-dealokasi */
#endif
```

#### Code Utama MLL

```C++
#include "multilist.h"
using namespace std;

bool ListEmpty(listinduk L) {
    return L.first == Nil;
}

bool ListEmptyAnak(listanak L) {
    return L.first == Nil;
}

void CreateList(listinduk &L) {
    L.first = Nil;
    L.last = Nil;
}

void CreateListAnak(listanak &L) {
    L.first = Nil;
    L.last = Nil;
}

address alokasi(infotypeinduk P) {
    address Q = new elemen_list_induk;

    if (Q != Nil) {
        Q->info = P;
        Q->next = Nil;
        Q->prev = Nil;
        CreateListAnak(Q->lanak);
    }

    return Q;
}

address_anak alokasiAnak(infotypeanak P) {
    address_anak Q = new elemen_list_anak;

    if (Q != Nil) {
        Q->info = P;
        Q->next = Nil;
        Q->prev = Nil;
    }

    return Q;
}

void dealokasi(address P) {
    if (P != Nil) {
        while (!ListEmptyAnak(P->lanak)) {
            address_anak Q;
            delFirstAnak(P->lanak, Q);
            dealokasiAnak(Q);
        }

        delete P;
    }
}

void dealokasiAnak(address_anak P) {
    if (P != Nil) {
        delete P;
    }
}

address findElm(listinduk L, infotypeinduk X) {
    address P = L.first;

    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }

    return Nil;
}

address_anak findElm(listanak Lanak, infotypeanak X) {
    address_anak P = Lanak.first;

    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }

    return Nil;
}

bool fFindElm(listinduk L, address P) {
    address Q = L.first;

    while (Q != Nil) {
        if (Q == P) {
            return true;
        }
        Q = Q->next;
    }

    return false;
}

bool fFindElmanak(listanak Lanak, address_anak P) {
    address_anak Q = Lanak.first;

    while (Q != Nil) {
        if (Q == P) {
            return true;
        }
        Q = Q->next;
    }

    return false;
}

address findBefore(listinduk L, address P) {
    if (P == Nil || P == L.first) {
        return Nil;
    }

    address Q = L.first;

    while (Q != Nil && Q->next != P) {
        Q = Q->next;
    }

    return Q;
}

address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P) {
    (void) X;

    if (P == Nil || P == Lanak.first) {
        return Nil;
    }

    address_anak Q = Lanak.first;

    while (Q != Nil && Q->next != P) {
        Q = Q->next;
    }

    return Q;
}

void insertFirst(listinduk &L, address P) {
    if (P != Nil) {
        P->prev = Nil;
        P->next = L.first;

        if (ListEmpty(L)) {
            L.last = P;
        } else {
            L.first->prev = P;
        }

        L.first = P;
    }
}

void insertAfter(listinduk &L, address P, address Prec) {
    if (P != Nil && Prec != Nil && fFindElm(L, Prec)) {
        P->prev = Prec;
        P->next = Prec->next;

        if (Prec->next != Nil) {
            Prec->next->prev = P;
        } else {
            L.last = P;
        }

        Prec->next = P;
    }
}

void insertLast(listinduk &L, address P) {
    if (P != Nil) {
        P->next = Nil;
        P->prev = L.last;

        if (ListEmpty(L)) {
            L.first = P;
        } else {
            L.last->next = P;
        }

        L.last = P;
    }
}

void insertFirstAnak(listanak &L, address_anak P) {
    if (P != Nil) {
        P->prev = Nil;
        P->next = L.first;

        if (ListEmptyAnak(L)) {
            L.last = P;
        } else {
            L.first->prev = P;
        }

        L.first = P;
    }
}

void insertAfterAnak(listanak &L, address_anak P, address_anak Prec) {
    if (P != Nil && Prec != Nil && fFindElmanak(L, Prec)) {
        P->prev = Prec;
        P->next = Prec->next;

        if (Prec->next != Nil) {
            Prec->next->prev = P;
        } else {
            L.last = P;
        }

        Prec->next = P;
    }
}

void insertLastAnak(listanak &L, address_anak P) {
    if (P != Nil) {
        P->next = Nil;
        P->prev = L.last;

        if (ListEmptyAnak(L)) {
            L.first = P;
        } else {
            L.last->next = P;
        }

        L.last = P;
    }
}

void delFirst(listinduk &L, address &P) {
    if (!ListEmpty(L)) {
        P = L.first;

        L.first = P->next;

        if (L.first != Nil) {
            L.first->prev = Nil;
        } else {
            L.last = Nil;
        }

        P->next = Nil;
        P->prev = Nil;
    } else {
        P = Nil;
    }
}

void delLast(listinduk &L, address &P) {
    if (!ListEmpty(L)) {
        P = L.last;

        L.last = P->prev;

        if (L.last != Nil) {
            L.last->next = Nil;
        } else {
            L.first = Nil;
        }

        P->next = Nil;
        P->prev = Nil;
    } else {
        P = Nil;
    }
}

void delAfter(listinduk &L, address &P, address Prec) {
    P = Nil;

    if (Prec != Nil && Prec->next != Nil && fFindElm(L, Prec)) {
        P = Prec->next;

        Prec->next = P->next;

        if (P->next != Nil) {
            P->next->prev = Prec;
        } else {
            L.last = Prec;
        }

        P->next = Nil;
        P->prev = Nil;
    }
}

void delP(listinduk &L, infotypeinduk X) {
    address P = findElm(L, X);

    if (P != Nil) {
        if (P == L.first) {
            delFirst(L, P);
        } else if (P == L.last) {
            delLast(L, P);
        } else {
            address Prec = findBefore(L, P);
            delAfter(L, P, Prec);
        }

        dealokasi(P);
    }
}

void delFirstAnak(listanak &L, address_anak &P) {
    if (!ListEmptyAnak(L)) {
        P = L.first;

        L.first = P->next;

        if (L.first != Nil) {
            L.first->prev = Nil;
        } else {
            L.last = Nil;
        }

        P->next = Nil;
        P->prev = Nil;
    } else {
        P = Nil;
    }
}

void delLastAnak(listanak &L, address_anak &P) {
    if (!ListEmptyAnak(L)) {
        P = L.last;

        L.last = P->prev;

        if (L.last != Nil) {
            L.last->next = Nil;
        } else {
            L.first = Nil;
        }

        P->next = Nil;
        P->prev = Nil;
    } else {
        P = Nil;
    }
}

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec) {
    P = Nil;

    if (Prec != Nil && Prec->next != Nil && fFindElmanak(L, Prec)) {
        P = Prec->next;

        Prec->next = P->next;

        if (P->next != Nil) {
            P->next->prev = Prec;
        } else {
            L.last = Prec;
        }

        P->next = Nil;
        P->prev = Nil;
    }
}

void delPAnak(listanak &L, infotypeanak X) {
    address_anak P = findElm(L, X);

    if (P != Nil) {
        if (P == L.first) {
            delFirstAnak(L, P);
        } else if (P == L.last) {
            delLastAnak(L, P);
        } else {
            address_anak Prec = findBeforeAnak(L, 0, P);
            delAfterAnak(L, P, Prec);
        }

        dealokasiAnak(P);
    }
}

void printInfo(listinduk L) {
    address P = L.first;

    if (ListEmpty(L)) {
        cout << "List induk kosong." << endl;
    } else {
        while (P != Nil) {
            cout << P->info << " ";
            P = P->next;
        }

        cout << endl;
    }
}

int nbList(listinduk L) {
    int jumlah = 0;
    address P = L.first;

    while (P != Nil) {
        jumlah++;
        P = P->next;
    }

    return jumlah;
}

void printInfoAnak(listanak Lanak) {
    address_anak P = Lanak.first;

    if (ListEmptyAnak(Lanak)) {
        cout << "List anak kosong." << endl;
    } else {
        while (P != Nil) {
            cout << P->info << " ";
            P = P->next;
        }

        cout << endl;
    }
}

int nbListAnak(listanak Lanak) {
    int jumlah = 0;
    address_anak P = Lanak.first;

    while (P != Nil) {
        jumlah++;
        P = P->next;
    }

    return jumlah;
}

void delAll(listinduk &L) {
    address P;

    while (!ListEmpty(L)) {
        delFirst(L, P);
        dealokasi(P);
    }
}
```

#### Main MLL
```C++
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
```


### Output Unguided 1 :

##### Output 1

![Screenshot Output Unguided 1_1](https://github.com/Jhnsonlry/109082500017_Johanson-Leeroy_Struktur-Data/blob/main/Modul%2013/SS/1-1.png)

![Screenshot Output Unguided 1_2](https://github.com/Jhnsonlry/109082500017_Johanson-Leeroy_Struktur-Data/blob/main/Modul%2013/SS/1-2.png)

penjelasan unguided 1

1. File Header MLL
File multilist.h berisi deklarasi struktur data dan fungsi-fungsi yang digunakan untuk mengelola Multi Linked List dengan info bertipe integer. Struktur elemen_list_anak memiliki info serta pointer next dan prev, sedangkan elemen_list_induk memiliki info, list anak (lanak), serta pointer next dan prev. File header juga mendeklarasikan fungsi untuk membuat list, alokasi dan dealokasi, pencarian elemen, penambahan dan penghapusan elemen induk maupun anak, menampilkan data, menghitung jumlah elemen, serta menghapus seluruh list.

2. File Implementasi MLL
File implementasi berisi definisi dari seluruh fungsi yang telah dideklarasikan pada file header. Fungsi alokasi() dan alokasiAnak() digunakan untuk membuat node baru, sedangkan insertFirst(), insertAfter(), dan insertLast() beserta versi anaknya digunakan untuk menambahkan node ke dalam list. Untuk penghapusan, terdapat delFirst(), delAfter(), delLast(), dan delP() yang mengatur ulang pointer sebelum node dihapus.

Selain itu, fungsi findElm(), fFindElm(), findBefore(), dan findBeforeAnak() digunakan untuk mencari elemen atau alamat elemen sebelumnya. Fungsi printInfo() dan printInfoAnak() menampilkan isi list, nbList() dan nbListAnak() menghitung jumlah elemen, dan delAll() menghapus seluruh elemen induk beserta anak-anaknya.

3. File Main MLL
File main.cpp digunakan untuk menjalankan dan menguji seluruh fungsi yang telah dibuat. Program diawali dengan membuat list induk kosong, kemudian menambahkan elemen induk 10, 30, dan 20 menggunakan insertFirst(), insertAfter(), dan insertLast(). Setelah itu, program menambahkan elemen anak pada induk 10 dan induk 30, lalu menampilkan isi dan jumlahnya.

Selanjutnya, program menguji pencarian elemen dan elemen sebelumnya, penghapusan elemen anak menggunakan delPAnak() dan delFirstAnak(), serta penghapusan elemen induk menggunakan delP(), delAfter(), dan delLast(). Pada bagian akhir, program menguji delAll() untuk menghapus seluruh isi list sehingga list kembali kosong.

### 2. Circular List

#### Header Circular List
```C++
#ifndef CIRCULARLIST_H_INCLUDED
#define CIRCULARLIST_H_INCLUDED
#define Nil NULL
#include <iostream>

using namespace std;

struct Mahasiswa
{
    string NIM;
    string nama;
    char jenisKelamin;
    float ipk;
};

typedef Mahasiswa infotype;
typedef struct ElmList *address;

struct KategoriMakanan
{
    string idKategori;
    string namaKategori;
};

struct ElmList
{
    infotype info;
    address next;
};

struct List
{
    address First;
};

void CreateList(List &L);
address alokasi(infotype x);
void dealokasi(address &P);
void insertFirst(List &L, address P);
void insertAfter(List &L, address Prec, address P);
void insertLast(List &L, address P);
void deleteFirst(List &L, address &P);
void deleteAfter(List &L, address Prec, address &P);
void deleteLast(List &L, address &P);
address findElm(List L, infotype x);
void printInfo(List L);

#endif
```

#### Code Utama Circular List

```C++
#include "circularlist.h"

void CreateList(List &L) {
    L.First = Nil;
}

address alokasi(infotype x) {
    address P = new ElmList;

    if (P != Nil) {
        P->info = x;
        P->next = Nil;
    }

    return P;
}

void dealokasi(address &P) {
    if (P != Nil) {
        delete P;
        P = Nil;
    }
}

void insertFirst(List &L, address P) {
    if (P != Nil) {
        if (L.First == Nil) {
            L.First = P;
            P->next = P;
        } else {
            address Q = L.First;

            while (Q->next != L.First) {
                Q = Q->next;
            }

            P->next = L.First;
            Q->next = P;
            L.First = P;
        }
    }
}

void insertAfter(List &L, address Prec, address P) {
    if (P != Nil && Prec != Nil && L.First != Nil) {
        address Q = L.First;

        bool ditemukan = false;

        do {
            if (Q == Prec) {
                ditemukan = true;
                break;
            }

            Q = Q->next;
        } while (Q != L.First);

        if (ditemukan) {
            P->next = Prec->next;
            Prec->next = P;
        }
    }
}

void insertLast(List &L, address P) {
    if (P != Nil) {
        if (L.First == Nil) {
            L.First = P;
            P->next = P;
        } else {
            address Q = L.First;

            while (Q->next != L.First) {
                Q = Q->next;
            }

            Q->next = P;
            P->next = L.First;
        }
    }
}

void deleteFirst(List &L, address &P) {
    if (L.First == Nil) {
        P = Nil;
    } else {
        P = L.First;

        if (L.First->next == L.First) {
            L.First = Nil;
        } else {
            address Q = L.First;

            while (Q->next != L.First) {
                Q = Q->next;
            }

            L.First = L.First->next;
            Q->next = L.First;
        }

        P->next = Nil;
        dealokasi(P);
    }
}

void deleteAfter(List &L, address Prec, address &P) {
    P = Nil;

    if (L.First != Nil && Prec != Nil) {
        address Q = L.First;
        bool ditemukan = false;

        do {
            if (Q == Prec) {
                ditemukan = true;
                break;
            }

            Q = Q->next;
        } while (Q != L.First);

        if (ditemukan) {
            P = Prec->next;

            if (P == Prec) {
                L.First = Nil;
            } else {
                Prec->next = P->next;

                if (P == L.First) {
                    L.First = P->next;

                    address Last = L.First;

                    while (Last->next != P) {
                        Last = Last->next;
                    }

                    Last->next = L.First;
                }
            }

            P->next = Nil;
            dealokasi(P);
        }
    }
}

void deleteLast(List &L, address &P) {
    if (L.First == Nil) {
        P = Nil;
    } else {
        address Q = L.First;

        if (Q->next == L.First) {
            P = L.First;
            L.First = Nil;
        } else {
            while (Q->next->next != L.First) {
                Q = Q->next;
            }

            P = Q->next;
            Q->next = L.First;
        }

        P->next = Nil;
        dealokasi(P);
    }
}

address findElm(List L, infotype x) {
    if (L.First == Nil) {
        return Nil;
    }

    address P = L.First;

    do {
        if (P->info.NIM == x.NIM) {
            return P;
        }

        P = P->next;
    } while (P != L.First);

    return Nil;
}

void printInfo(List L) {
    if (L.First == Nil) {
        cout << "List kosong." << endl;
    } else {
        address P = L.First;
        int nomor = 1;

        do {
            cout << "Nama   : " << P->info.nama << endl;
            cout << "NIM    : " << P->info.NIM << endl;
            cout << "L/P    : " << P->info.jenisKelamin << endl;
            cout << "IPK    : " << P->info.ipk << endl;
            cout << endl;
            P = P->next;
            nomor++;

        } while (P != L.First);
    }
}
```

#### Main Circular List
```C++
#include "circularlist.h"

address createData(string nama, string nim, char jenis_kelamin, float ipk)
{
/**
* PR : mengalokasikan sebuah elemen list dengan info dengan info sesuai input
* FS : address P menunjuk elemen dengan info sesuai input
*/
    infotype x;
    address P;
    x.nama = nama;
    x.NIM = nim;
    x.jenisKelamin = jenis_kelamin;
    x.ipk = ipk;
    P = alokasi(x);
    return P;
}

int main()
{
    List L, A, B, L2;
    address P1 = Nil;
    address P2 = Nil;
    infotype x;

    CreateList(L);

    cout<<"coba insert first, last, dan after"<<endl;
    P1 = createData("Danu", "04", 'l', 4.0);
    insertFirst(L,P1);
    P1 = createData("Fahmi", "06", 'l',3.45);
    insertLast(L,P1);
    P1 = createData("Bobi", "02", 'l',3.71);
    insertFirst(L,P1);
    P1 = createData("Ali", "01", 'l', 3.3);
    insertFirst(L,P1);
    P1 = createData("Gita", "07", 'p', 3.75);
    insertLast(L,P1);

    x.NIM = "07";
    P1 = findElm(L,x);
    P2 = createData("Cindi", "03", 'p', 3.5);
    insertAfter(L, P1, P2);

    x.NIM = "02";
    P1 = findElm(L,x);
    P2 = createData("Hilmi", "08", 'p', 3.3);
    insertAfter(L, P1, P2);

    x.NIM = "04";
    P1 = findElm(L,x);
    P2 = createData("Eli", "05", 'p', 3.4);
    insertAfter(L, P1, P2);
    
    printInfo(L);
    return 0;
}
```

### Output Unguided 2 :

##### Output 2

![Screenshot Output Unguided 2_1](https://github.com/Jhnsonlry/109082500017_Johanson-Leeroy_Struktur-Data/blob/main/Modul%2013/SS/2-1.png)

penjelasan unguided 2

1. File Header Circular List
File circularlist.h berisi deklarasi struktur data dan fungsi untuk mengelola Circular Linked List. Struktur Mahasiswa digunakan untuk menyimpan NIM, nama, jenis kelamin, dan IPK. Struktur ElmList memiliki info dan pointer next, sedangkan struktur List memiliki pointer First yang menunjuk ke elemen pertama.

2. File Implementasi Circular List
File implementasi berisi definisi fungsi-fungsi pada header. Pada insertFirst() dan insertLast(), jika list kosong maka elemen baru menunjuk ke dirinya sendiri, sedangkan jika tidak kosong maka pointer next elemen terakhir diarahkan ke elemen pertama. Fungsi insertAfter() menyisipkan elemen setelah elemen tertentu, sedangkan deleteFirst(), deleteAfter(), dan deleteLast() menghapus elemen dengan tetap menjaga sifat sirkular list.

Fungsi findElm() mencari data mahasiswa berdasarkan NIM, sedangkan printInfo() menampilkan seluruh data menggunakan perulangan do-while yang berhenti ketika pointer kembali ke elemen pertama.

3. File Main Circular List
File main.cpp digunakan untuk menguji fungsi-fungsi pada Circular List. Fungsi createData() digunakan untuk mengalokasikan elemen mahasiswa dengan data sesuai input. Program kemudian menambahkan beberapa data menggunakan insertFirst() dan insertLast(), lalu menyisipkan data lain setelah NIM tertentu yang dicari menggunakan findElm() dan insertAfter(). Hasil akhirnya ditampilkan menggunakan printInfo().

## Kesimpulan

Pada praktikum kali ini saya mempelajari mengenai struktur data Multi Linked List (MLL) menggunakan bahasa pemrograman C++. Saya mempelajari cara membuat list induk dan list anak, menambahkan data pada awal, tengah, dan akhir list, serta menghapus data beserta anak-anaknya. Selain itu, saya juga memahami cara mencari dan mengubah data berdasarkan ID, serta menampilkan struktur list induk beserta list anaknya. Saya juga mempelajari Circular Linked List yang node terakhirnya terhubung kembali ke node pertama.

Melalui praktikum ini, saya juga mempelajari penggunaan pointer next dan prev untuk menghubungkan antar node, penanganan kasus khusus seperti list kosong dan list satu elemen, serta pentingnya dealokasi memori saat menghapus node. Dari praktikum ini, saya menjadi lebih memahami konsep Multi Linked List, hubungan antara data induk dan anak, serta penerapan pointer dalam pengelolaan data pada struktur linked list.
...

## Referensi

[1] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: UNIVERSTAS ISLAM NEGERI SUMATERA UTARA MEDAN.
<br>[2] Indahyati, Uce., Rahmawati Yunianita. (2020). "BUKU AJAR ALGORITMA DAN PEMROGRAMAN DALAM BAHASA C++". Sidoarjo: Umsida Press. Diakses pada 10 Maret 2024 melalui https://doi.org/10.21070/2020/978-623-6833-67-4.
<br>...
