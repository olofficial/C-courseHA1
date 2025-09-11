#include <vector>
#include <generator>
using namespace std;
class Matrix {
    public:
        int M; //rows of computational domain
        int N; //cols of computational domain

        //given that xi and eta are both on the interval [0, 1]
        float comp_min = 0.0;
        float comp_max = 1.0;

        //constant a
        float a = 0.1;

        vector<vector<vector<float>>> comp_coords; //computational domain coordinates (xi, eta)
        vector<vector<vector<float>>> phys_coords; //physical domain coordinates (x, y)

        //populates comp_coords (2D vector) with coordinates xi, eta
        //basically a mapping i, j -> xi, eta
        void populate_comp_coords(){
            //going with the notation of i, j as discretized steps
            for (int i = 0; i < M; i++){
                for (int j = 0; j < N; j++){
                    float xi = (comp_max - comp_min) * j / N;
                    float eta = (comp_max - comp_min) * i / M;
                    comp_coords[i][j] = {xi, eta};
                }
            }
        }
        
        //in this assignment, r only transforms eta => x = xi on the physical domain. Therefore only y is returned by the method r_y.
        float r_y(float xi, float eta, float a){
            if (eta == 0.0) {
                return 4.0 * a * (xi - 1.0) * xi;
            } else if (eta == 1.0){
                return 1.0 - 4.0 * a * (xi - 1.0) * xi;
            } else {
                return eta; //on the inner computational domain, eta = y
            }
        }
        
        //transform computational domain coordinates (xi, eta) -> (x, y)
        void populate_phys_coords(float a){
            //again, going with the notation of i, j as discretized steps
            for (int i = 0; i < M; i++){
                for (int j = 0; j < N; j++){
                    float xi = comp_coords[i][j][0];
                    float eta = comp_coords[i][j][1];
                    float x = xi;
                    float y = r_y(xi, eta, a);
                }
            }
        }
};