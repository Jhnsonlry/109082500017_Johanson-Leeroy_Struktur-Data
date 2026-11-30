# <h1 align="center">Laporan Praktikum Modul 10 - BST</h1>

<p align="center">Johanson Leeroy - 109082500017</p>

## Dasar Teori

### A. Binary Search Tree (BST)
Binary Search Tree (BST) adalah salah satu struktur data non-linear berbentuk tree yang digunakan untuk menyimpan data secara terurut. BST memiliki aturan bahwa nilai pada node sebelah kiri harus lebih kecil dari nilai node saat ini, sedangkan nilai pada node sebelah kanan harus lebih besar dari nilai node saat ini.

Setiap node pada BST memiliki tiga bagian utama, yaitu info untuk menyimpan data, left untuk menunjuk ke node anak sebelah kiri, dan right untuk menunjuk ke node anak sebelah kanan. Node paling atas disebut root, sedangkan node yang tidak memiliki anak disebut leaf.

BST memiliki beberapa operasi utama, yaitu:
1. insertNode() untuk menambahkan node baru ke dalam tree.
2. findNode() untuk mencari data tertentu di dalam tree.
3. printInorder() untuk menampilkan data dengan urutan kiri, root, dan kanan.
4. printPreorder() untuk menampilkan data dengan urutan root, kiri, dan kanan.
5. printPostorder() untuk menampilkan data dengan urutan kiri, kanan, dan root.
6. hitungJumlahNode() untuk menghitung jumlah seluruh node dalam tree.
7. hitungTotalInfo() untuk menghitung total nilai dari seluruh node.
8. hitungKedalaman() untuk menghitung kedalaman maksimum tree.
Pada implementasinya, BST menggunakan konsep rekursif untuk melakukan berbagai operasi, seperti penambahan data, traversal, dan perhitungan jumlah node. Dengan struktur ini, pencarian dan pengelolaan data dapat dilakukan dengan mengikuti aturan perbandingan nilai pada setiap node.

## Guided 1

### 1. Header BST

```C++
#ifndef BST_H
#define BST_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef struct BST *node;

struct BST
{
    int angka;
    node left, right;
};

typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);
#endif
```

penjelasan singkat guided 1

File bst.h berisi deklarasi struktur data dan fungsi-fungsi yang digunakan untuk mengelola Binary Search Tree (BST). Struktur BST memiliki atribut angka untuk menyimpan data bertipe integer, serta left dan right sebagai pointer yang menunjuk ke node anak kiri dan kanan. Header ini juga mendeklarasikan berbagai fungsi untuk membuat tree, menambahkan node, mencari data, melakukan traversal, menghapus node, serta menghitung jumlah node dan tinggi tree.

### 2. Code Utama BST

