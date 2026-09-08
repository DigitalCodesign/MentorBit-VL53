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
        

    Autor: Digital Codesign
    Version: 1.1.2
    Fecha de creación: Enero de 2024
    Fecha de version: Septiembre de 2026
    Repositorio: https://github.com/DigitalCodesign/MentorBit-VL53
    Descripcion: 
        Esta libreria esta especificamente diseñada para ser utilizada junto con 
        el modulo MentorBit VL53
    Metodos principales:
        MentorBitVL53 -> constructor de la clase
        begin -> inicializador, debe colocarse en el setup
        leerDistancia -> lee el valor de distancia en mm del sensor

*/

#ifndef MentorBitVL53_h
#define MentorBitVL53_h

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_VL53L1X.h>

    class MentorBitVL53
    {

        public:

            MentorBitVL53();
            void begin(uint16_t time_budget = 200);
            uint16_t leerDistancia();

        private:

            uint16_t _last_distance;
            Adafruit_VL53L1X vl53;

    };

#endif
