#include "instrumento.hpp"

#include <cmath>
#include <iomanip>
#include <ostream>

std::int32_t corriente_centesimas(int codigo) {
    const std::int32_t centrado = codigo - 32768;
    const std::int32_t centesimas = (centrado / 20) * 100;
    return centesimas;
}

// P6: implementad el constructor y los métodos de Instrumento con la ruta
// privada y las operaciones sobre archivos que ya usa adquirir().
Instrumento::Instrumento(const std::string& ruta) : ruta_(ruta) {}

void Instrumento::aplicar_consignas(int dac0, int dac1) const {
    escribir(ruta_ + "/dac0", dac0);
    escribir(ruta_ + "/dac1", dac1);
}

void Instrumento::disparar() const {
    escribir(ruta_ + "/trigger", 1);
}

std::pair<int, int> Instrumento::leer_canales() const {
    const int adc0 = leer_adc(ruta_ + "/adc0");
    const int adc1 = leer_adc(ruta_ + "/adc1");
    return {adc0, adc1};
}

void adquirir(const Opciones& o, std::ostream& salida) {
    // P6: construid un Instrumento con la ruta solicitada.
    const Instrumento instrumento(o.ruta);
    salida << "paso,repeticion,dac0,dac1,adc0,adc1,i0_nA,i1_nA,dif_nA\n";
    salida << std::fixed << std::setprecision(2);
    const int pasos = o.barrido ? o.pasos : 1;
    for (int paso = 0; paso < pasos; ++paso) {
        // TODO: calcula el código del barrido con ambos extremos y redondeo.
        const int rampa = (o.barrido && pasos > 1) ? static_cast<int>(std::lround(4095.0 * paso / (pasos - 1))) : 0;
        const int dac0 = o.barrido ? rampa : o.dac0;
        const int dac1 = o.barrido ? rampa : o.dac1;
        // P6: sustituid esta escritura por un método que aplique ambas consignas.
        //escribir(o.ruta + "/dac0", dac0);
        instrumento.aplicar_consignas(dac0, dac1);
        for (int rep = 0; rep < o.repeticiones; ++rep) {
            // P6: usad el objeto para disparar y después leer ambos canales.
            //escribir(o.ruta + "/trigger", 1);
            //const int adc0 = leer_adc(o.ruta + "/adc0");
            //const int adc1 = leer_adc(o.ruta + "/adc1");
            instrumento.disparar();
            const auto [adc0, adc1] = instrumento.leer_canales();
            const std::int32_t i0_centesimas = corriente_centesimas(adc0);
            const std::int32_t i1_centesimas = corriente_centesimas(adc1);
            const std::int32_t diferencia_centesimas = i0_centesimas - i1_centesimas;
            salida << paso << ',' << rep << ',' << dac0 << ',' << dac1 << ','
                   << adc0 << ',' << adc1 << ',' << i0_centesimas / 100.0 << ','
                   << i1_centesimas / 100.0 << ',' << diferencia_centesimas / 100.0 << '\n';
        }
    }
}
