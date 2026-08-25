// Include de herramientas necesarias
#include <vector>
#include <string>
#include <iostream>
#include <algorithm>
#include <limits>
 
// Programa: Problema del domiciliario (TSP) resuelto por Fuerza Bruta
// Complejidad: O(n!)  (aquí, al fijar el punto de partida, queda en O((n-1)!) )
 
int main() {
 
    // Matriz de distancias entre puntos (a,b,c,d,e,f)
    const std::vector<std::vector<float>> lengthBetweenPlaces = {
        /*      a  b  c  d  e  f */
        /*a*/ { 0, 2, 3, 4, 5, 6 },
        /*b*/ { 1, 0, 3, 4, 5, 6 },
        /*c*/ { 1, 2, 0, 4, 5, 6 },
        /*d*/ { 1, 2, 3, 0, 5, 6 },
        /*e*/ { 1, 2, 3, 4, 0, 6 },
        /*f*/ { 1, 2, 3, 4, 5, 0 }
    };
 
    std::vector<std::string> places = { "a", "b", "c", "d", "e", "f" };
 
    // El domiciliario siempre inicia y termina en el mismo punto (places[0] = "a"),
    // así que solo necesitamos permutar los clientes restantes: b, c, d, e, f.
    std::vector<int> indicesAVisitar = { 1, 2, 3, 4, 5 }; // índices de b..f
 
    float mejorDistancia = std::numeric_limits<float>::max();
    std::vector<int> mejorRuta;
    long long totalPermutaciones = 0;
 
    // Ordenamos primero para que next_permutation recorra TODAS las permutaciones
    std::sort(indicesAVisitar.begin(), indicesAVisitar.end());
 
    do {
        // Construimos la ruta completa: a -> (permutación) -> a
        float distanciaActual = 0.0f;
        int puntoAnterior = 0; // arrancamos en "a" (índice 0)
 
        for (int idx : indicesAVisitar) {
            distanciaActual += lengthBetweenPlaces[puntoAnterior][idx];
            puntoAnterior = idx;
        }
        // Regreso al punto inicial
        distanciaActual += lengthBetweenPlaces[puntoAnterior][0];
 
        totalPermutaciones++;
 
        if (distanciaActual < mejorDistancia) {
            mejorDistancia = distanciaActual;
            mejorRuta = indicesAVisitar;
        }
 
    } while (std::next_permutation(indicesAVisitar.begin(), indicesAVisitar.end()));
 
    // Mostramos resultados
    std::cout << "Total de rutas evaluadas: " << totalPermutaciones << std::endl;
    std::cout << "Mejor ruta encontrada: " << places[0];
    for (int idx : mejorRuta) {
        std::cout << " -> " << places[idx];
    }
    std::cout << " -> " << places[0] << std::endl;
 
    std::cout << "Distancia total minima: " << mejorDistancia << std::endl;
 
    return 0;
}