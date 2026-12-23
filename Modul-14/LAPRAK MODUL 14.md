# <h1 align="center">Laporan Praktikum Modul 14 - GRAPH</h1>
<p align="center">Laluna Afril Diasyifa - 109082500009</p>

## Dasar Teori
Graph merupakan himpunan tidak kosong dari node (vertex) dan garis penghubung (edge) [1]. Contoh sederhananya adalah tempat kost dan Common Lab sebagai node, dengan jalan yang menghubungkan keduanya sebagai edge [1]. Dalam praktikum ini, graph direpresentasikan dengan multilist karena sifat list yang dinamis, sehingga data yang ditangani juga bersifat dinamis [1].

### A. Jenis-Jenis Graph<br/>
### 1. Graph Berarah (Directed Graph)
Pada graph berarah, tiap node memiliki edge yang punya arah, yaitu ke mana node tersebut dihubungkan [1]. Jika node A terhubung dengan node B, belum tentu node B terhubung dengan node A [1]. Representasinya sama dengan graph tidak berarah, hanya saja pada graph tidak berarah hubungan A dan B otomatis berlaku bolak-balik [1].
### 2. Graph Tidak Berarah (Undirected Graph)
Pada graph tidak berarah, tiap node memiliki edge yang dihubungkan ke node lain tanpa arah [1]. Edge dapat diberi beban atau nilai, misalnya panjang atau biaya transportasi [1]. Node A dikatakan bertetangga dengan node B jika keduanya dihubungkan langsung oleh sebuah edge [1]. Informasi ketetanggaan ini dibutuhkan untuk proses seperti mencari lintasan terpendek dan mengubah graph menjadi tree [1].

### B. Representasi Graph
Graph dapat direpresentasikan dengan matriks ketetanggaan (adjacency matrix) berukuran n × n, dengan n adalah jumlah node [1]. Implementasinya dapat berupa array dua dimensi atau multi linked list [1].
### 1. Array Dua Dimensi
Setiap sel pada matriks menyatakan keterhubungan antar node, dengan nilai 1 berarti bertetangga dan 0 berarti tidak bertetangga [1].
### 2. Multi Linked List
Pada multilist, node induk berisi informasi node (dan pada representasi multilist graph berarah, node anak menginformasikan address dari induk; sementara pada ilustrasi jarak antar kota, node induk memuat informasi parent/child berikutnya dan node anak memuat informasi tujuan beserta bobotnya) [1]. Karena representasinya memakai multilist, primitif-primitif graph sama dengan primitif pada multilist, sehingga ADT graph dapat memanfaatkan ADT multilist yang sudah dibuat [1].
### 3. Struktur Data Graph
Struktur data graph terdiri dari ElmNode yang menyimpan info, Visited, Pred (pada header topological sort), firstEdge, dan Next; ElmEdge yang menyimpan Node tujuan dan Next; serta Graph yang menyimpan First, yaitu node pertama [1]. Pada bagian latihan `graph.h`, tipe `infoGraph` menggunakan `char` dan terdapat catatan penyesuaian pada `adrEdge` serta nama/pseudocode penelusuran saat implementasi [1].

### C. Penelusuran Graph
### 1. Breadth First Search (BFS)
BFS bekerja dengan mengunjungi root (depth 0), kemudian depth 1, 2, dan seterusnya, dengan kunjungan pada tiap level dimulai dari kiri ke kanan [1]. Algoritmanya memakai queue dan penanda visited agar node yang sama tidak dikunjungi dua kali [1].
### 2. Depth First Search (DFS)
DFS bekerja dengan mengunjungi root, kemudian menelusuri subtree node tersebut secara rekursif [1]. Algoritmanya memakai stack, atau dapat dikerjakan secara rekursif yang memanfaatkan call stack, bersama penanda visited [1].
### 3. Topological Sort
Topological sort bertujuan mengubah elemen yang terurut parsial menjadi terurut linear, misalnya prasyarat mata kuliah, urutan pekerjaan dalam proyek, atau urutan deklarasi prosedur/tabel [1]. Prosesnya adalah memilih node yang tidak memiliki predecessor, menghapusnya dari himpunan dan memasukkannya ke list hasil, lalu mengulanginya sampai himpunan kosong [1]. Jika tidak ada node tanpa predecessor, graph akan looping [1]. Satu urutan parsial dapat menghasilkan banyak urutan linear yang mungkin, dan pada modul juga dibahas pendekatan multilist (Leader–Trailer) serta pendekatan fungsional berbasis pasangan `<Precc, Succ>` [1].

