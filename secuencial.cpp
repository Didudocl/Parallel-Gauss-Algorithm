/*
 * g++ -std=c++11 -o secuencial secuencial.cpp
 * uso: ./secuencial <tam_vector>
 */

#include <iostream>
#include <vector>
#include <chrono>
using namespace std;
using namespace std::chrono;

long long gauss_sum(long long n);
void imprimir_resultados(const vector<long long> &resultados);

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        cout << "Uso: " << argv[0] << " <tamaño_vector>\n";
        return 1;
    }

    long long N = stoll(argv[1]);
    vector<long long> resultados(N);

    auto start_t = high_resolution_clock::now();

    for (int i = 1; i <= N; i++)
    {
        resultados[i - 1] = gauss_sum(i);
    }

    auto elapsed = high_resolution_clock::now() - start_t;
    cout << "Tiempo secuencial: "
         << duration<double>(elapsed).count() << " segundos.\n";

    imprimir_resultados(resultados);

    return 0;
}

long long gauss_sum(long long n)
{
    return (n * (n + 1)) / 2;
}

void imprimir_resultados(const vector<long long> &resultados)
{
    long long N = resultados.size();

    if (N <= 100)
    {
        for (long long i = 0; i < N; i++)
            cout << "Gauss(" << i + 1 << ") = " << resultados[i] << endl;
    }
    else
    {
        cout << "--- Primeros 10 resultados ---\n";
        for (long long i = 0; i < 10; i++)
            cout << "Gauss(" << i + 1 << ") = " << resultados[i] << endl;

        cout << "--- Últimos 10 resultados ---\n";
        for (long long i = N - 10; i < N; i++)
            cout << "Gauss(" << i + 1 << ") = " << resultados[i] << endl;
    }
}