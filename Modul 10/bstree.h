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