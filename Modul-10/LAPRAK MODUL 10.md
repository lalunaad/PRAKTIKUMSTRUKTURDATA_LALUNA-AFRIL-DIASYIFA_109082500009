# <h1 align="center">Laporan Praktikum Modul 10 - Tree (Bagian Pertama)</h1>
<p align="center">Laluna Afril Diasyifa - 109082500009</p>

## Dasar Teori
isi dengan penjelasan dasar teori disertai referensi jurnal (gunakan kurung siku [] untuk pernyataan yang mengambil refernsi dari jurnal).
contoh :
Linked list atau yang disebut juga senarai berantai adalah Salah satu bentuk struktur data yang berisi kumpulan data yang tersusun secara sekuensial, saling bersambungan, dinamis, dan terbatas[1]. Linked list terdiri dari sejumlah node atau simpul yang dihubungkan secara linier dengan bantuan pointer.

## Dasar Teori

Struktur data dapat dibedakan menjadi struktur data linear (seperti *list*, *stack*, dan *queue*) serta struktur data non-linear[1]. *Tree* atau pohon termasuk struktur data non-linear yang direpresentasikan sebagai graf tak berarah, terhubung, dan tidak mengandung sirkuit[1][3]. Pada *tree* yang tidak kosong hanya terdapat satu *node* tanpa pendahulu yang disebut akar (*root*), sedangkan *node* lainnya hanya memiliki satu *node* pendahulu[3]. Karena sifat hierarkisnya, operasi pada *tree* umumnya diimplementasikan dengan fungsi rekursif dan *pointer* pada bahasa C++[2][3].

### A. Rekursif<br/>
Rekursif adalah proses pengulangan dengan cara kesamaan-diri, yaitu subprogram yang memanggil dirinya sendiri selama kondisi pemanggilan terpenuhi[3]. Penggunaan subprogram membantu meningkatkan *readibility*, *modularity*, dan *reusability* program, serta prinsip rekursif berkaitan erat dengan induksi matematika[3].

#### 1. Kriteria Rekursif
Subprogram rekursif harus memiliki kondisi khusus (*base case* atau kondisi berhenti) yang menghentikan pemanggilan agar tidak terjadi perulangan tak terbatas, serta pemanggilan diri sendiri dengan parameter yang sesuai ketika kondisi khusus tersebut belum terpenuhi[3].

#### 2. Kekurangan Rekursif
Rekursif efisien dalam penulisan perintah, tetapi memerlukan memori lebih banyak untuk menyimpan *activation record* dan variabel lokal, serta waktu lebih lama untuk menangani *activation record* tersebut[3]. Oleh karena itu, rekursif sebaiknya digunakan jika penyelesaian sulit dilakukan secara iteratif, efisiensinya sudah memadai, atau kejelasan logika lebih diutamakan daripada efisiensi[3].

#### 3. Contoh Rekursif
Pada rumus pangkat 2, $f(x) = 1$ jika $x = 0$ dan $f(x) = 2 \times f(x - 1)$ jika $x > 0$[3]. Pada contoh modul, fungsi pangkat menghitung hasil $x^y$ dengan kondisi berhenti $y = 1$, sedangkan fungsi faktorial menghitung nilai faktorial dengan kondisi berhenti $a = 0$ atau $a = 1$[2][3].

### B. Tree dan Binary Tree<br/>
*Tree* memiliki sejumlah terminologi dasar, yaitu *child* dan *parent*, *path* (lintasan), *sibling* (saudara kandung), *degree* (jumlah *child* suatu *node*, dan derajat maksimum seluruh *node* menjadi derajat *tree*), *leaf* (*node* berderajat nol atau tanpa *child*), *internal node* (*node* yang memiliki *child*), serta *height* atau kedalaman (jumlah maksimum *node* pada satu cabang)[1][3].

#### 1. Ordered Tree dan Binary Tree
*Ordered tree* adalah *tree* yang urutan *child*-nya penting[3]. Sementara itu, *binary tree* adalah *tree* yang setiap *node*-nya memiliki maksimum dua *child*, yaitu *left child* dan *right child*, dengan jumlah maksimum *node* pada level ke-$r$ sebanyak $2^r$[3].

#### 2. Jenis-Jenis Binary Tree
Jenis-jenis *binary tree* meliputi *complete binary tree* (setiap level terisi penuh kecuali level terakhir; untuk *node* ke-$K$, *left child* berada di $2K$, *right child* di $2K+1$, dan *parent* di $\lfloor K/2 \rfloor$), *extended binary tree* atau 2-*tree* (setiap *node* memiliki tepat $0$ atau $2$ *child*), *AVL tree* (*binary search tree* dengan selisih *height* *subtree* kiri dan kanan maksimal $1$), serta *heap tree* (*complete binary tree* yang terbagi atas *minimum heap* dan *maximum heap*)[3].

