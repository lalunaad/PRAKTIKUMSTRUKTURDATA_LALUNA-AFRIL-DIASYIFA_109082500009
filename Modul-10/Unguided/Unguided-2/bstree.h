#ifndef BSTREE_H
#define BSTREE_H

#define Nil NULL

typedef int infotype;
typedef struct Node* address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

// Fungsi Latihan 2
int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start = 0);
int hitungKedalaman(address root, int start);

// Alias sesuai penamaan di main.cpp pada modul & Latihan 1
inline void InOrder(address root) {
    printInorder(root);
}

inline int hitungNode(address root) {
    return hitungJumlahNode(root);
}

inline int hitungTotal(address root) {
    return hitungTotalInfo(root, 0);
}

#endif