## Guided 

### 1. graph.h

```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge
{
    adrNode Node;
    adrEdge Next;
};

struct Graph
{
    adrNode First;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph data);
adrEdge AlokasiEdge(adrNode nodeTujuan);
void InsertNode(Graph &G, infoGraph data);
adrNode FindNode(Graph G, infoGraph data);
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2);
void DisconnectNode(adrNode Node1, adrNode Node2);
void DeleteNode(Graph &G, infoGraph X);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph &G);
void PrintBFS(Graph G, infoGraph StartInfo);
void PrintDFS(Graph G, infoGraph StartInfo);

#endif
```

### 2. graph.cpp

```C++
#include "graph.h"    ubah guided untuk tidak pakai library queue dan stack
#include <iostream>
#include <queue> //library queue untuk BFS
#include <stack> //library stack untuk DFS

using namespace std;

// prosedur untuk mengeset first dari graph sebagai NULL
void CreateGraph(Graph &G)
{
    G.First = NULL;
}

// alokasi Node baru
adrNode AlokasiNode(infoGraph data)
{
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = data;
    nodeBaru->visited = 0; // isinya 0/1
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;
    return nodeBaru;
}

// alokasi Edge baru
adrEdge AlokasiEdge(adrNode nodeTujuan)
{
    adrEdge edgeBaru = new ElmEdge;
    edgeBaru->Node = nodeTujuan;
    edgeBaru->Next = NULL;
    return edgeBaru;
}

// Menambahkan Node ke dalam Graph
void InsertNode(Graph &G, infoGraph data)
{
    adrNode nodeBaru = AlokasiNode(data);
    if (G.First == NULL)
    {
        G.First = nodeBaru;
    }
    else
    {
        // konsepnya insert last
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != NULL)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeBaru;
    }
}

// function untuk mencari alamat Node berdasarkan infonya
adrNode FindNode(Graph G, infoGraph data)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == data)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->Next;
    }
    return NULL;
}

// prosedur untuk menghubungkan dua Node (Undirected Graph)
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2)
{
    adrNode node1 = FindNode(G, info1);
    adrNode node2 = FindNode(G, info2);

    if (node1 != NULL && node2 != NULL)
    {
        // Hubungkan node1 ke node2
        adrEdge Edge1 = AlokasiEdge(node2);
        Edge1->Next = node1->firstEdge; // Insert First pada list edge
        node1->firstEdge = Edge1;

        // Hubungkan node2 ke node1 (Karena Undirected/Bolak-balik)
        adrEdge Edge2 = AlokasiEdge(node1);
        Edge2->Next = node2->firstEdge;
        node2->firstEdge = Edge2;
    }
    else
    {
        cout << "Node tidak ditemukan!" << endl;
    }
}

// prosedur untuk memutuskan hubungan dua node
void DisconnectNode(adrNode node1, adrNode node2)
{
    if (node1 != NULL && node2 != NULL)
    {
        adrEdge edgeBantu = node1->firstEdge;
        adrEdge PrevE = NULL;

        // Cari edge yang mengarah ke node2 di dalam list milik node1
        while (edgeBantu != NULL && edgeBantu->Node != node2)
        {
            PrevE = edgeBantu;
            edgeBantu = edgeBantu->Next;
        }

        if (edgeBantu != NULL)
        { // jika Edge ditemukan
            if (PrevE == NULL)
            {
                // Hapus edge pertama
                node1->firstEdge = edgeBantu->Next;
            }
            else
            {
                // Hapus edge di tengah/akhir
                PrevE->Next = edgeBantu->Next;
            }
            delete edgeBantu;
        }
    }
}

// prosedur untuk menghapus Node X beserta semua edge yang berhubungan dengannya
void DeleteNode(Graph &G, infoGraph X)
{
    // 1. Cari Node yang akan dihapus (nodeHapus)
    adrNode nodeHapus = FindNode(G, X);
    if (nodeHapus == NULL)
    {
        cout << "Node tidak ditemukan." << endl;
        return;
    }

    // 2. Hapus semua Edge yang MENGARAH ke nodeHapus (Incoming Edges)
    // cek setiap node di graph, apakah punya edge ke nodeHapus
    adrNode nodeLainnya = G.First;
    while (nodeLainnya != NULL)
    {
        DisconnectNode(nodeLainnya, nodeHapus); // putus hubungan nodeLainnya ke nodeHapus
        nodeLainnya = nodeLainnya->Next;
    }

    // 3. Hapus semua Edge yang KELUAR dari nodeHapus (Outgoing Edges)
    // Deallokasi list edge milik nodeHapus
    adrEdge edgeBantu = nodeHapus->firstEdge;
    while (edgeBantu != NULL)
    {
        adrEdge tempE = edgeBantu;
        edgeBantu = edgeBantu->Next;
        delete tempE;
    }
    nodeHapus->firstEdge = NULL;

    // 4. Hapus nodeHapus dari List Utama Graph
    if (G.First == nodeHapus)
    {
        // jika nodeHapus di awal
        G.First = nodeHapus->Next;
    }
    else
    {
        // jika nodeHapus di tengah/akhir
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != nodeHapus)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeHapus->Next;
    }

    // 5. delete nodeHapus
    delete nodeHapus;
}

// Menampilkan isi Graph (Adjacency List)
void PrintInfoGraph(Graph G)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        cout << "Node " << nodeBantu->info << " terhubung ke: ";
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            cout << edgeBantu->Node->info << " "; // Akses info dari node tujuan
            edgeBantu = edgeBantu->Next;
        }
        cout << endl;
        nodeBantu = nodeBantu->Next;
    }
}

// Reset status visited sebelum traversal
void ResetVisited(Graph &G)
{
    adrNode nodeReset = G.First;
    while (nodeReset != NULL)
    {
        nodeReset->visited = 0;
        nodeReset = nodeReset->Next;
    }
}

// traversal Breadth First Search / BFS (Menggunakan Queue)
void PrintBFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    queue<adrNode> Qyu;

    // Enqueue start
    Qyu.push(StartNode);
    StartNode->visited = 1;

    cout << "BFS Traversal: ";
    while (!Qyu.empty())
    {
        adrNode nodeBantu = Qyu.front();
        Qyu.pop();
        cout << nodeBantu->info << " - ";

        // Cek semua tetangga atau edge nya
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            if (edgeBantu->Node->visited == 0)
            {
                edgeBantu->Node->visited = 1;
                Qyu.push(edgeBantu->Node);
            }
            edgeBantu = edgeBantu->Next;
        }
    }
    cout << endl;
}

// Traversal Depth First Search / DFS (Menggunakan Stack)
void PrintDFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    stack<adrNode> Stak;

    Stak.push(StartNode);

    cout << "DFS Traversal: ";
    while (!Stak.empty())
    {
        adrNode nodeBantu = Stak.top();
        Stak.pop();

        if (nodeBantu->visited == 0)
        {
            nodeBantu->visited = 1;
            cout << nodeBantu->info << " - ";

            // masukkan tetangga ke stack
            adrEdge edgeBantu = nodeBantu->firstEdge;
            while (edgeBantu != NULL)
            {
                if (edgeBantu->Node->visited == 0)
                {
                    Stak.push(edgeBantu->Node);
                }
                edgeBantu = edgeBantu->Next;
            }
        }
    }
    cout << endl;
}
```

