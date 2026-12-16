# <h1 align="center">Laporan Praktikum Modul 13 - MULTI LINKED LIST</h1>
<p align="center">Laluna Afril Diasyifa - 109082500009</p>

## Dasar Teori
Struktur data dinamis memungkinkan pengelolaan memori secara fleksibel saat program berjalan tanpa perlu menentukan kapasitas tetap sejak awal[1]. Dalam pemrograman berbasis pointer, elemen-elemen data dapat dirangkai melalui alamat memori sehingga relasi antar-simpul mudah dimodifikasi ketika terjadi penambahan atau penghapusan data[2]. Pendekatan ini umum diterapkan pada multi linked list untuk memodelkan hubungan bertingkat antara list induk dan list anak, serta pada circular linked list untuk membentuk rantai melingkar tanpa akhir NULL. Seluruh rancangan ADT (Abstract Data Type) pada praktikum ini diimplementasikan dalam bahasa C++ secara modular melalui pemisahan header (.h), implementasi fungsi/prosedur (.cpp), dan program utama (main.cpp).

### A. Multi Linked List<br/>
Multi linked list merupakan perluasan linked list yang menghubungkan beberapa list berelasi, dengan data pegawai bertindak sebagai list induk dan setiap simpul pegawai mengarah ke list anak miliknya sendiri[1].
#### 1. Struktur ADT Multi Linked List
Rancangan ADT memisahkan elemen anak dan elemen induk beserta list penampungnya agar alur pointer terstruktur dengan jelas[1]. Elemen anak memuat info, next, dan prev, sedangkan list anak menyimpan penunjuk first dan last[1]. Elemen induk memuat info, next, prev, serta lanak (list anak) sebagai ciri khas multi linked list, sementara list induk menyimpan penunjuk first dan last[1]. Operasi dasarnya meliputi pembuatan list kosong, alokasi dan dealokasi memori, pencarian, penambahan, penghapusan, serta penampilan seluruh elemen pada sisi induk maupun anak[1].
#### 2. Operasi Insert
 Penambahan simpul anak mengharuskan simpul induk ditemukan terlebih dahulu sebelum anak disisipkan[1]. Pada mekanisme insert last, simpul anak baru dialokasikan, simpul induk dicari, lalu simpul anak ditempatkan pada posisi terakhir di dalam list anak milik induk tersebut[1]. Sementara itu, penambahan simpul induk menerapkan konsep penyisipan yang sama seperti pada singly, doubly, dan circular linked list[1].
#### 3. Operasi Delete
Penghapusan simpul anak diawali dengan mencari simpul induknya untuk menentukan posisi simpul anak yang akan dihapus[1]. Apabila simpul induk yang dihapus, seluruh simpul anak yang berada di bawah induk tersebut juga harus ikut dihapus[1].

### B. Circular Linked List<br/>
Circular linked list adalah linked list yang simpul terakhirnya menunjuk kembali ke simpul pertama (First) sehingga membentuk struktur melingkar, yang pada modul ini dimanfaatkan untuk menyimpan data mahasiswa berisi nama, NIM, jenis kelamin, dan IPK[1].
#### 1. Struktur ADT Circular Linked List
Struktur ADT ini mendefinisikan infotype berupa data mahasiswa, address sebagai pointer ke ElmList, simpul ElmList yang berisi info dan next, serta tipe List yang hanya menyimpan pointer First[1]. Kumpulan operasi dasarnya mencakup CreateList, alokasi, dealokasi, insertFirst, insertAfter, insertLast, deleteFirst, deleteAfter, deleteLast, findElm, dan printInfo[1].
#### 2. Operasi Insert
Penyisipan data mahasiswa dapat dilakukan di awal list (insertFirst), setelah elemen tertentu (insertAfter), atau di akhir list (insertLast) dengan tetap menjaga keterhubungan melingkar antar-simpul[1].
#### 3. Operasi Delete, Pencarian, dan Penampilan
Penghapusan simpul dapat dilakukan pada elemen pertama (deleteFirst), setelah elemen tertentu (deleteAfter), atau elemen terakhir (deleteLast)[1]. Operasi findElm menelusuri list berdasarkan NIM dan mengembalikan alamat elemen jika ditemukan atau Nil jika tidak ada, sedangkan printInfo menampilkan seluruh data mahasiswa yang tersimpan di dalam list[1].

