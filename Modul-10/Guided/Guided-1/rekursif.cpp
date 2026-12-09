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
