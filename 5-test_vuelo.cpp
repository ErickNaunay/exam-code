#include <gtest/gtest.h>
#include "vuelo.h"

TEST(Vuelo, EmbarcaMaletaValida) {
    Vuelo vuelo(714, 60);
    vuelo.embarcar(23);
    EXPECT_TRUE(vuelo.cargaTotal() > 0);
}

TEST(Vuelo, RechazaSobrepeso) {
    Vuelo vuelo(714, 60);
    EXPECT_THROW(vuelo.embarcar(40), std::exception);
}

TEST(Vuelo, CuentaPesadas) {
    Vuelo vuelo(714, 100);
    vuelo.embarcar(24);
    vuelo.embarcar(10);
    EXPECT_EQ(vuelo.pesadas(), 1);
}