#### 3. Binary Search Tree (BST)
*Binary Search Tree* (BST) adalah *binary tree* terurut dengan ketentuan bahwa semua *left child* bernilai lebih kecil dari *parent*-nya dan semua *right child* bernilai lebih besar dari *parent*-nya[3].

### C. Operasi pada Binary Search Tree<br/>
Operasi pada BST diimplementasikan menggunakan representasi *linked list* dengan *struct* *node* (`info`, `left`, `right`) dan *pointer* `address`[2][3].

#### 1. Insert dan Update
Pada operasi *insert*, jika nilai yang dimasukkan lebih kecil dari *node* saat ini, dimasukkan ke *left subtree*; jika lebih besar, dimasukkan ke *right subtree* secara rekursif hingga ditemukan posisi kosong (`Nil`) untuk *node* baru[3]. Pada operasi *update*, jika setelah di-*update* posisi atau lokasi *node* tidak sesuai ketentuan BST, harus dilakukan proses regenerasi agar tetap memenuhi kriteria BST[3].

#### 2. Search dan Delete
Pada operasi *search*, pencarian dimulai dari *root* dengan membandingkan nilai yang dicari terhadap *node* aktif; *pointer* pindah ke *child* kiri jika nilai lebih kecil dan ke *child* kanan jika lebih besar, lalu berhenti saat nilai ditemukan atau *pointer* bernilai `NULL`[3]. Pada operasi *delete*, penghapusan *leaf* tidak memerlukan modifikasi, *node* dengan 1 *child* digantikan langsung oleh *child*-nya, sedangkan *node* dengan 2 *child* mengambil nilai pada *left subtree* (nilai terbesar) atau *right subtree* (nilai terkecil)[3].

#### 3. Most-Left dan Most-Right
*Most-left* adalah *node* paling kiri yang bernilai terkecil pada BST (ditelusuri lewat *left child* hingga tidak ada *left child* lagi), sedangkan *most-right* adalah *node* paling kanan yang bernilai terbesar pada BST (ditelusuri lewat *right child* hingga tidak ada *right child* lagi)[3].

### D. Traversal pada Binary Tree<br/>
*Traversal* adalah proses mengunjungi seluruh *node* pada *tree*[3]. Jika $R$ adalah *root*, $T_1$ adalah *subtree* kiri, dan $T_2$ adalah *subtree* kanan, terdapat tiga jenis *traversal*[3].

#### 1. Pre-order
*Pre-order* merupakan proses kunjungan *node* dengan urutan mengunjungi $R$ terlebih dahulu, lalu mengunjungi *T1* secara *pre-order*, kemudian mengunjungi *T2* secara *pre-order*[3].

#### 2. In-order
*In-order* merupakan proses kunjungan *node* dengan urutan mengunjungi *T1* secara *in-order*, lalu mengunjungi $R$, kemudian mengunjungi *T2* secara *in-order*, yang pada BST menghasilkan data terurut naik[3].

#### 3. Post-order
*Post-order* merupakan proses kunjungan *node* dengan urutan mengunjungi *T1* terlebih dahulu, lalu mengunjungi *T2*, kemudian mengunjungi $R$[3].

## Guided 1 (Rekursif)

### 1. rekursif.h

```C++
#ifndef REKURSIF_H
#define REKURSIF_H

//Deklarasi fungsi rekursif pangkat 2.
int pangkat_2(int x);

#endif
```

### 2. rekursif.cpp

```C++
#include "rekursif.h"

//Implementasi fungsi rekursif pangkat 2.
int pangkat_2(int x) {
    //kondisi khusus (base case).
    if (x == 0) {
        return 1;
    } 
     //pemanggilan fungsi itu sendiri (recursive case).
    else {
    
        return 2 * pangkat_2(x - 1);
    }
}

```

### 3. main.cpp

```C++
#include <iostream>
#include "rekursif.h"

using namespace std;

int main() {
    int x;

    cout << "Menghitung pangkat 2 secara rekursif" << endl;
    cout << "Masukkan nilai x: ";
    cin >> x;

    if (x < 0) {
        cout << "Nilai x harus lebih besar atau sama dengan 0." << endl;
    } else {
        cout << "2^" << x << " = " << pangkat_2(x) << endl;
    }
    return 0;
}
```
Program tersebut dibuat untuk menghitung nilai perpangkatan $2^x$ secara rekursif dengan membagi kode ke dalam file *header* (`rekursif.h`), implementasi (`rekursif.cpp`), dan program utama (`main.cpp`). Fungsi `pangkat_2` berhenti di *base case* `x == 0` dengan mengembalikan nilai `1` serta memanggil dirinya sendiri lewat `2 * pangkat_2(x - 1)` untuk `x > 0`, sementara `main.cpp` menangani input, validasi `x >= 0`, dan penampilan hasil ke layar.

