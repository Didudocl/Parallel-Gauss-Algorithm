/*
 * g++ -std=c++11 -o paralelo paralelo.cpp
 * uso: ./paralelo <tam_vector> <num_threads>
 */

#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
using namespace std;
using namespace std::chrono;

long long gauss_sum(long long n);
void imprimir_resultados(const vector<long long> &resultados);
void gauss_rango(long long start, long long end, vector<long long> &resultados);

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        cout << "Uso: " << argv[0] << " <tamaño_vector> <num_threads>\n";
        return 1;
    }

    long long N = stoll(argv[1]);
    int num_threads = stoi(argv[2]);
    vector<long long> resultados(N);

    long long range = N / num_threads;
    long long remainder = N % num_threads;
    vector<thread> threads;

    auto start_t = high_resolution_clock::now();

    for (int i = 0; i < num_threads; i++)
    {
        long long inicio = i * range + 1;
        long long fin = (i == num_threads - 1) ? (i + 1) * range + remainder : (i + 1) * range;
        cout << "Hebra " << i << " procesando rango: " << inicio << " a " << fin << endl;
        threads.emplace_back(gauss_rango, inicio, fin, ref(resultados));
    }

    for (auto &t : threads)
        t.join();

    auto elapsed = high_resolution_clock::now() - start_t;
    cout << "Tiempo paralelo con " << num_threads << " threads: "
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

void gauss_rango(long long start, long long end, vector<long long> &resultados)
{
    for (long long i = start; i <= end; i++)
    {
        resultados[i - 1] = gauss_sum(i);
    }
}