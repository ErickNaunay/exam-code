#include <atomic>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

class Clasificador {
private:
    int procesadas;
    std::atomic<int> rechazadas;
    int cupo;
    std::vector<int> codigos;
    std::mutex candado;

public:
    Clasificador(int cupoInicial) {
        procesadas = 0;
        rechazadas = 0;
        cupo = cupoInicial;
    }

    void procesar(int codigo) {
        procesadas = procesadas + 1;
        std::lock_guard<std::mutex> guardia(candado);
        codigos.push_back(codigo);
    }

    void rechazar() {
        rechazadas++;
    }

    bool reservarCupo() {
        if (cupo > 0) {
            std::lock_guard<std::mutex> guardia(candado);
            cupo = cupo - 1;
            return true;
        }
        return false;
    }

    void imprimir() {
        std::cout << procesadas << " " << rechazadas << " " << codigos.size() << std::endl;
    }
};

void banda(Clasificador* clasificador, int primerCodigo, int cantidad) {
    for (int i = 0; i < cantidad; i++) {
        clasificador->procesar(primerCodigo + i);
        if (i % 10 == 0) {
            clasificador->rechazar();
        }
    }
}

int main() {
    Clasificador clasificador(100);
    std::thread norte(banda, &clasificador, 100000, 50000);
    std::thread sur(banda, &clasificador, 200000, 50000);
    norte.join();
    sur.join();
    clasificador.imprimir();
    return 0;
}
