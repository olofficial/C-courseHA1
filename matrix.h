#include <vector>
#include <array>
#include <string>
#include <fstream>
#include <iomanip>
#include <iostream> //for debugging
using namespace std;
class Matrix {
    public:
        int M; //rows of computational domain
        int N; //cols of computational domain

        //given that xi and eta are both on the interval [0, 1]
        double comp_min = 0.0;
        double comp_max = 1.0;

        vector<vector<array<double, 2>>> comp_coords; //computational domain coordinates (xi, eta)
        vector<vector<array<double, 2>>> phys_coords; //physical domain coordinates (x, y)

        //from what I understand, this is equivalent to __init__ in Python
        //m + 1 and n + 1 to add boundaries => m - 1 * n - 1 interior points
        Matrix (int m, int n) : M(m), N(n), comp_coords(m + 1, vector<array<double,2>>(n + 1, {0.0, 0.0})), phys_coords(m + 1, vector<array<double,2>>(n + 1, {0.0, 0.0})) {} 

        //populates comp_coords (2D vector) with coordinates xi, eta
        //basically a mapping i, j -> xi, eta
        void populate_comp_coords(){
            //going with the notation of i, j as discretized steps
            for (int i = 0; i < M + 1; i++){
                for (int j = 0; j < N + 1; j++){
                    double xi = (comp_max - comp_min) * j / N;
                    double eta = (comp_max - comp_min) * i / M;
                    comp_coords[i][j] = {xi, eta}; //overwrites the coordinate array at index i, j in comp_coords
                }
            }
        }
        
        //in this assignment, r only transforms eta => x = xi on the physical domain. Therefore only y is returned by the method r_y.
        double r_y(double xi, double eta, double a){
            return eta + 4.0 * a * xi * (xi - 1) * (1 - 2 * eta);
        }
        
        //transform computational domain coordinates (xi, eta) -> (x, y)
        void populate_phys_coords(double a){
            //again, going with the notation of i, j as discretized steps
            for (int i = 0; i < M + 1; i++){
                for (int j = 0; j < N + 1; j++){
                    double xi = comp_coords[i][j][0];
                    double eta = comp_coords[i][j][1];
                    double x = xi;
                    double y = r_y(xi, eta, a);
                    phys_coords[i][j] = {x, y};
                }
            }
        }
        
        //save matrix to csv method, boolean comp indicates whether computational grid (true) or physical grid (false) is to be saved
        bool save_matrix(bool comp, string path) const {
            ofstream f(path);
            if (!f) {
                cout << "not f";
                return false;
            }
            vector<vector<array<double, 2>>> coords;
            //choosing the relevant matrix and creating csv headers
            if (comp == true) {
                coords = comp_coords;
                f << "i,j,xi,eta\n";
            } else {
                coords = phys_coords;
                f << "i,j,x,y\n";
            }
            f << setprecision(6); //sets the amount of decimals to 3 for ease of interpretation
            for (int i = 0; i < M + 1; i++){
                for (int j = 0; j < N + 1; j++){
                    f << i << "," << j << "," << coords[i][j][0] << "," << coords[i][j][1] << "\n";
                }
            }
            return true;
        }
};