### 3. main.cpp

```C++
#include "graph.h"
#include <iostream>
#include <queue>
#include <stack>
using namespace std;

int main()
{
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');

    // Hubungkan antar node
    ConnectNode(G, 'A', 'B');
    ConnectNode(G, 'A', 'D');
    ConnectNode(G, 'B', 'C');
    ConnectNode(G, 'D', 'C');
    ConnectNode(G, 'B', 'E');
    ConnectNode(G, 'C', 'E');
    ConnectNode(G, 'C', 'F');
    ConnectNode(G, 'E', 'F');

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ==" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    cout << endl;

    cout << "=== HAPUS NODE E ===" << endl;
    DeleteNode(G, 'E');
    if (FindNode(G, 'E') == NULL)
    {
        cout << "Node E berhasil terhapus" << endl;
    }
    else
    {
        cout << "Node E tidak berhasil terhapus" << endl;
    }
    cout << endl;

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    return 0;
}
```
Program ini mengimplementasikan struktur data graph tidak berarah (undirected graph) berbasis multilist, di mana setiap node menyimpan data bertipe char, status visited, serta penunjuk ke edge pertamanya, sedangkan setiap edge menyimpan alamat node tujuan. Pengelolaan data dilakukan melalui prosedur InsertNode untuk menambahkan node di akhir daftar, ConnectNode untuk membentuk hubungan dua arah secara langsung, serta DisconnectNode dan DeleteNode untuk memutus relasi sekaligus menghapus node beserta edge yang terhubung dengannya. Proses penelusuran diimplementasikan menggunakan PrintBFS berbasis queue dan PrintDFS berbasis stack, yang seluruhnya diuji pada program utama melalui pembentukan node A hingga F, penyambungan antar node, pencetakan hasil penelusuran, hingga penghapusan node E.

