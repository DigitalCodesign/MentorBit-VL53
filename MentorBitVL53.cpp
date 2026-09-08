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

#include "MentorBitVL53.h"

MentorBitVL53::MentorBitVL53(){

}

void MentorBitVL53::begin(uint16_t time_budget){

    Wire.begin();
    vl53.begin(0x52, &Wire);
    vl53.startRanging();
    vl53.setTimingBudget(time_budget);
    _last_distance = 0;

}

uint16_t MentorBitVL53::leerDistancia(){

    if(vl53.dataReady()){
        _last_distance = vl53.distance();
        vl53.clearInterrupt();
    }

    return _last_distance;

}