```C++
#include "bst.h"
#include <iostream>

using namespace std;
// NOTE : parameter tree disini maksudnya merujuk ke node; baik itu node root atau node lain dari tree

bool isEmpty(BinTree tree)
{
    if (tree == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createTree(BinTree &tree)
{
    tree = Nil;
}

node alokasi(int angkaInput)
{
    node nodeBaru = new BST;
    nodeBaru->angka = angkaInput;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (tree == Nil)
    {
        tree = nodeBaru;
        cout << "Node " << nodeBaru->angka << " berhasil ditambahkan ke dalam tree!" << endl;
        return;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    if (isEmpty(tree) == true)
    {
        cout << "Tree kosong!" << endl;
    }
    else
    {
        node nodeBantu = tree;
        node parent = Nil;
        bool ketemu = false;
        while (nodeBantu != Nil)
        {
            if (angkaCari < nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->left;
            }
            else if (angkaCari > nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->right;
            }
            else if (angkaCari == nodeBantu->angka)
            {
                ketemu = true;
                break;
            }
        }
        if (ketemu == false)
        {
            cout << "Data tidak ditemukan" << endl;
        }
        else if (ketemu == true)
        {
            cout << "Data ditemukan didalam tree!" << endl;
            cout << "Data Angka : " << nodeBantu->angka << endl;

            // menampilkan parentnya & pengecekan sibling
            node sibling = Nil;
            if (parent != Nil)
            {
                cout << "Parent : " << parent->angka << endl;
                if (parent->left == nodeBantu)
                {
                    sibling = parent->right;
                }
                else if (parent->right == nodeBantu)
                {
                    sibling = parent->left;
                }
            }
            else
            {
                cout << "Parent : - (node root)" << endl;
            }

            // menampilkan siblingnya
            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->angka << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            // menampilkan childnya
            if (nodeBantu->left != Nil)
            {
                cout << "Child kiri : " << nodeBantu->left->angka << endl;
            }
            else if (nodeBantu->left == Nil)
            {
                cout << "Child kiri : -" << endl;
            }
            if (nodeBantu->right != Nil)
            {
                cout << "Child kanan : " << nodeBantu->right->angka << endl;
            }
            else if (nodeBantu->right == Nil)
            {
                cout << "Child kanan : -" << endl;
            }
        }
    }
}

void preOrder(BinTree tree)
{ // tengah - kiri - kanan atau root - child kiri - child kanan
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{ // kiri - tengah - kanan atau child kiri - root - child kanan
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{ // kiri - kanan - tengah atau child kiri - child kanan - root
    if (tree == Nil)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == Nil)
    {
        return false; // data tidak ditemukan di subtree ini
    }
    else
    {
        if (angka < tree->angka)
        {
            return deleteNode(tree->left, angka);
        }
        else if (angka > tree->angka)
        {
            return deleteNode(tree->right, angka);
        }
        else
        {
            // jika node yang mau dihapus ditemukan
            // Case 1 : node yang mau dihapus adalah leaf
            if (tree->left == Nil && tree->right == Nil)
            {
                node tmp = tree;
                tree = Nil;
                dealokasi(tmp);
            }
            // Case 2 : node yang mau dihapus hanya punya right child
            else if (tree->left == Nil)
            {
                node tmp = tree;
                tree = tree->right;
                dealokasi(tmp);
            }
            // Case 3 : node yang mau dihapus hanya punya left child
            else if (tree->right == Nil)
            {
                node tmp = tree;
                tree = tree->left;
                dealokasi(tmp);
            }
            // Case 4 : jika node yang mau dihapus punya dua child, maka ambil mostleft dari subtree kanan untuk menggantikan node yang mau dihapus
            else
            {
                // mostleft dari subtree kanan = node successor (node penerus)
                node successor = mostLeft(tree->right);
                // salin data successor ke node saat ini
                tree->angka = successor->angka;
                // hapus successor pada subtree kanan
                return deleteNode(tree->right, successor->angka);
            }
            return true; // berhasil dihapus
        }
    }
}

node mostRight(BinTree tree)
{
    while (tree->right != Nil)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    while (tree->left != Nil)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (tree == Nil)
    {
        return;
    }
    else
    {
        deleteTree(tree->left);
        deleteTree(tree->right);
        dealokasi(tree);
        tree = Nil;
    }
}

int size(BinTree tree)
{ // mengembalikan jumlah semua node
    if (isEmpty(tree) == true)
    {
        return 0;
    }
    else
    {
        return 1 + size(tree->left) + size(tree->right);
    }
    cout << endl;
}

int height(BinTree tree)
{ // mengembalikan jumlah level tree
    if (isEmpty(tree) == true)
    {
        return -1; // tree kosong jika height = -1
    }
    else
    {
        int hl = height(tree->left);
        int hr = height(tree->right);
        int maxHeight;
        if (hl > hr)
        {
            maxHeight = hl;
        }
        else
        {
            maxHeight = hr;
        }
        return 1 + maxHeight;
    }
    cout << endl;
}
```

penjelasan singkat guided 2

File implementasi BST berisi definisi fungsi-fungsi yang telah dideklarasikan pada bst.h. Fungsi isEmpty() digunakan untuk memeriksa apakah tree kosong, sedangkan alokasi() digunakan untuk membuat node baru dan mengisi nilai info. Fungsi insertNode() digunakan untuk menambahkan data ke dalam BST berdasarkan aturan nilai yang lebih kecil ditempatkan di sebelah kiri dan nilai yang lebih besar ditempatkan di sebelah kanan.