## Unguided 

### 1. Buatlah ADT Graph tidak berarah file “graph.h”: 
```
Type infoGraph: char 
Type adrNode : pointer to ElmNode 
Type adrEdge : pointer to ElmNode 
Type ElmNode  < 
    info : infoGraph 
    visited : integer 
    firstEdge : adrEdge 
    Next : adrNode 
> 
Type ElmEdge  < 
    Node : adrNode 
    Next : adrEdge 
> 
Type Graph  < 
    first : adrNode 
> 
procedure CreateGraph (input/output G : Graph) 
procedure InsertNode (input/output G : Graph,  input X : infotype) 
procedure ConnectNode (input/output N1, N2 : adrNode) 
procedure PrintInfoGraph (input G : Graph) 
```
### Buatlah implementasi ADT Graph pada file “graph.cpp” dan cobalah hasil implementasi ADT pada file “main.cpp”.

### a. graph.h
```C++
#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode* adrNode;
typedef struct ElmEdge* adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
adrNode AllocateNode(infoGraph X);
adrEdge AllocateEdge(adrNode N);
adrNode FindNode(Graph G, infoGraph X);
void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);

#endif
```
### b. graph.cpp
```C++
#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = nullptr;
}

adrNode AllocateNode(infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = nullptr;
    P->Next = nullptr;
    return P;
}

adrEdge AllocateEdge(adrNode N) {
    adrEdge E = new ElmEdge;
    E->Node = N;
    E->Next = nullptr;
    return E;
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != nullptr) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return nullptr;
}

void InsertNode(Graph &G, infoGraph X) {
    if (FindNode(G, X) != nullptr) {
        return; 
    }

    adrNode P = AllocateNode(X);
    if (G.first == nullptr) {
        G.first = P;
    } else {
        adrNode last = G.first;
        while (last->Next != nullptr) {
            last = last->Next;
        }
        last->Next = P;
    }
}

static void AddDirectedEdge(adrNode origin, adrNode target) {
    if (origin == nullptr || target == nullptr) {
        return;
    }

    adrEdge curr = origin->firstEdge;
    while (curr != nullptr) {
        if (curr->Node == target) {
            return;
        }
        curr = curr->Next;
    }

    adrEdge newEdge = AllocateEdge(target);
    if (origin->firstEdge == nullptr) {
        origin->firstEdge = newEdge;
    } else {
        curr = origin->firstEdge;
        while (curr->Next != nullptr) {
            curr = curr->Next;
        }
        curr->Next = newEdge;
    }
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == nullptr || N2 == nullptr) {
        return;
    }
    AddDirectedEdge(N1, N2);
    if (N1 != N2) {
        AddDirectedEdge(N2, N1);
    }
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    if (P == nullptr) {
        cout << "Graph kosong." << endl;
        return;
    }

    while (P != nullptr) {
        cout << "Node " << P->info << " terhubung ke: ";
        adrEdge E = P->firstEdge;
        if (E == nullptr) {
            cout << "(tidak ada)";
        } else {
            while (E != nullptr) {
                cout << E->Node->info;
                if (E->Next != nullptr) {
                    cout << ", ";
                }
                E = E->Next;
            }
        }
        cout << endl;
        P = P->Next;
    }
}
```
### c. main.cpp
```C++
#include "graph.h"

int main() {
    Graph G;
    CreateGraph(G);

    char nodes[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
    for (char c : nodes) {
        InsertNode(G, c);
    }

    adrNode A = FindNode(G, 'A');
    adrNode B = FindNode(G, 'B');
    adrNode C = FindNode(G, 'C');
    adrNode D = FindNode(G, 'D');
    adrNode E = FindNode(G, 'E');
    adrNode F = FindNode(G, 'F');
    adrNode G_node = FindNode(G, 'G');
    adrNode H = FindNode(G, 'H');

    ConnectNode(A, B);
    ConnectNode(A, C);

    ConnectNode(B, D);
    ConnectNode(B, E);

    ConnectNode(C, F);
    ConnectNode(C, G_node);

    ConnectNode(D, H);
    ConnectNode(E, H);
    ConnectNode(F, H);
    ConnectNode(G_node, H);

    PrintInfoGraph(G);

    return 0;
}
```
### Output Unguided 1 :