## Guided 

### 1. mll.h

```C++
#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>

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

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk);
bool isEmptyAnak(listAnak LAnak);
void createListInduk(listInduk &LInduk);
void createListAnak(listAnak &LAnak);

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori);
NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga);
void dealokasiNodeChild(NodeChild &nodeAnak);
void dealokasiNodeParent(NodeParent &nodeInduk);

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent);
void deleteFirstParent(listInduk &LInduk);
void deleteLastParent(listInduk &LInduk);
void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev);
void findParentByID(listInduk &LInduk, string IDCari);
void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori);

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild);
void deleteFirstChild(listAnak &LAnak);
void deleteLastChild(listAnak &LAnak);
void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev);
void findChildByID(listInduk &LInduk, string IDCari);
void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga);

// operasi print
void printStrukturMLL(listInduk &LInduk);
void printListInduk(listInduk &LInduk);
void printListAnak(listInduk &LInduk, NodeParent nodeInduk);

// operasi hapus list
void hapusListInduk(listInduk &LInduk);
void hapusListAnak(listAnak &LAnak);

#endif
```

### 2. mll.cpp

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


### 3. main.cpp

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
Program ini menerapkan struktur data *multi linked list* berbasis *doubly linked list* untuk mengelola menu restoran, dengan kategori makanan sebagai list induk (*parent*) dan daftar menu (ID, nama, harga) sebagai list anak (*child*). Melalui atribut `L_Anak`, setiap simpul kategori terhubung ke daftar menunya sendiri sehingga mendukung operasi penambahan dan penghapusan (*first*, *last*, *after*) di kedua level, dengan aturan menghapus seluruh anak lewat `hapusListAnak` sebelum kategori induk dihapus. Seluruh fitur tersebut, beserta pencarian, pembaruan data berdasarkan ID, dan pencetakan list, diuji langsung melalui skenario manipulasi data pada program utama.

## Unguided 

### 1. Perhatikan program 46 multilist.h, buat multilist.cpp untuk implementasi semua fungsi pada multilist.h. Buat main.cpp untuk pemanggilan fungsi-fungsi tersebut.   

