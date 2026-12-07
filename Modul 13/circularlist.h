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