Selain itu, terdapat fungsi findNode() untuk mencari data sekaligus menampilkan informasi parent, sibling, dan child dari node yang ditemukan. Fungsi printInorder(), printPreorder(), dan printPostorder() digunakan untuk menampilkan isi tree dengan urutan traversal yang berbeda.

Pada bagian akhir terdapat fungsi perhitungan menggunakan rekursif. Fungsi hitungJumlahNode() digunakan untuk menghitung seluruh node dalam tree, hitungTotalInfo() digunakan untuk menjumlahkan seluruh nilai info, dan hitungKedalaman() digunakan untuk mencari kedalaman maksimum tree dengan membandingkan kedalaman subtree kiri dan kanan.

### 3. Main BST

```C++
#include <iostream>
#include "bst.h"

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;

    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            cout << endl;
            break;

        case 2:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                if (deleteNode(tree, angka))
                {
                    cout << "Data " << angka << " berhasil dihapus!" << endl;
                }
                else
                {
                    cout << "Data " << angka << " tidak ditemukan!" << endl;
                }
            }
            cout << endl;
            break;

        case 3:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            cout << endl;
            break;

        case 4:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PreOrder : ";
                preOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 5:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "InOrder : ";
                inOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 6:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PostOrder : ";
                postOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 7:
            cout << "Size Tree = " << size(tree) << endl;
            cout << endl;
            break;

        case 8:
            cout << "Height Tree = " << height(tree) << endl;
            cout << endl;
            break;

        case 9:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostright : " << mostRight(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 10:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostleft : " << mostLeft(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 11:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                deleteTree(tree);
                cout << "Seluruh tree berhasil dihapus!" << endl;
            }
            cout << endl;
            break;

        case 0:
            cout << "Keluar dari program..." << endl;
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }

    } while (pilih != 0);

    return 0;
}
```

penjelasan singkat guided 3

File main.cpp digunakan sebagai program utama untuk menjalankan dan menguji fungsi-fungsi BST. Program diawali dengan membuat tree kosong, kemudian memasukkan beberapa data menggunakan fungsi insertNode(). Setelah itu, program menampilkan isi tree menggunakan traversal Inorder, Preorder, dan Postorder.

Program juga melakukan pengujian terhadap fungsi hitungKedalaman() untuk mengetahui kedalaman maksimum tree, hitungJumlahNode() untuk menghitung jumlah seluruh node, dan hitungTotalInfo() untuk menghitung total nilai dari seluruh node. Dengan program utama ini, dapat diketahui hasil dari setiap operasi yang telah dibuat pada implementasi BST.

## Unguided

### 1.

#### Header BST
```C++
#ifndef BST_H
#define BST_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef int infotype;
typedef struct BST *address;

struct BST
{
    infotype info;
    address left, right;
};

bool isEmpty(address root);
address alokasi(infotype x);
void insertNode(address &root, infotype x);
void findNode(infotype x, address root);
void printInorder(address root);
void printPreorder(address root);
void printPostorder(address root);
int hitungJumlahNode(address root);
int hitungTotalInfo(address root);
int hitungKedalaman(address root, int start);
#endif
```

#### Code Utama BST

