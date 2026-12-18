#include <iostream>
#include <memory>
#include <vector>

class Etiqueta {
private:
    int codigo;
    double peso;

public:
    Etiqueta(int nuevoCodigo, double nuevoPeso) {
        codigo = nuevoCodigo;
        if (nuevoPeso < 0 || nuevoPeso > 32) {
            nuevoPeso = 0;
        }
        peso = nuevoPeso;
    }

    bool setPeso(double nuevoPeso) {
        if (nuevoPeso < 0 || nuevoPeso > 32) {
            return false;
        }
        peso = nuevoPeso;
        return true;
    }

    int getCodigo() {
        return codigo;
    }

    double getPeso() {
        return peso;
    }

    Etiqueta operator+(Etiqueta otra) {
        Etiqueta grupo(codigo, peso + otra.peso);
        return grupo;
    }
};

std::ostream& operator<<(std::ostream& os, Etiqueta e) {
    os << "Maleta " << e.getCodigo() << " (" << e.getPeso() << " kg)";
    return os;
}

class Bitacora {
private:
    int* eventos;
    int capacidad;
    int usados;

public:
    Bitacora() {
        capacidad = 4;
        eventos = new int[capacidad];
        usados = 0;
        std::cout << "[Bitacora]" << std::endl;
    }

    bool anotar(int evento) {
        if (eventos == nullptr || usados >= capacidad) {
            return false;
        }
        eventos[usados] = evento;
        usados = usados + 1;
        return true;
    }

    int getUsados() {
        return usados;
    }

    Bitacora(Bitacora&& otra) {
        eventos = otra.eventos;
        capacidad = otra.capacidad;
        usados = otra.usados;
        otra.eventos = nullptr;
        otra.capacidad = 0;
        otra.usados = 0;
    }

    ~Bitacora() {
        delete[] eventos;
        std::cout << "[~Bitacora " << usados << "]" << std::endl;
    }
};

class Centro {
private:
    int reportes;

public:
    Centro() {
        reportes = 0;
    }

    void reportar() {
        reportes = reportes + 1;
    }

    ~Centro() {
        std::cout << "[~Centro " << reportes << "]" << std::endl;
    }
};

class Equipo {
private:
    int numero;

public:
    Equipo() {
        numero = 0;
        std::cout << "[Equipo]" << std::endl;
    }

    void setNumero(int nuevoNumero) {
        numero = nuevoNumero;
    }

    int getNumero() {
        return numero;
    }

    ~Equipo() {
        std::cout << "[~Equipo " << numero << "]" << std::endl;
    }
};

class Banda : public Equipo {
private:
    Bitacora bitacora;
    std::shared_ptr<Centro> centro;
    int maletas;

public:
    Banda(int n, std::shared_ptr<Centro> c) {
        setNumero(n);
        centro = std::move(c);
        maletas = 0;
        std::cout << "[Banda " << n << "]" << std::endl;
    }

    void cargar(Etiqueta e) {
        maletas = maletas + 1;
        bitacora.anotar(e.getCodigo());
        centro->reportar();
    }

    int getMaletas() {
        return maletas;
    }

    ~Banda() {
        std::cout << "[~Banda " << getNumero() << "]" << std::endl;
    }
};

int main() {
    Etiqueta a(101, 23.0);
    Etiqueta b(102, 15.0);
    std::cout << a + b << std::endl;

    auto centro = std::make_shared<Centro>();
    auto banda = std::make_unique<Banda>(3, centro);
    Banda* vista = banda.get();
    banda->cargar(a);
    banda->cargar(b);
    std::cout << "use_count: " << centro.use_count() << std::endl;

    Bitacora b1;
    b1.anotar(7);
    Bitacora b2(std::move(b1));
    std::cout << b1.getUsados() << " " << b2.getUsados() << std::endl;

    std::unique_ptr<Banda> otra = std::move(banda);
    std::cout << (banda == nullptr) << " " << vista->getMaletas() << std::endl;
    otra = nullptr;
    std::cout << "Fin de main" << std::endl;
    return 0;
}