## Guided 2

### 1. bst.h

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
void createTree(BinTree &tree);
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

### 2. bst.cpp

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

### 3. main.cpp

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
Program ini mengimplementasikan struktur data Binary Search Tree (BST) berbasis pointer dan linked list secara modular melalui bst.h, bst.cpp, dan main.cpp. File bst.h mendefinisikan tipe node/BinTree beserta prototipe fungsi ADT, bst.cpp mengimplementasikan operasi dasar seperti insert, delete (termasuk penanganan leaf, satu child, dan dua child menggunakan successor mostLeft), search beserta info parent, sibling, dan child, traversal (preOrder, inOrder, postOrder), pencarian mostLeft/mostRight, serta perhitungan size, height, dan penghapusan tree, sedangkan main.cpp menyediakan menu interaktif berbasis loop untuk menguji seluruh operasi tersebut.

## Unguided 

### 1. Buatlah ADT Binary Search Tree menggunakan Linked list sebagai berikut di dalam file “bstree.h”:  
```
Type infotype: integer
Type address : pointer to Node 
Type Node: < 
    info : infotype 
    left, right : address 
>
    function alokasi( x : infotype ) → address
procedure insertNode( input/output root :
    address, input x : infotype )
function findNode( x : infotype, root : 
    address ) → address
procedure printInorder( input root : 
    address )
```
### Buatlah implementasi ADT Binary Search Tree pada file “bstree.cpp” dan cobalah hasil implementasi ADT pada file “main.cpp”
```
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
    InOrder(root);
    return 0;
}
``` 

### a. bstree.h
```C++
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

inline void InOrder(address root) {
    printInorder(root);
}

#endif
```
### b. bstree.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

address alokasi(infotype x) {
    address P = new Node;
    if (P != Nil) {
        P->info = x;
        P->left = Nil;
        P->right = Nil;
    }
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}
```
### c. main.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    InOrder(root);
    return 0;
}
```
### Output Unguided 1 :