### 1. multilist.h
```C++
#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

#include <iostream>
using namespace std;

#define Nil NULL

typedef int infotypeanak;
typedef int infotypeinduk;
typedef struct elemen_list_induk *address;
typedef struct elemen_list_anak *address_anak;

struct elemen_list_anak
{
    infotypeanak info;
    address_anak next;
    address_anak prev;
};

struct listanak
{
    address_anak first;
    address_anak last;
};

struct elemen_list_induk
{
    infotypeinduk info;
    listanak lanak;
    address next;
    address prev;
};

struct listinduk
{
    address first;
    address last;
};

bool ListEmpty(listinduk L);
bool ListEmptyAnak(listanak L);

void CreateList(listinduk &L);
void CreateListAnak(listanak &L);

address alokasi(infotypeinduk P);
address_anak alokasiAnak(infotypeanak P);
void dealokasi(address P);
void dealokasiAnak(address_anak P);

address findElm(listinduk L, infotypeinduk X);
address_anak findElm(listanak Lanak, infotypeanak X);
bool fFindElm(listinduk L, address P);
bool fFindElmanak(listanak Lanak, address_anak P);
address findBefore(listinduk L, address P);
address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P);

void insertFirst(listinduk &L, address P);
void insertAfter(listinduk &L, address P, address Prec);
void insertLast(listinduk &L, address P);
void insertFirstAnak(listanak &L, address_anak P);
void insertAfterAnak(listanak &L, address_anak P, address_anak Prec);
void insertLastAnak(listanak &L, address_anak P);

void delFirst(listinduk &L, address &P);
void delLast(listinduk &L, address &P);
void delAfter(listinduk &L, address &P, address Prec);
void delP(listinduk &L, infotypeinduk X);
void delFirstAnak(listanak &L, address_anak &P);
void delLastAnak(listanak &L, address_anak &P);
void delAfterAnak(listanak &L, address_anak &P, address_anak Prec);
void delPAnak(listanak &L, infotypeanak X);

void printInfo(listinduk L);
int nbList(listinduk L);
void printInfoAnak(listanak Lanak);
int nbListAnak(listanak Lanak);

void delAll(listinduk &L);

#endif
```
### 2. multilist.cpp
```C++
#include "multilist.h"

bool ListEmpty(listinduk L)
{
    return L.first == Nil;
}

bool ListEmptyAnak(listanak L)
{
    return L.first == Nil;
}

void CreateList(listinduk &L)
{
    L.first = Nil;
    L.last = Nil;
}

void CreateListAnak(listanak &L)
{
    L.first = Nil;
    L.last = Nil;
}

address alokasi(infotypeinduk P)
{
    address Q = new elemen_list_induk;
    if (Q != Nil)
    {
        Q->info = P;
        Q->next = Nil;
        Q->prev = Nil;
        CreateListAnak(Q->lanak);
    }
    return Q;
}

address_anak alokasiAnak(infotypeanak P)
{
    address_anak Q = new elemen_list_anak;
    if (Q != Nil)
    {
        Q->info = P;
        Q->next = Nil;
        Q->prev = Nil;
    }
    return Q;
}

void dealokasiAnak(address_anak P)
{
    delete P;
}

void dealokasi(address P)
{
    address_anak Q;
    while (!ListEmptyAnak(P->lanak))
    {
        delFirstAnak(P->lanak, Q);
        dealokasiAnak(Q);
    }
    delete P;
}

address findElm(listinduk L, infotypeinduk X)
{
    address P = L.first;
    while (P != Nil)
    {
        if (P->info == X)
        {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

address_anak findElm(listanak Lanak, infotypeanak X)
{
    address_anak P = Lanak.first;
    while (P != Nil)
    {
        if (P->info == X)
        {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

bool fFindElm(listinduk L, address P)
{
    address Q = L.first;
    while (Q != Nil)
    {
        if (Q == P)
        {
            return true;
        }
        Q = Q->next;
    }
    return false;
}

bool fFindElmanak(listanak Lanak, address_anak P)
{
    address_anak Q = Lanak.first;
    while (Q != Nil)
    {
        if (Q == P)
        {
            return true;
        }
        Q = Q->next;
    }
    return false;
}

address findBefore(listinduk L, address P)
{
    if (P == Nil || P == L.first)
    {
        return Nil;
    }
    return P->prev;
}

address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P)
{
    address_anak Q = Lanak.first;
    while (Q != Nil)
    {
        if (Q == P && Q->info == X)
        {
            return Q->prev;
        }
        Q = Q->next;
    }
    return Nil;
}

void insertFirst(listinduk &L, address P)
{
    if (ListEmpty(L))
    {
        L.first = P;
        L.last = P;
    }
    else
    {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfter(listinduk &L, address P, address Prec)
{
    if (Prec == L.last)
    {
        insertLast(L, P);
    }
    else
    {
        P->next = Prec->next;
        P->prev = Prec;
        Prec->next->prev = P;
        Prec->next = P;
    }
}

void insertLast(listinduk &L, address P)
{
    if (ListEmpty(L))
    {
        L.first = P;
        L.last = P;
    }
    else
    {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void insertFirstAnak(listanak &L, address_anak P)
{
    if (ListEmptyAnak(L))
    {
        L.first = P;
        L.last = P;
    }
    else
    {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfterAnak(listanak &L, address_anak P, address_anak Prec)
{
    if (Prec == L.last)
    {
        insertLastAnak(L, P);
    }
    else
    {
        P->next = Prec->next;
        P->prev = Prec;
        Prec->next->prev = P;
        Prec->next = P;
    }
}

void insertLastAnak(listanak &L, address_anak P)
{
    if (ListEmptyAnak(L))
    {
        L.first = P;
        L.last = P;
    }
    else
    {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void delFirst(listinduk &L, address &P)
{
    if (ListEmpty(L))
    {
        P = Nil;
        return;
    }
    P = L.first;
    if (L.first == L.last)
    {
        L.first = Nil;
        L.last = Nil;
    }
    else
    {
        L.first = P->next;
        L.first->prev = Nil;
        P->next = Nil;
    }
}

void delLast(listinduk &L, address &P)
{
    if (ListEmpty(L))
    {
        P = Nil;
        return;
    }
    P = L.last;
    if (L.first == L.last)
    {
        L.first = Nil;
        L.last = Nil;
    }
    else
    {
        L.last = P->prev;
        L.last->next = Nil;
        P->prev = Nil;
    }
}

void delAfter(listinduk &L, address &P, address Prec)
{
    P = Nil;
    if (Prec == Nil || Prec->next == Nil)
    {
        return;
    }
    P = Prec->next;
    if (P == L.last)
    {
        L.last = Prec;
        Prec->next = Nil;
    }
    else
    {
        Prec->next = P->next;
        P->next->prev = Prec;
    }
    P->next = Nil;
    P->prev = Nil;
}

void delP(listinduk &L, infotypeinduk X)
{
    address P = findElm(L, X);
    if (P == Nil)
    {
        return;
    }
    if (P == L.first)
    {
        delFirst(L, P);
    }
    else if (P == L.last)
    {
        delLast(L, P);
    }
    else
    {
        P->prev->next = P->next;
        P->next->prev = P->prev;
        P->next = Nil;
        P->prev = Nil;
    }
    dealokasi(P);
}

void delFirstAnak(listanak &L, address_anak &P)
{
    if (ListEmptyAnak(L))
    {
        P = Nil;
        return;
    }
    P = L.first;
    if (L.first == L.last)
    {
        L.first = Nil;
        L.last = Nil;
    }
    else
    {
        L.first = P->next;
        L.first->prev = Nil;
        P->next = Nil;
    }
}

void delLastAnak(listanak &L, address_anak &P)
{
    if (ListEmptyAnak(L))
    {
        P = Nil;
        return;
    }
    P = L.last;
    if (L.first == L.last)
    {
        L.first = Nil;
        L.last = Nil;
    }
    else
    {
        L.last = P->prev;
        L.last->next = Nil;
        P->prev = Nil;
    }
}

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec)
{
    P = Nil;
    if (Prec == Nil || Prec->next == Nil)
    {
        return;
    }
    P = Prec->next;
    if (P == L.last)
    {
        L.last = Prec;
        Prec->next = Nil;
    }
    else
    {
        Prec->next = P->next;
        P->next->prev = Prec;
    }
    P->next = Nil;
    P->prev = Nil;
}

void delPAnak(listanak &L, infotypeanak X)
{
    address_anak P = findElm(L, X);
    if (P == Nil)
    {
        return;
    }
    if (P == L.first)
    {
        delFirstAnak(L, P);
    }
    else if (P == L.last)
    {
        delLastAnak(L, P);
    }
    else
    {
        P->prev->next = P->next;
        P->next->prev = P->prev;
        P->next = Nil;
        P->prev = Nil;
    }
    dealokasiAnak(P);
}

void printInfoAnak(listanak Lanak)
{
    if (ListEmptyAnak(Lanak))
    {
        cout << "      (tidak ada anak)" << endl;
        return;
    }
    address_anak P = Lanak.first;
    while (P != Nil)
    {
        cout << "      - Anak : " << P->info << endl;
        P = P->next;
    }
}

void printInfo(listinduk L)
{
    if (ListEmpty(L))
    {
        cout << "  (list induk kosong)" << endl;
        return;
    }
    address P = L.first;
    while (P != Nil)
    {
        cout << "  Induk : " << P->info << endl;
        printInfoAnak(P->lanak);
        P = P->next;
    }
}

int nbList(listinduk L)
{
    int n = 0;
    address P = L.first;
    while (P != Nil)
    {
        n++;
        P = P->next;
    }
    return n;
}

int nbListAnak(listanak Lanak)
{
    int n = 0;
    address_anak P = Lanak.first;
    while (P != Nil)
    {
        n++;
        P = P->next;
    }
    return n;
}

void delAll(listinduk &L)
{
    address P;
    while (!ListEmpty(L))
    {
        delFirst(L, P);
        dealokasi(P);
    }
}
```
### 3. main.cpp
```C++
#include "multilist.h"

int main()
{
    listinduk L;
    CreateList(L);
    address P, Prec;
    address_anak A, B;

    cout << "=== 1. INSERT INDUK ===" << endl;
    insertLast(L, alokasi(2));
    insertFirst(L, alokasi(1));
    insertLast(L, alokasi(4));
    Prec = findElm(L, 2);
    insertAfter(L, alokasi(3), Prec);
    cout << "Jumlah induk : " << nbList(L) << endl;
    printInfo(L);

    cout << "\n=== 2. INSERT ANAK ===" << endl;
    P = findElm(L, 1);
    insertLastAnak(P->lanak, alokasiAnak(11));
    insertLastAnak(P->lanak, alokasiAnak(12));
    insertLastAnak(P->lanak, alokasiAnak(13));
    insertAfterAnak(P->lanak, alokasiAnak(14), findElm(P->lanak, 11));
    P = findElm(L, 2);
    insertFirstAnak(P->lanak, alokasiAnak(22));
    insertFirstAnak(P->lanak, alokasiAnak(21));
    P = findElm(L, 3);
    insertLastAnak(P->lanak, alokasiAnak(31));
    insertAfterAnak(P->lanak, alokasiAnak(32), findElm(P->lanak, 31));
    printInfo(L);

    cout << "\n=== 3. PENCARIAN ===" << endl;
    P = findElm(L, 3);
    cout << "Induk 3 : " << (P != Nil ? "ditemukan" : "tidak ditemukan")
         << ", jumlah anak = " << nbListAnak(P->lanak) << endl;
    cout << "Induk 9 : " << (findElm(L, 9) != Nil ? "ditemukan" : "tidak ditemukan") << endl;
    cout << "fFindElm(induk 3) : " << (fFindElm(L, P) ? "ada" : "tidak ada") << endl;
    Prec = findBefore(L, P);
    cout << "Induk sebelum induk 3 : " << Prec->info << endl;
    A = findElm(findElm(L, 1)->lanak, 12);
    cout << "fFindElmanak(anak 12 di induk 1) : "
         << (fFindElmanak(findElm(L, 1)->lanak, A) ? "ada" : "tidak ada") << endl;
    B = findBeforeAnak(findElm(L, 1)->lanak, 12, A);
    cout << "Anak sebelum anak 12 di induk 1 : " << B->info << endl;

    cout << "\n=== 4. DELETE ANAK (induk 1 dan 2) ===" << endl;
    P = findElm(L, 1);
    delLastAnak(P->lanak, A);
    cout << "delLastAnak  : " << A->info << " dihapus" << endl;
    dealokasiAnak(A);
    delFirstAnak(P->lanak, A);
    cout << "delFirstAnak : " << A->info << " dihapus" << endl;
    dealokasiAnak(A);
    delAfterAnak(P->lanak, A, P->lanak.first);
    cout << "delAfterAnak : " << A->info << " dihapus" << endl;
    dealokasiAnak(A);
    delPAnak(findElm(L, 2)->lanak, 22);
    cout << "delPAnak     : anak 22 dihapus dari induk 2" << endl;
    printInfo(L);

    cout << "\n=== 5. DELETE INDUK (anak ikut terhapus) ===" << endl;
    delFirst(L, P);
    cout << "delFirst : induk " << P->info << " dihapus" << endl;
    dealokasi(P);
    delLast(L, P);
    cout << "delLast  : induk " << P->info << " dihapus" << endl;
    dealokasi(P);
    delP(L, 3);
    cout << "delP     : induk 3 dihapus" << endl;
    printInfo(L);

    insertLast(L, alokasi(5));
    delAfter(L, P, findElm(L, 2));
    cout << "delAfter : induk " << P->info << " (setelah induk 2) dihapus" << endl;
    dealokasi(P);
    printInfo(L);

    cout << "\n=== 6. DELETE ALL ===" << endl;
    delAll(L);
    printInfo(L);
    cout << "Jumlah induk : " << nbList(L) << endl;

    return 0;
}
```
### Output Unguided 1 :

