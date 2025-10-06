#include <iostream>
#include <deque>
#include <cstdlib>  
#include <ctime>    
#include  <omp.h> 
using namespace std;

int main(int argc, char* argv[]) {
    int m = atoi(argv[1]); // filas
    int n = atoi(argv[2]); // columnas
    int p = atoi(argv[3]); // columnas
    srand(time(nullptr));

    deque<deque<int>> A(m, deque<int>(n));
    deque<deque<int>> B(n, deque<int>(p));
    deque<deque<int>> C(m, deque<int>(p,0));
    deque<deque<int>> D(m, deque<int>(n,0));
    deque<deque<int>> E(n, deque<int>(m,0));


    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j)
            A[i][j] = rand() % 10;

    for (int i = 0; i < n; ++i)
        for (int j = 0; j < p; ++j)
            B[i][j] = rand() % 10;
    
    #pragma omp parallel sections
        // Calcular C = A * B
        #pragma omp section
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < p; ++j)
                for (int k = 0; k < n; ++k)
                    C[i][j] += A[i][k] * B[k][j];


        // Calcular D = A+B
        #pragma omp section
        if ((m == n)&&(n == p)){
            for (int i = 0; i < m; ++i)
                for (int j = 0; j < n; ++j)
                    D[i][j] = A[i][j] + B[i][j];
        }
        // Calcular traspuesta
        #pragma omp section
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j)
                E[j][i] = A[i][j];
    

    // Mostrar resultados
    cout << "Matriz A (" << m << "x" << n << "):\n";
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j)
            cout << A[i][j] << " ";
        cout << "\n";
    }
    cout << "Matriz B (" << n << "x" << p << "):\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < p; ++j)
            cout << B[i][j] << " ";
        cout << "\n";
    }
    cout << "Matriz C (" << m << "x" << p << "):\n";
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < p; ++j)
            cout << C[i][j] << " ";
        cout << "\n";
    }
    if ((m == n)&&(n == p)){
        cout << "Matriz D (" << m << "x" << n << "):\n";
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j)
                cout << D[i][j] << " ";
            cout << "\n";
        }

    cout << "Matriz E (" << n << "x" << m << "):\n";
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j)
            cout << E[i][j] << " ";
        cout << "\n";
    }
    }

    return 0;
}
