#include <iostream>
#include <memory>
#include <vector>

class Escaner {
public:
    virtual int segundos(double peso) {
        if (peso > 23) {
            return 15;
        }
        return 10;
    }

    void informar(double peso) {
        std::cout << segundos(peso) << " s" << std::endl;
    }

    ~Escaner() {
        std::cout << "[~Escaner]" << std::endl;
    }
};

class RayosX : public Escaner {
public:
    int segundos(double peso) override {
        if (peso > 30) {
            return 6;
        }
        return 4;
    }

    ~RayosX() {
        std::cout << "[~RayosX]" << std::endl;
    }
};

class Manual : public Escaner {
public:
    int segundos(int peso) {
        return 30 + peso;
    }
};

class IAlerta {
public:
    virtual void avisar(int codigo) = 0;
    virtual ~IAlerta() {
    }
};

class AlertaPantalla: public IAlerta {
public:
    void avisar(int codigo) override {
        std::cout << "Pantalla: maleta " << codigo << std::endl;
    }
};

class Supervisor {
private:
    std::unique_ptr<IAlerta> alerta;

public:
    Supervisor(std::unique_ptr<IAlerta> a) {
        alerta = std::move(a);
    }

    void revisar(int codigo, double peso) {
        if (peso > 23) {
            alerta->avisar(codigo);
        }
    }
};

template <typename T>
T masPesado(T a, T b) {
    if (a > b) {
        return a;
    }
    return b;
}

template <typename T>
class Registro {
private:
    std::vector<T> valores;

public:
    void agregar(T valor) {
        valores.push_back(valor);
    }

    T total() {
        T suma = 0;
        for (T valor : valores) {
            suma = suma + valor;
        }
        return suma;
    }
};

int main() {
    std::unique_ptr<Escaner> escaneres[2];
    escaneres[0] = std::make_unique<RayosX>();
    escaneres[1] = std::make_unique<Manual>();
    for (int i = 0; i < 2; i++) {
        escaneres[i]->informar(18.5);
    }

    Supervisor supervisor(std::make_unique<AlertaPantalla>());
    supervisor.revisar(301, 27.0);

    std::cout << masPesado(12.5, 20.0) << std::endl;
    Registro<double> kilos;
    kilos.agregar(23.5);
    kilos.agregar(18.7);
    std::cout << kilos.total() << std::endl;
    return 0;
}
