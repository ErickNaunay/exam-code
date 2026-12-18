// Fragmento 1: se escribe en main del Listado 1, justo después de la línea 163.
{
    Banda norte(1, centro);
    Banda sur(2, centro);
}

// Fragmento 2: se escribe en el Listado 1, antes de main.
class Cinta : public Equipo {
};

class Bascula : public Equipo {
};

class EstacionCheckIn : public Cinta, public Bascula {
};

// Fragmento 3: se escribe en el Listado 2, antes de main.
class Control {
public:
    virtual bool aprueba(double peso) = 0;
    virtual int prioridad() = 0;
    virtual ~Control() {
    }
};

class ControlMano: public Control {
public:
    bool aprueba(double peso) override {
        return peso <= 10;
    }
};

// Fragmento 4: se escribe al final de main del Listado 3, antes de return.
try {
    vuelo.pesoEn(9);
} catch (const std::exception& e) {
    std::cout << "error general" << std::endl;
} catch (const std::out_of_range& e) {
    std::cout << "posicion inexistente" << std::endl;
}

// Fragmento 5: se escribe al final de main del Listado 3, antes de return.
std::vector<double> carga;
carga.reserve(3);
carga.push_back(12.5);
carga.push_back(23.0);
carga.push_back(7.5);
double* primero = &carga[0];
carga.push_back(30.0);
std::cout << carga.capacity() << " " << *primero << std::endl;

// Fragmento 6: se escribe en el Listado 3, antes de main.
void imprimirVuelo(const Vuelo& vuelo) {
    std::cout << vuelo.getNumero() << std::endl;
}
