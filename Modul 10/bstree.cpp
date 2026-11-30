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
