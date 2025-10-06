#include <iostream>
#include <deque>
#include <cstdlib>  
#include <ctime>    
#include  <omp.h> 

using namespace std;

int main(int argc, char* argv[]) {
    int m = atoi(argv[1]); // filas
    int n = atoi(argv[2]); // columnas
    srand(time(nullptr));

    deque<deque<int>> A(m, deque<int>(n));
    deque<int> x(n), y(m, 0);

    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j)
            A[i][j] = rand() % 10;

    for (int j = 0; j < n; ++j)
        x[j] = rand() % 10;

    // Calcular y = A * x
    #pragma omp parallel for 
    for (int i = 0; i < m; ++i) {
        int tmp = 0;
        int j=0;
        for (j = 0; j < n; ++j)
            tmp += A[i][j] * x[j];
        y[i] = tmp;
    }

    // Mostrar resultados
    cout << "Matriz A (" << m << "x" << n << "):\n";
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j)
            cout << A[i][j] << " ";
        cout << "\n";
    }

    cout << "Vector x:\n";
    for (int j = 0; j < n; ++j) cout << x[j] << " ";
    cout << "\n";

    cout << "Resultado y = A * x:\n";
    for (int i = 0; i < m; ++i) cout << y[i] << " ";
    cout << "\n";

    return 0;
}