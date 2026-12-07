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
