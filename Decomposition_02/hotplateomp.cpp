#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <omp.h>

class HotPlate {
private:
    int size;
    std::vector<std::vector<double>> plate;
    std::vector<std::vector<double>> new_plate;
    
public:
    HotPlate(int n) : size(n) {
        plate.resize(size, std::vector<double>(size, 0.0));
        new_plate.resize(size, std::vector<double>(size, 0.0));
        
        setBoundaryConditions();
    }
    
    void setBoundaryConditions() {
        #pragma omp parallel for
        for (int i = 0; i < size; i++) {
            plate[0][i] = 100.0;           
            plate[size-1][i] = 100.0;      
            new_plate[0][i] = 100.0;
            new_plate[size-1][i] = 100.0;
        }
        
        #pragma omp parallel for
        for (int i = 0; i < size; i++) {
            plate[i][0] = 100.0;           
            plate[i][size-1] = 100.0;      
            new_plate[i][0] = 100.0;
            new_plate[i][size-1] = 100.0;
        }
    }
    
    double calculateNewValue(int x, int y) {
        return (plate[x+1][y] + plate[x-1][y] + plate[x][y+1] + plate[x][y-1] + (4 * plate[x][y])) / 8.0;
    }
    
    bool hasConverged(int x, int y) {
        double average = (plate[x+1][y] + plate[x-1][y] + plate[x][y+1] + plate[x][y-1]) / 4.0;
        return std::abs(plate[x][y] - average) <= 0.1;
    }
    
    int countFifty(){
        int count = 0;
        #pragma omp parallel for reduction(+:count)
        for (int i = 1; i < size - 1; i++) {
            for (int j = 1; j < size - 1; j++) {
                if (plate[i][j] > 50) {
                    count++;
                }
            }
        }
        return count;
    }

    int simulate() {
        int iterations = 0;
        const int max_iterations = 10000;
        bool changed;
        
        int num_threads = omp_get_max_threads();
        std::cout << "Usando " << num_threads << " hilos" << std::endl;
        
        do {
            changed = false;
            iterations++;
            
            #pragma omp parallel for
            for (int i = 1; i < size - 1; i++) {
                for (int j = 1; j < size - 1; j++) {
                    new_plate[i][j] = calculateNewValue(i, j);
                }
            }
            
            
            int hot_cells = 0;
            
            #pragma omp parallel for reduction(+:hot_cells)
            for (int i = 1; i < size - 1; i++) {
                for (int j = 1; j < size - 1; j++) {
                    plate[i][j] = new_plate[i][j];
                    if (!hasConverged(i, j)) {
                        #pragma omp atomic write
                        changed = true;
                        hot_cells++;
                    }
                }
            }
            
            if (iterations % 20 == 0 || iterations == 1) {
                int stable_cells = countHotCells();
                #pragma omp master
                {
                    std::cout << "Iteración " << iterations << ": " 
                              << stable_cells << " celdas estables" << std::endl;
                }
            }
            
            if (iterations >= max_iterations) {
                #pragma omp master
                {
                    std::cout << "Máximo número de iteraciones alcanzado" << std::endl;
                }
                break;
            }
            
        } while (changed);
        
        return countHotCells();
    }
    
    int countHotCells() {
        int count = 0;
        #pragma omp parallel for reduction(+:count)
        for (int i = 1; i < size - 1; i++) {
            for (int j = 1; j < size - 1; j++) {
                if (hasConverged(i, j)) {
                    count++;
                }
            }
        }
        return count;
    }
    
    void printPlate(int step = 1) {
        std::cout << "\nEstado de la placa (cada " << step << " puntos):" << std::endl;
        for (int i = 0; i < size; i += step) {
            for (int j = 0; j < size; j += step) {
                std::cout << std::fixed << std::setprecision(1) 
                          << std::setw(6) << plate[i][j];
            }
            std::cout << std::endl;
        }
    }
    
};

int main(int argc, char** argv) {
    int size = atoi(argv[1]);
    
    omp_set_dynamic(0);  
    
    HotPlate hotPlate(size);
    double start_time = omp_get_wtime();
    int hotCells = hotPlate.simulate();
    double end_time = omp_get_wtime();
    hotPlate.printPlate();

    std::cout << "Número total de celdas estables (convergidas): " << hotCells << std::endl;
    std::cout << "Número total de celdas inestables (sin converger): " << ((size - 2) * (size - 2)) - hotCells << std::endl;
    std::cout << "Porcentaje de celdas estables: " 
              << (hotCells * 100.0) / ((size-2) * (size-2)) 
              << "%" << std::endl;
    std::cout << "Porcentaje de celdas inestables: " 
              << ((((size - 2) * (size - 2)) - hotCells )* 100.0) / ((size-2) * (size-2)) 
              << "%" << std::endl;
    std::cout << "Número total de celdas calientes (Temperatura por encima de 50°): " << hotPlate.countFifty() << std::endl; 
    std::cout << "Número total de celdas frías (Temperatura por debajo de 50°): " << ((size - 2) * (size - 2)) - hotPlate.countFifty() << std::endl;         
    std::cout << "Porcentaje de celdas calientes: " 
              << (hotPlate.countFifty() * 100.0) / ((size-2) * (size-2)) 
              << "%" << std::endl;
    std::cout << "Porcentaje de celdas frías: " 
              << ((((size - 2) * (size - 2)) - hotPlate.countFifty())* 100.0) / ((size-2) * (size-2)) 
              << "%" << std::endl;
    std::cout << "\nTiempo de ejecución: " << (end_time - start_time) << " segundos" << std::endl;
    return 0;
}