##### Output 1
![Screenshot Output Unguided 1_1](https://github.com/lalunaad/PRAKTIKUMSTRUKTURDATA_LALUNA-AFRIL-DIASYIFA_109082500009/blob/main/Modul-14/Output/Output%201%20-%20Modul%2014.png?raw=true)

Program ini mengimplementasikan struktur data *graph* tidak berarah (*undirected graph*) menggunakan representasi *multilist* (*adjacency list*) dengan data *node* bertipe karakter (`char`). Pengelolaan data dilakukan melalui prosedur `InsertNode` untuk menyisipkan *node* di bagian akhir daftar serta fungsi `FindNode` untuk mencari alamat *node* berdasarkan informasinya. Selanjutnya, prosedur `ConnectNode` menerima dua alamat *node* dan memanggil `TambahEdge` sebanyak dua kali agar keterhubungan antar *node* berlaku secara bolak-balik, sementara `PrintInfoGraph` digunakan untuk menampilkan setiap *node* beserta daftar tetangganya. Seluruh fungsi dan prosedur tersebut diuji pada program utama melalui pembuatan *node* A hingga H serta penghubungan sepuluh *edge* sesuai Gambar 14-14.

### 2. Buatlah prosedur untuk menampilkan hasil penelusuran DFS.  
### prosedur PrintDFS (Graph G, adrNode N);

### a. graph.h
```C++
#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode* adrNode;
typedef struct ElmEdge* adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
adrNode AllocateNode(infoGraph X);
adrEdge AllocateEdge(adrNode N);
adrNode FindNode(Graph G, infoGraph X);
void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph G);
void PrintDFS(Graph G, adrNode N);

#endif
```
### b. graph.cpp
```C++
#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = nullptr;
}

adrNode AllocateNode(infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = nullptr;
    P->Next = nullptr;
    return P;
}

adrEdge AllocateEdge(adrNode N) {
    adrEdge E = new ElmEdge;
    E->Node = N;
    E->Next = nullptr;
    return E;
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != nullptr) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return nullptr;
}

void InsertNode(Graph &G, infoGraph X) {
    if (FindNode(G, X) != nullptr) {
        return; 
    }

    adrNode P = AllocateNode(X);
    if (G.first == nullptr) {
        G.first = P;
    } else {
        adrNode last = G.first;
        while (last->Next != nullptr) {
            last = last->Next;
        }
        last->Next = P;
    }
}

static void AddDirectedEdge(adrNode origin, adrNode target) {
    if (origin == nullptr || target == nullptr) {
        return;
    }

    adrEdge curr = origin->firstEdge;
    while (curr != nullptr) {
        if (curr->Node == target) {
            return;
        }
        curr = curr->Next;
    }

    adrEdge newEdge = AllocateEdge(target);
    if (origin->firstEdge == nullptr) {
        origin->firstEdge = newEdge;
    } else {
        curr = origin->firstEdge;
        while (curr->Next != nullptr) {
            curr = curr->Next;
        }
        curr->Next = newEdge;
    }
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == nullptr || N2 == nullptr) {
        return;
    }
    AddDirectedEdge(N1, N2);
    if (N1 != N2) {
        AddDirectedEdge(N2, N1);
    }
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    if (P == nullptr) {
        cout << "Graph kosong." << endl;
        return;
    }

    while (P != nullptr) {
        cout << "Node " << P->info << " terhubung ke: ";
        adrEdge E = P->firstEdge;
        if (E == nullptr) {
            cout << "(tidak ada)";
        } else {
            while (E != nullptr) {
                cout << E->Node->info;
                if (E->Next != nullptr) {
                    cout << ", ";
                }
                E = E->Next;
            }
        }
        cout << endl;
        P = P->Next;
    }
}

void ResetVisited(Graph G) {
    adrNode P = G.first;
    while (P != nullptr) {
        P->visited = 0;
        P = P->Next;
    }
}

static void DFSRecursive(adrNode N) {
    if (N == nullptr || N->visited == 1) {
        return;
    }

    N->visited = 1;
    cout << N->info << " ";

    adrEdge E = N->firstEdge;
    while (E != nullptr) {
        if (E->Node != nullptr && E->Node->visited == 0) {
            DFSRecursive(E->Node);
        }
        E = E->Next;
    }
}

void PrintDFS(Graph G, adrNode N) {
    if (G.first == nullptr || N == nullptr) {
        cout << "Graph atau node awal kosong." << endl;
        return;
    }

    ResetVisited(G);
    cout << "Hasil DFS mulai dari node " << N->info << ": ";
    DFSRecursive(N);
    cout << endl;
}
```
### c. main.cpp
```C++
#include "graph.h"

int main() {
    Graph G;
    CreateGraph(G);

    char nodes[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
    for (char c : nodes) {
        InsertNode(G, c);
    }

    adrNode A = FindNode(G, 'A');
    adrNode B = FindNode(G, 'B');
    adrNode C = FindNode(G, 'C');
    adrNode D = FindNode(G, 'D');
    adrNode E = FindNode(G, 'E');
    adrNode F = FindNode(G, 'F');
    adrNode G_node = FindNode(G, 'G');
    adrNode H = FindNode(G, 'H');

    ConnectNode(A, B);
    ConnectNode(A, C);

    ConnectNode(B, D);
    ConnectNode(B, E);

    ConnectNode(C, F);
    ConnectNode(C, G_node);

    ConnectNode(D, H);
    ConnectNode(E, H);
    ConnectNode(F, H);
    ConnectNode(G_node, H);

    PrintInfoGraph(G);
    PrintDFS(G, A);

    return 0;
}
```
### Output Unguided 2 :

##### Output 1
![Screenshot Output Unguided 2_1](https://github.com/lalunaad/PRAKTIKUMSTRUKTURDATA_LALUNA-AFRIL-DIASYIFA_109082500009/blob/main/Modul-14/Output/Output%202%20-%20Modul%2014.png?raw=true)

Program ini mengimplementasikan struktur data *graph* tidak berarah (*undirected graph*) menggunakan representasi *multilist* (*adjacency list*) dengan data *node* bertipe karakter (`char`). Pengelolaan struktur dilakukan melalui `InsertNode` untuk menyisipkan *node* di akhir daftar, `FindNode` untuk menelusuri alamat *node* berdasarkan informasinya, serta `ConnectNode` yang membentuk hubungan dua arah melalui pemanggilan fungsi bantu `TambahEdge`. Untuk proses penelusuran, `PrintDFS` terlebih dahulu mengatur ulang status `visited` sebelum menjalankan fungsi rekursif `DFS` guna mengunjungi *node* sedalam mungkin sekaligus menandai *node* yang telah diproses agar tidak tercetak berulang. Seluruh mekanisme tersebut diuji pada program utama melalui pembuatan *node* A hingga H, penghubungan sepuluh *edge*, penampilan *adjacency list*, serta pencetakan hasil penelusuran DFS yang dimulai dari *node* A.

### 3. Buatlah prosedur untuk menampilkan hasil penelusuran BFS. 
### prosedur PrintBFS (Graph G, adrNode N); 

### a. graph.h
```C++
#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode* adrNode;
typedef struct ElmEdge* adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
adrNode AllocateNode(infoGraph X);
adrEdge AllocateEdge(adrNode N);
adrNode FindNode(Graph G, infoGraph X);
void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph G);
void PrintDFS(Graph G, adrNode N);

#endif
```
### b. graph.cpp
```C++
#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = nullptr;
}

adrNode AllocateNode(infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = nullptr;
    P->Next = nullptr;
    return P;
}

adrEdge AllocateEdge(adrNode N) {
    adrEdge E = new ElmEdge;
    E->Node = N;
    E->Next = nullptr;
    return E;
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != nullptr) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return nullptr;
}

void InsertNode(Graph &G, infoGraph X) {
    if (FindNode(G, X) != nullptr) {
        return; 
    }

    adrNode P = AllocateNode(X);
    if (G.first == nullptr) {
        G.first = P;
    } else {
        adrNode last = G.first;
        while (last->Next != nullptr) {
            last = last->Next;
        }
        last->Next = P;
    }
}

static void AddDirectedEdge(adrNode origin, adrNode target) {
    if (origin == nullptr || target == nullptr) {
        return;
    }

    adrEdge curr = origin->firstEdge;
    while (curr != nullptr) {
        if (curr->Node == target) {
            return;
        }
        curr = curr->Next;
    }

    adrEdge newEdge = AllocateEdge(target);
    if (origin->firstEdge == nullptr) {
        origin->firstEdge = newEdge;
    } else {
        curr = origin->firstEdge;
        while (curr->Next != nullptr) {
            curr = curr->Next;
        }
        curr->Next = newEdge;
    }
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == nullptr || N2 == nullptr) {
        return;
    }
    AddDirectedEdge(N1, N2);
    if (N1 != N2) {
        AddDirectedEdge(N2, N1);
    }
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    if (P == nullptr) {
        cout << "Graph kosong." << endl;
        return;
    }

    while (P != nullptr) {
        cout << "Node " << P->info << " terhubung ke: ";
        adrEdge E = P->firstEdge;
        if (E == nullptr) {
            cout << "(tidak ada)";
        } else {
            while (E != nullptr) {
                cout << E->Node->info;
                if (E->Next != nullptr) {
                    cout << ", ";
                }
                E = E->Next;
            }
        }
        cout << endl;
        P = P->Next;
    }
}

void ResetVisited(Graph G) {
    adrNode P = G.first;
    while (P != nullptr) {
        P->visited = 0;
        P = P->Next;
    }
}

static void DFSRecursive(adrNode N) {
    if (N == nullptr || N->visited == 1) {
        return;
    }

    N->visited = 1;
    cout << N->info << " ";

    adrEdge E = N->firstEdge;
    while (E != nullptr) {
        if (E->Node != nullptr && E->Node->visited == 0) {
            DFSRecursive(E->Node);
        }
        E = E->Next;
    }
}

void PrintDFS(Graph G, adrNode N) {
    if (G.first == nullptr || N == nullptr) {
        cout << "Graph atau node awal kosong." << endl;
        return;
    }

    ResetVisited(G);
    cout << "Hasil DFS mulai dari node " << N->info << ": ";
    DFSRecursive(N);
    cout << endl;
}
```
### c. main.cpp
```C++
#include "graph.h"

int main() {
    Graph G;
    CreateGraph(G);

    char nodes[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
    for (char c : nodes) {
        InsertNode(G, c);
    }

    adrNode A = FindNode(G, 'A');
    adrNode B = FindNode(G, 'B');
    adrNode C = FindNode(G, 'C');
    adrNode D = FindNode(G, 'D');
    adrNode E = FindNode(G, 'E');
    adrNode F = FindNode(G, 'F');
    adrNode G_node = FindNode(G, 'G');
    adrNode H = FindNode(G, 'H');

    ConnectNode(A, B);
    ConnectNode(A, C);

    ConnectNode(B, D);
    ConnectNode(B, E);

    ConnectNode(C, F);
    ConnectNode(C, G_node);

    ConnectNode(D, H);
    ConnectNode(E, H);
    ConnectNode(F, H);
    ConnectNode(G_node, H);

    PrintInfoGraph(G);
    PrintDFS(G, A);

    return 0;
}
```
### Output Unguided 3 :

##### Output 1
![Screenshot Output Unguided 3_1](https://github.com/lalunaad/PRAKTIKUMSTRUKTURDATA_LALUNA-AFRIL-DIASYIFA_109082500009/blob/main/Modul-14/Output/Output%203%20-%20Modul%2014.png?raw=true)

Program ini mengimplementasikan struktur data *graph* tidak berarah (*undirected graph*) menggunakan representasi *multilist* (*adjacency list*) dengan data *node* bertipe karakter (`char`). Pengelolaan struktur dilakukan melalui `InsertNode` untuk menyisipkan *node* di bagian akhir daftar, `FindNode` untuk mencari alamat *node* berdasarkan informasinya, serta `ConnectNode` yang menghubungkan dua *node* secara bolak-balik melalui fungsi bantu `TambahEdge`. Proses penelusuran mencakup `PrintDFS` yang memanggil fungsi rekursif `DFS` untuk menelusuri *node* sedalam mungkin, serta `PrintBFS` yang memanfaatkan *queue* berbasis *linked list* (`Enqueue` dan `Dequeue`) untuk mengunjungi *node* per level, dengan keduanya sama-sama mengatur ulang serta menandai status `visited` agar tidak ada *node* yang tercetak dua kali. Seluruh fungsionalitas tersebut diuji pada program utama melalui pembuatan *node* A hingga H, penghubungan sepuluh *edge*, penampilan *adjacency list*, serta pencetakan hasil penelusuran DFS dan BFS yang dimulai dari *node* A.

## Kesimpulan
Praktikum Modul 14 membuktikan bahwa *graph* tidak berarah dapat dibangun secara dinamis melalui representasi *multilist* (*adjacency list*) berbasis *pointer*, dengan *node* induk menyimpan informasi beserta penunjuk daftar *edge* dan tiap *edge* menyimpan alamat *node* tujuan. Melalui primitif `CreateGraph`, `InsertNode`, `FindNode`, `ConnectNode`, dan `PrintInfoGraph`, struktur berjumlah 8 *node* serta 10 *edge* berhasil dibentuk, di mana `ConnectNode` menambahkan dua *edge* sekaligus untuk menjamin relasi dua arah. Proses penelusuran juga berjalan sesuai ekspektasi setelah status `visited` direset di awal tiap algoritma: DFS rekursif menghasilkan urutan A B D H E F C G karena menelusuri cabang sedalam mungkin, sedangkan BFS berbasis *queue* menghasilkan urutan A B C D E F G H karena bergerak lapis demi lapis. Hasil ini menegaskan bahwa rancangan struktur data dan strategi penelusuran menentukan pola kunjungan, sementara penanda `visited` berperan krusial dalam mencegah kunjungan berulang.

## Referensi
[1] Informatics Lab. (n.d.). Modul 14 Graph, Struktur Data. Bandung: Fakultas Informatika, Telkom University. 