```C++
#include "bstree.h"

bool isEmpty(address root)
{
    if (root == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

address alokasi(infotype x)
{
    address nodeBaru = new BST;
    nodeBaru->info = x;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void insertNode(address &root, infotype x)
{
    if (root == Nil)
    {
        root = alokasi(x);
        return;
    }
    else if (x < root->info)
    {
        insertNode(root->left, x);
    }
    else if (x > root->info)
    {
        insertNode(root->right, x);
    }
}

void findNode(infotype x, address root)
{
    if (isEmpty(root) == true)
    {
        cout << "Tree kosong!" << endl;
    }
    else
    {
        address nodeBantu = root;
        address parent = Nil;
        bool ketemu = false;
        while (nodeBantu != Nil)
        {
            if (x < nodeBantu->info)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->left;
            }
            else if (x > nodeBantu->info)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->right;
            }
            else if (x == nodeBantu->info)
            {
                ketemu = true;
                break;
            }
        }
        if (ketemu == false)
        {
            cout << "Data tidak ditemukan" << endl;
        }
        else if (ketemu == true)
        {
            cout << "Data ditemukan didalam tree!" << endl;
            cout << "Data Angka : " << nodeBantu->info << endl;

            // menampilkan parentnya & pengecekan sibling
            address sibling = Nil;
            if (parent != Nil)
            {
                cout << "Parent : " << parent->info << endl;
                if (parent->left == nodeBantu)
                {
                    sibling = parent->right;
                }
                else if (parent->right == nodeBantu)
                {
                    sibling = parent->left;
                }
            }
            else
            {
                cout << "Parent : - (node root)" << endl;
            }

            // menampilkan siblingnya
            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->info << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            // menampilkan childnya
            if (nodeBantu->left != Nil)
            {
                cout << "Child kiri : " << nodeBantu->left->info << endl;
            }
            else if (nodeBantu->left == Nil)
            {
                cout << "Child kiri : -" << endl;
            }
            if (nodeBantu->right != Nil)
            {
                cout << "Child kanan : " << nodeBantu->right->info << endl;
            }
            else if (nodeBantu->right == Nil)
            {
                cout << "Child kanan : -" << endl;
            }
        }
    }
}

void printInorder(address root)
{
    if (root== Nil)
    {
        return;
    }
    printInorder(root->left);
    cout << root->info << " - ";
    printInorder(root->right);
}

void printPreorder(address root)
{
    if (root == Nil)
    {
        return;
    }
    cout << root->info << " - ";
    printPreorder(root->left);
    printPreorder(root->right);
}

void printPostorder(address root)
{
    if (root == Nil)
    {
        return;
    }
    printPostorder(root->left);
    printPostorder(root->right);
    cout << root->info << " - ";
}

int hitungJumlahNode(address root)
{
    if (isEmpty(root) == true)
    {
        return 0;
    }
    else
    {
        return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
    }
    cout << endl;
}

int hitungTotalInfo(address root)
{
    if (root == Nil)
    {
        return 0;
    }
    else
    {
        return root->info
               + hitungTotalInfo(root->left)
               + hitungTotalInfo(root->right);
    }
}

int hitungKedalaman(address root, int start)
{
    if (isEmpty(root) == true)
    {
        return -1;
    }
    else
    {
        int hl = hitungKedalaman(root->left, start);
        int hr = hitungKedalaman(root->right, start);
        if (hl > hr)
        {
            start = hl;
        }
        else
        {
            start = hr;
        }
        return 1 + start;
    }
    cout << endl;
}
```

