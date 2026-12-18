#include <algorithm>
#include <iostream>
#include <map>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <vector>

class Vuelo {
private:
    int numero;
    double limite;
    std::vector<double> pesos;

public:
    Vuelo(int nuevoNumero, double nuevoLimite) {
        if (nuevoLimite <= 0) {
            throw std::invalid_argument("limite invalido");
        }
        numero = nuevoNumero;
        limite = nuevoLimite;
    }

    void embarcar(double peso) {
        if (peso > 32) {
            throw std::invalid_argument("sobre 32 kg");
        }
        if (cargaTotal() + peso > limite) {
            throw std::runtime_error("bodega llena");
        }
        pesos.push_back(peso);
    }

    double cargaTotal() {
        return std::accumulate(pesos.begin(), pesos.end(), 0.0);
    }

    int pesadas() {
        return std::count_if(pesos.begin(), pesos.end(), [](double p) { return p > 23; });
    }

    double pesoEn(int posicion) {
        return pesos.at(posicion);
    }

    int getNumero() {
        return numero;
    }
};

class Turno {
public:
    Turno() {
        std::cout << "abre turno" << std::endl;
    }

    ~Turno() {
        std::cout << "cierra turno" << std::endl;
    }
};

void cargarLote(Vuelo* vuelo, std::vector<double> lote) {
    Turno turno;
    for (double peso : lote) {
        vuelo->embarcar(peso);
    }
    std::cout << "lote completo" << std::endl;
}

std::optional<int> buscarBanda(std::map<int, int> asignacion, int vuelo) {
    if (asignacion.count(vuelo) == 0) {
        return std::nullopt;
    }
    return asignacion[vuelo];
}

int main() {
    Vuelo vuelo(714, 60);
    std::vector<double> maletas = {23.0, 31.5, 12.0, 40.0};
    for (double peso : maletas) {
        try {
            vuelo.embarcar(peso);
            std::cout << "ok " << peso << std::endl;
        } catch (const std::invalid_argument& e) {
            std::cout << "rechazada: " << e.what() << std::endl;
        } catch (const std::runtime_error& e) {
            std::cout << "sin espacio: " << e.what() << std::endl;
        }
    }

    Vuelo otro(220, 50);
    std::vector<double> lote = {20.0, 33.0, 10.0};
    try {
        cargarLote(&otro, lote);
    } catch (const std::exception& e) {
        std::cout << "lote detenido: " << e.what() << std::endl;
    }
    std::cout << "carga 220: " << otro.cargaTotal() << std::endl;

    std::map<int, int> asignacion;
    asignacion[714] = 3;
    asignacion[220] = 0;
    std::optional<int> banda = buscarBanda(asignacion, 220);
    if (banda) {
        std::cout << "banda " << *banda << std::endl;
    } else {
        std::cout << "sin banda" << std::endl;
    }
    std::cout << buscarBanda(asignacion, 999).value_or(-1) << std::endl;
    if (asignacion[505] == 0) {
        std::cout << "505 sin asignar" << std::endl;
    }
    std::cout << "vuelos: " << asignacion.size() << std::endl;

    std::vector<double> pesos = {12.5, 23.0, 7.5};
    std::cout << std::accumulate(pesos.begin(), pesos.end(), 0) << std::endl;
    std::sort(pesos.begin(), pesos.end(), [](double a, double b) { return a > b; });
    std::cout << pesos[0] << " " << *std::max_element(pesos.begin(), pesos.end()) << std::endl;
    return 0;
}