##### Output 1
![Screenshot Output Unguided 1_1](https://github.com/lalunaad/PRAKTIKUMSTRUKTURDATA_LALUNA-AFRIL-DIASYIFA_109082500009/blob/main/Modul-13/Output/ouput%201%20-%20modul%2013.png?raw=true)
![Screenshot Output Unguided 1_2](https://github.com/lalunaad/PRAKTIKUMSTRUKTURDATA_LALUNA-AFRIL-DIASYIFA_109082500009/blob/main/Modul-13/Output/output%201(1)%20-%20modul%2013.png?raw=true)

Program ini mewujudkan spesifikasi ADT pada `multilist.h` menggunakan struktur *multi linked list* dengan list induk dan list anak yang sama-sama menerapkan *doubly linked list*. Tiap simpul induk mengaitkan daftar anaknya sendiri melalui field `lanak`, sehingga operasi penyisipan dan penghapusan (*first*, *last*, *after*) dapat dijalankan pada level induk maupun anak. Penambahan dan penghapusan elemen anak diawali penelusuran induk memakai `findElm`, sementara pelepasan simpul induk selalu membersihkan seluruh list anaknya terlebih dahulu agar `delP` dan `delAll` membebaskan memori secara utuh tanpa *memory leak*. Pengujian di program utama mencakup penyisipan induk dan anak, pencarian, penghapusan anak, penghapusan induk, hingga `delAll`, dengan hasil yang mengonfirmasi bahwa seluruh elemen anak terhapus otomatis saat induknya dihapus.

### 2. Bagian ini mengimplementasikan ADT Circular Linked List untuk menyimpan data mahasiswa (nama, nim, jenis_kelamin, ipk). Karena elemen terakhir selalu menunjuk kembali ke First, penelusuran list menggunakan First sebagai batas berhenti. Berikut adalah implementasi ringkas dari 11 operasi dasar yang disyaratkan: 
### 1. circularlist.h
```C++
#ifndef CIRCULARLIST_H_INCLUDED
#define CIRCULARLIST_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

#define Nil NULL

struct infotype
{
    string nama;
    string nim;
    char jenis_kelamin;
    float ipk;
};

typedef struct ElmList *address;

struct ElmList
{
    infotype info;
    address next;
};

struct List
{
    address First;
};

void createList(List &L);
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
### 2. circularlist.cpp
```C++
#include "circularlist.h"

void createList(List &L)
{
    L.First = Nil;
}

address alokasi(infotype x)
{
    address P = new ElmList;
    if (P != Nil)
    {
        P->info = x;
        P->next = Nil;
    }
    return P;
}

void dealokasi(address &P)
{
    delete P;
    P = Nil;
}

void insertFirst(List &L, address P)
{
    if (L.First == Nil)
    {
        L.First = P;
        P->next = P;
    }
    else
    {
        address Q = L.First;
        while (Q->next != L.First)
        {
            Q = Q->next;
        }
        P->next = L.First;
        Q->next = P;
        L.First = P;
    }
}

void insertAfter(List &L, address Prec, address P)
{
    if (Prec != Nil)
    {
        P->next = Prec->next;
        Prec->next = P;
    }
}

void insertLast(List &L, address P)
{
    if (L.First == Nil)
    {
        L.First = P;
        P->next = P;
    }
    else
    {
        address Q = L.First;
        while (Q->next != L.First)
        {
            Q = Q->next;
        }
        Q->next = P;
        P->next = L.First;
    }
}

void deleteFirst(List &L, address &P)
{
    if (L.First == Nil)
    {
        P = Nil;
    }
    else if (L.First->next == L.First)
    {
        P = L.First;
        L.First = Nil;
        P->next = Nil;
    }
    else
    {
        address Q = L.First;
        while (Q->next != L.First)
        {
            Q = Q->next;
        }
        P = L.First;
        L.First = P->next;
        Q->next = L.First;
        P->next = Nil;
    }
}

void deleteAfter(List &L, address Prec, address &P)
{
    if (Prec == Nil || L.First == Nil)
    {
        P = Nil;
        return;
    }
    P = Prec->next;
    if (P == Prec)
    {
        L.First = Nil;
    }
    else
    {
        if (P == L.First)
        {
            L.First = P->next;
        }
        Prec->next = P->next;
    }
    P->next = Nil;
}

void deleteLast(List &L, address &P)
{
    if (L.First == Nil)
    {
        P = Nil;
    }
    else if (L.First->next == L.First)
    {
        P = L.First;
        L.First = Nil;
        P->next = Nil;
    }
    else
    {
        address Q = L.First;
        while (Q->next->next != L.First)
        {
            Q = Q->next;
        }
        P = Q->next;
        Q->next = L.First;
        P->next = Nil;
    }
}

address findElm(List L, infotype x)
{
    if (L.First == Nil)
    {
        return Nil;
    }
    address P = L.First;
    do
    {
        if (P->info.nim == x.nim)
        {
            return P;
        }
        P = P->next;
    } while (P != L.First);
    return Nil;
}

void printInfo(List L)
{
    if (L.First == Nil)
    {
        cout << "List kosong" << endl;
        return;
    }
    address P = L.First;
    do
    {
        cout << "Nama : " << P->info.nama << endl;
        cout << "NIM : " << P->info.nim << endl;
        cout << "L/P : " << P->info.jenis_kelamin << endl;
        cout << "IPK : " << P->info.ipk << endl;
        cout << endl;
        P = P->next;
    } while (P != L.First);
}
```
### 3. main.cpp
```C++
#include "circularlist.h"

address createData(string nama, string nim, char jenis_kelamin, float ipk)
{
    infotype x;
    address P;
    x.nama = nama;
    x.nim = nim;
    x.jenis_kelamin = jenis_kelamin;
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
    createList(L);

    cout << "coba insert first, last, dan after" << endl;
    P1 = createData("Danu", "04", 'l', 4.0);
    insertFirst(L, P1);

    P1 = createData("Fahmi", "06", 'l', 3.45);
    insertLast(L, P1);

    P1 = createData("Bobi", "02", 'l', 3.71);
    insertFirst(L, P1);

    P1 = createData("Ali", "01", 'l', 3.3);
    insertFirst(L, P1);

    P1 = createData("Gita", "07", 'p', 3.75);
    insertLast(L, P1);

    x.nim = "02";
    P1 = findElm(L, x);
    P2 = createData("Cindi", "03", 'p', 3.5);
    insertAfter(L, P1, P2);

    x.nim = "07";
    P1 = findElm(L, x);
    P2 = createData("Hilmi", "08", 'p', 3.3);
    insertAfter(L, P1, P2);

    x.nim = "04";
    P1 = findElm(L, x);
    P2 = createData("Eli", "05", 'p', 3.4);
    insertAfter(L, P1, P2);

    printInfo(L);

    return 0;
}
```
### Output Unguided 2 :

##### Output 1
![Screenshot Output Unguided 2_1](https://github.com/lalunaad/PRAKTIKUMSTRUKTURDATA_LALUNA-AFRIL-DIASYIFA_109082500009/blob/main/Modul-13/Output/output%202%20-%20modul%2013.png?raw=true)

Program ini merealisasikan ADT *circular linked list* guna mengelola catatan mahasiswa (nama, NIM, jenis kelamin, dan IPK), dengan simpul paling ujung yang senantiasa mengarah balik ke simpul `First` agar rantai membentuk siklus tertutup. Mekanisme `insertFirst` dan `insertLast` menelusuri list hingga ke simpul terakhir untuk memperbarui *pointer* `next` supaya tetap mengait ke `First`, sementara `insertAfter` cukup merangkai ulang tautan pada simpul acuan `Prec`. Proses pencarian pada `findElm` serta pencetakan pada `printInfo` memanfaatkan iterasi `do-while` yang berhenti tepat saat penunjuk berputar kembali ke `First`, dengan `findElm` mengembalikan `Nil` apabila NIM yang dicari tidak ada. Pada fungsi utama, skenario `insertFirst`, `insertLast`, `insertAfter`, dan `findElm` diuji menggunakan delapan data mahasiswa, kemudian hasilnya dicetak lewat `printInfo` sesuai urutan NIM.


## Kesimpulan
Praktikum Modul 13 menunjukkan bahwa *multi linked list* efektif memodelkan hubungan data bertingkat secara dinamis melalui penempatan list anak di dalam setiap simpul induk, di mana penghapusan simpul induk harus disertai pembersihan seluruh elemen anaknya terlebih dahulu agar tidak terjadi kebocoran memori. Sementara itu, *circular linked list* menghubungkan simpul terakhir kembali ke simpul pertama (`First`) membentuk siklus tertutup tanpa ujung `NULL`, sehingga operasi penyisipan, penghapusan, pencarian, maupun penelusurannya memerlukan pengaturan *pointer* serta kondisi berhenti saat penunjuk kembali ke elemen awal. Seluruh implementasi ADT dalam C++ yang dipisahkan ke dalam berkas `.h`, `.cpp`, dan `main.cpp` juga terbukti mempermudah pengelolaan dan pengujian program secara modular.

## Referensi
[1] Laboratorium Informatika, Fakultas Informatika Telkom University. (2024). Modul 13: Multi Linked List, Praktikum Struktur Data. Bandung: Telkom University. 