#### Main BST
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root,1);
    insertNode(root,2);
    insertNode(root,6);
    insertNode(root,4);
    insertNode(root,5);
    insertNode(root,3);
    insertNode(root,6);
    insertNode(root,7);
    printInorder(root);
    cout << endl;
    cout<<"kedalaman : "<<hitungKedalaman(root,0)<<endl;
    cout<<"jumlah Node : "<<hitungJumlahNode(root)<<endl;
    cout<<"total : "<<hitungTotalInfo(root)<<endl;
    cout << "Print Preorder : "<< endl;
    printPreorder(root);
    cout<<endl;
    cout << "Print Postorder : "<< endl;
    printPostorder(root);

    return 0;
}
```


### Output Unguided 1 :

##### Output 1

![Screenshot Output Unguided 1_1](https://github.com/Jhnsonlry/109082500017_Johanson-Leeroy_Struktur-Data/blob/main/Modul%2010/SS/1-1.png)

![Screenshot Output Unguided 1_2](https://github.com/Jhnsonlry/109082500017_Johanson-Leeroy_Struktur-Data/blob/main/Modul%2010/SS/1-2.png)

![Screenshot Output Unguided 1_3](https://github.com/Jhnsonlry/109082500017_Johanson-Leeroy_Struktur-Data/blob/main/Modul%2010/SS/1-3.png)

penjelasan unguided 1

1. File Header BST
File bstree.h berisi deklarasi struktur data dan fungsi-fungsi yang digunakan untuk mengelola Binary Search Tree. Struktur BST memiliki atribut info bertipe integer untuk menyimpan nilai data, serta pointer left dan right untuk menghubungkan node dengan anak kiri dan anak kanan. File header juga mendeklarasikan fungsi untuk memeriksa kondisi tree, membuat node baru, menambahkan data, mencari data, melakukan traversal, serta menghitung jumlah node, total nilai, dan kedalaman tree.

2. File Implementasi BST
File implementasi BST berisi definisi dari seluruh fungsi yang telah dideklarasikan pada file header. Fungsi alokasi() digunakan untuk membuat node baru, sedangkan insertNode() digunakan untuk memasukkan data ke dalam tree berdasarkan aturan BST. Fungsi findNode() digunakan untuk mencari nilai tertentu dan menampilkan informasi mengenai posisi node tersebut, seperti parent, sibling, dan child.
Selain itu, terdapat tiga fungsi traversal, yaitu printInorder(), printPreorder(), dan printPostorder() yang digunakan untuk menampilkan data berdasarkan urutan kunjungan node yang berbeda.

Pada bagian perhitungan, terdapat tiga fungsi rekursif. Fungsi hitungJumlahNode() digunakan untuk menghitung banyaknya node dalam tree dengan menjumlahkan node saat ini dan seluruh node pada subtree kiri maupun kanan. Fungsi hitungTotalInfo() digunakan untuk menjumlahkan seluruh nilai info pada setiap node. Sementara itu, fungsi hitungKedalaman() digunakan untuk menghitung kedalaman maksimum tree dengan membandingkan hasil kedalaman subtree kiri dan kanan, kemudian mengambil nilai yang lebih besar.

3. File Main BST
File main.cpp digunakan untuk menjalankan dan menguji seluruh fungsi yang telah dibuat pada implementasi BST. Program diawali dengan membuat root kosong, kemudian memasukkan beberapa nilai menggunakan fungsi insertNode(). Setelah seluruh data dimasukkan, program menampilkan isi tree menggunakan traversal Inorder.

Selanjutnya, program menguji fungsi hitungKedalaman() untuk mengetahui kedalaman tree, hitungJumlahNode() untuk menghitung jumlah node, dan hitungTotalInfo() untuk menghitung keseluruhan nilai data. Program juga menampilkan hasil traversal Preorder dan Postorder. Melalui pengujian ini, dapat diamati bagaimana proses penyimpanan data, traversal, serta perhitungan pada Binary Search Tree menggunakan rekursif.

## Kesimpulan

Pada praktikum kali ini saya mempelajari mengenai struktur data Binary Search Tree (BST) menggunakan bahasa pemrograman C++. Saya mempelajari cara membuat node, memasukkan data berdasarkan aturan BST, serta mencari data yang terdapat di dalam tree. Selain itu, saya juga memahami tiga jenis traversal, yaitu Inorder, Preorder, dan Postorder yang memiliki urutan kunjungan node berbeda.

Melalui praktikum ini, saya juga mempelajari penggunaan rekursif untuk menghitung jumlah seluruh node, menjumlahkan nilai dari setiap node, dan menentukan kedalaman maksimum tree. Dari praktikum ini, saya menjadi lebih memahami konsep Binary Search Tree, hubungan antara node menggunakan pointer, serta penerapan rekursif dalam proses pengelolaan dan perhitungan data pada struktur tree.
...

## Referensi

[1] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: UNIVERSTAS ISLAM NEGERI SUMATERA UTARA MEDAN.
<br>[2] Indahyati, Uce., Rahmawati Yunianita. (2020). "BUKU AJAR ALGORITMA DAN PEMROGRAMAN DALAM BAHASA C++". Sidoarjo: Umsida Press. Diakses pada 10 Maret 2024 melalui https://doi.org/10.21070/2020/978-623-6833-67-4.
<br>...