##### Output 1
![Screenshot Output Unguided 1_1](https://github.com/lalunaad/PRAKTIKUMSTRUKTURDATA_LALUNA-AFRIL-DIASYIFA_109082500009/blob/main/Modul-10/Output/output%201%20-%20modul%2010.png?raw=true)

Program pada **Unguided 1** mengimplementasikan ADT *Binary Search Tree* berbasis *linked list* pada `bstree.h`, `bstree.cpp`, dan `main.cpp`. File `bstree.h` mendefinisikan tipe `infotype`, `address`, struktur `Node`, serta prototipe `alokasi`, `insertNode`, `findNode`, dan `printInorder` (beserta *wrapper* `InOrder`), `bstree.cpp` mengimplementasikan alokasi memori, penyisipan dan pencarian rekursif sesuai aturan BST, serta penelusuran *in-order* (`left -> root -> right`), sedangkan `main.cpp` menyisipkan data `1, 2, 6, 4, 5, 3, 6, 7` dan mencetaknya secara terurut naik.

### 2. Buatlah fungsi untuk menghitung jumlah node dengan fungsi berikut.
### ➢ fungsi hitungJumlahNode( root:address ) : integer
###  /* fungsi mengembalikan integer banyak node yang ada di dalam BST*/
### ➢ fungsi hitungTotalInfo( root:address, start:integer ) : integer
### /* fungsi mengembalikan jumlah (total) info dari node-node yang ada di dalam BST*/
### ➢ fungsi hitungKedalaman( root:address, start:integer ) : integer
### /* fungsi rekursif mengembalikan integer kedalaman maksimal dari binary tree */

### a. bstree.h
```C++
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


int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start = 0);
int hitungKedalaman(address root, int start);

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
```
### b. bstree.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

address alokasi(infotype x) {
    address P = new Node;
    if (P != Nil) {
        P->info = x;
        P->left = Nil;
        P->right = Nil;
    }
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int totalKiri = hitungTotalInfo(root->left, 0);
    int totalKanan = hitungTotalInfo(root->right, 0);
    return start + root->info + totalKiri + totalKanan;
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int kedalamanKiri = hitungKedalaman(root->left, start + 1);
    int kedalamanKanan = hitungKedalaman(root->right, start + 1);
    return (kedalamanKiri > kedalamanKanan) ? kedalamanKiri : kedalamanKanan;
}
```
### c. main.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    InOrder(root);
    cout << "\n";
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah Node: " << hitungNode(root) << endl;
    cout << "total: " << hitungTotal(root) << endl;
    return 0;
}
```
### Output Unguided 2 :

##### Output 1
![Screenshot Output Unguided 2_1](https://github.com/lalunaad/PRAKTIKUMSTRUKTURDATA_LALUNA-AFRIL-DIASYIFA_109082500009/blob/main/Modul-10/Output/output%202%20-%20modul%2010.png?raw=true)

Program pada **Unguided 2** menambahkan fungsi rekursif untuk menghitung informasi statistik pada BST di `bstree.h` dan `bstree.cpp`, lalu mengujinya di `main.cpp`. File `bstree.h` mendeklarasikan `hitungJumlahNode`, `hitungTotalInfo`, dan `hitungKedalaman` (beserta *wrapper* `hitungNode` dan `hitungTotal`), `bstree.cpp` mengimplementasikan ketiganya secara rekursif untuk menghitung total *node*, penjumlahan seluruh nilai `info`, dan kedalaman maksimal *tree*, sedangkan `main.cpp` menampilkan hasil traversal *in-order*, kedalaman (`5`), jumlah *node* (`7`), dan total nilai (`28`) pada *tree* yang terbentuk.

### 3. Print tree secara pre-order dan post-order.
### a. bstree.h
```C++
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
```
### b. bstree.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

address alokasi(infotype x) {
    address P = new Node;
    if (P != Nil) {
        P->info = x;
        P->left = Nil;
        P->right = Nil;
    }
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

void printPreorder(address root) {
    if (root != Nil) {
        cout << root->info << " - ";
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

void printPostorder(address root) {
    if (root != Nil) {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << " - ";
    }
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int totalKiri = hitungTotalInfo(root->left, 0);
    int totalKanan = hitungTotalInfo(root->right, 0);
    return start + root->info + totalKiri + totalKanan;
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int kedalamanKiri = hitungKedalaman(root->left, start + 1);
    int kedalamanKanan = hitungKedalaman(root->right, start + 1);
    return (kedalamanKiri > kedalamanKanan) ? kedalamanKiri : kedalamanKanan;
}
```
### c. main.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello World" << endl;
    address root = Nil;

    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 7);
    insertNode(root, 2);
    insertNode(root, 5);
    insertNode(root, 1);
    insertNode(root, 3);

    cout << "Pre-order  : ";
    preOrder(root);
    cout << endl;

    cout << "Post-order : ";
    postOrder(root);
    cout << endl;

    return 0;
}
```
### Output Unguided 3 :

##### Output 1
![Screenshot Output Unguided 3_1](https://github.com/lalunaad/PRAKTIKUMSTRUKTURDATA_LALUNA-AFRIL-DIASYIFA_109082500009/blob/main/Modul-10/Output/output%203%20-%20modul%2010.png?raw=true)

Program pada **Unguided 3** menambahkan fungsi traversal *pre-order* dan *post-order* secara rekursif ke dalam `bstree.h` dan `bstree.cpp`, lalu mengujinya pada *tree* di `main.cpp`. File `bstree.h` mendeklarasikan `printPreorder` dan `printPostorder` (beserta *wrapper* `preOrder` dan `postOrder`), `bstree.cpp` mengimplementasikan kunjungan *pre-order* (`root -> left -> right`) dan *post-order* (`left -> right -> root`), sedangkan `main.cpp` menyisipkan data `6, 4, 7, 2, 5, 1, 3` dan mencetak hasil kedua traversal tersebut ke layar.

## Kesimpulan
Praktikum Modul 10 mengenai rekursif, tree, dan Binary Search Tree (BST) menunjukkan bahwa struktur data non-linear berhierarki dapat diimplementasikan dengan rapi dan modular di C++ melalui pemisahan file header (.h), file implementasi (.cpp), dan program utama (main.cpp) menggunakan pointer serta fungsi rekursif. Melalui kegiatan Guided dan Unguided, berbagai operasi BST—mulai dari alokasi memori, penyisipan data terurut, pencarian, penghapusan node berdasarkan jumlah child dan suksesor most-left, penelusuran pre-order, in-order, dan post-order, hingga perhitungan jumlah node, total nilai info, dan kedalaman tree—berhasil diterapkan sesuai aturan BST, dengan rekursi yang menyederhanakan penelusuran cabang namun tetap membutuhkan base case yang tepat serta pertimbangan terhadap memori dan waktu eksekusi.

## Referensi
[1] Informatics Laboratory, Fakultas Informatika, Telkom University. (t.t.). Modul 10: TREE (BAGIAN PERTAMA). Modul Praktikum Struktur Data.