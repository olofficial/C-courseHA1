#include <vector>
#include "matrix.h"
#include <iostream>
using namespace std;

int main() {
    double a;
    cout << "Write the value of a (between 0 and 1)" << endl;
    cin >> a;
    if (a < 0.0 || a > 1.0) {
        cout << "invalid value of a!" << endl;
        return 1;
    }
    Matrix m(20, 20);
    m.populate_comp_coords();
    m.populate_phys_coords(a);
    m.save_matrix(true, "C:/skola/C++/comp.csv");
    m.save_matrix(false, "C:/skola/C++/phys.csv");
}
