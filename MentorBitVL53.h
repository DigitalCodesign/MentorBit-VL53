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

#ifndef MentorBitVL53_h
#define MentorBitVL53_h

#include <Arduino.h>
#include <Wire.h>
#include "VL53L1X.h"

    class MentorBitVL53
    {

        public:

            MentorBitVL53();
            void begin(uint16_t time_budget = 200);

            bool estaConectado() const;
            bool hayDatosListos() const;
            void configurarModoCorto();
            void configurarModoLargo();
            uint16_t leerDistancia();

        private:

            uint16_t _last_distance;

            VL53L1X _VL53;

    };

#endif
