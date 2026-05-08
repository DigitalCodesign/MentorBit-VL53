/*

            ██████╗    ██╗    ██████╗    ██╗   ████████╗    █████╗    ██╗               
            ██╔══██╗   ██║   ██╔════╝    ██║   ╚══██╔══╝   ██╔══██╗   ██║               
            ██║  ██║   ██║   ██║  ███╗   ██║      ██║      ███████║   ██║               
            ██║  ██║   ██║   ██║   ██║   ██║      ██║      ██╔══██║   ██║               
            ██████╔╝   ██║   ╚██████╔╝   ██║      ██║      ██║  ██║   ███████╗          
            ╚═════╝    ╚═╝    ╚═════╝    ╚═╝      ╚═╝      ╚═╝  ╚═╝   ╚══════╝          
                                                                                        
     ██████╗    ██████╗    ██████╗    ███████╗   ███████╗   ██╗    ██████╗    ███╗   ██╗
    ██╔════╝   ██╔═══██╗   ██╔══██╗   ██╔════╝   ██╔════╝   ██║   ██╔════╝    ████╗  ██║
    ██║        ██║   ██║   ██║  ██║   █████╗     ███████╗   ██║   ██║  ███╗   ██╔██╗ ██║
    ██║        ██║   ██║   ██║  ██║   ██╔══╝     ╚════██║   ██║   ██║   ██║   ██║╚██╗██║
    ╚██████╗   ╚██████╔╝   ██████╔╝   ███████╗   ███████║   ██║   ╚██████╔╝   ██║ ╚████║
     ╚═════╝    ╚═════╝    ╚═════╝    ╚══════╝   ╚══════╝   ╚═╝    ╚═════╝    ╚═╝  ╚═══╝ 
        

@author Digital Codesign
@version 1.1.0
@date Fecha de creación: Enero de 2024
@date Fecha de versión: Mayo de 2026
@see Repositorio: https://github.com/DigitalCodesign/MentorBit-VL53
* @brief Descripción: 
    Esta librería está específicamente diseñada para ser utilizada junto con 
    el módulo MentorBit VL53 (basado en el sensor láser ToF VL53L1X). 
    Ha sido optimizada utilizando una arquitectura de empaquetado interno 
    ("Vendoring") basada en el motor de Pololu, eliminando dependencias 
    externas pesadas y garantizando el máximo rendimiento y eficiencia 
    de memoria para microcontroladores.
* @details Métodos principales:
    - MentorBitVL53        -> Constructor de la clase.
    - begin                -> Inicializador y configuración. Debe colocarse en el setup().
    - leerDistancia        -> Obtiene el valor de distancia medido por el sensor en milímetros (mm).
* Métodos extendidos y de control:
    - hayDatosListos       -> Verifica de forma no bloqueante si hay una nueva lectura disponible.
    - estaConectado        -> Comprueba si el sensor responde correctamente en el bus I2C.
    - configurarModoCorto  -> Configura el sensor para corto alcance (hasta 1.3m, alta inmunidad a la luz).
    - configurarModoLargo  -> Configura el sensor para largo alcance (hasta 4m en oscuridad).

 */

#include "MentorBitVL53.h"

/**
 * @brief Constructor de la clase MentorBitVL53.
 * Prepara el objeto para interactuar con el sensor de distancia láser (Time-of-Flight).
 */
MentorBitVL53::MentorBitVL53() : _last_distance(0) {}

/**
 * @brief Inicializa la comunicación I2C y enciende el sensor VL53L1X.
 * Aplica la secuencia de arranque del fabricante y establece la ventana de tiempo para las mediciones.
 * @param time_budget Tiempo asignado para cada medición en milisegundos (por defecto 200 ms).
 * Mayor tiempo aumenta la precisión y el alcance máximo, menor tiempo permite lecturas más rápidas.
 */
void MentorBitVL53::begin(uint16_t time_budget)
{

    Wire.begin();
    // Configuramos tiempo de espera para evitar bloqueo del código
    _VL53.setTimeout(500);
    // Iniciamos la secuencia de STM
    if (!_VL53.init()) return;
    // Por defecto, configuramos el sensor para aprovechar todo su potencial
    _VL53.setDistanceMode(VL53L1X::Long);
    _VL53.setMeasurementBudget(time_budget * 1000);
    _VL53.startContinuous(time_budget);

}

/**
 * @brief Comprueba si el sensor está conectado correctamente al bus I2C.
 * Verifica la comunicación leyendo el ID del hardware del sensor.
 * @return true si el sensor responde y es el modelo correcto, false en caso contrario.
 */
bool MentorBitVL53::estaConectado() const
{

    // Pedimos el modelo del sensor para saber si sigue conectado
    Wire.beginTransmission(0x29);
    Wire.write(0x01);
    Wire.write(0x0F);
    Wire.endTransmission(false);
    Wire.requestFrom(0x29, 2);
    if (Wire.available() == 2) {
        uint16_t id = (Wire.read() << 8) | Wire.read();
        return (id == 0xEACC);
    }
    return false

}

/**
 * @brief Verifica de forma no bloqueante si el sensor ha terminado de calcular una nueva distancia.
 * Ideal para usar dentro de la función loop() sin detener la ejecución de otro código.
 * @return true si hay una nueva lectura lista para ser obtenida, false si el láser sigue midiendo.
 */
bool MentorBitVL53::hayDatosListos() const
{

    // Internamente la librería VL53L1X.h no marca el método como const aunque no modifica la clase, por lo que usamos const_cast.
    return const_cast<VL53L1X&>(_VL53).dataReady();

}

/**
 * @brief Configura el sensor en modo de Corto Alcance (Short Range).
 * La distancia máxima medible es de aproximadamente 1.3 metros. 
 * Este modo es altamente inmune a la interferencia de la luz ambiental (como el sol).
 */
void MentorBitVL53::configurarModoCorto()
{

    _VL53.setDistanceMode(VL53L1X::Short);

}

/**
 * @brief Configura el sensor en modo de Largo Alcance (Long Range).
 * Permite medir distancias de hasta 4 metros en la oscuridad. 
 * Nota: La luz ambiental intensa o el sol directo pueden reducir significativamente este alcance máximo.
 */
void MentorBitVL53::configurarModoLargo()
{

    _VL53.setDistanceMode(VL53L1X::Long);

}

/**
 * @brief Obtiene la última distancia medida por el sensor.
 * Si se llama a este método antes de que hayDatosListos() sea true, devolverá la medición anterior.
 * @return Distancia medida en milímetros (mm).
 */
uint16_t MentorBitVL53::leerDistancia()
{

    // Solo pedimos datos nuevos al sensor si realmente los tiene listos
    if (hayDatosListos()) _last_distance = _VL53.read();
    // Devolvemos el último dato válido conocido
    return _last_distance;

}
