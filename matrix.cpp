#include <vector>
using namespace std;
class Matrix {
    public:
        int M; //rows
        int N; //cols
        vector<vector<float>> comp_coords; //computational domain coordinates (xi, eta)
        vector<vector<float>> phys_coords; //physical domain coordinates (x, y)
};