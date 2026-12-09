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
void printPreorder(address root);
void printPostorder(address root);

int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start = 0);
int hitungKedalaman(address root, int start);

// Alias penamaan alternatif
inline void InOrder(address root) {
    printInorder(root);
}

inline void preOrder(address root) {
    printPreorder(root);
}

inline void postOrder(address root) {
    printPostorder(root);
}

inline int hitungNode(address root) {
    return hitungJumlahNode(root);
}

inline int hitungTotal(address root) {
    return hitungTotalInfo(root, 0);
}

#endif