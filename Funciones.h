#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <stdio.h>

//CONSTANTES
#define DIAS_HISTORICO 30
#define MIN_ZONAS 5
#define MAX_ZONAS 20
#define MAX_NOMBRE_ZONA 64

//ESTRUCTURAS

typedef struct {
    float co2;    // Dióxido de carbono (ppm)
    float so2;    // Dióxido de azufre (µg/m3)
    float no2;    // Dióxido de nitrógeno (µg/m3)
    float pm25;   // Partículas finas PM2.5 (µg/m3)
} Contaminantes;

typedef struct {
    float temperatura;     // °C
    float velocidadViento; // m/s
    float humedad;         // %
} Clima;

typedef struct {
    char nombre[MAX_NOMBRE_ZONA];  // Nombre de la zona
    Contaminantes actual;          // Datos actuales
    Contaminantes prediccion;      // Predicciones a 24h
    Contaminantes historial[DIAS_HISTORICO];
    int historialCount;            // Número de días registrados
    Clima clima;                   // Datos climáticos actuales
} Zona;

typedef struct {
    float co2;
    float so2;
    float no2;
    float pm25;
} LimitesOMS;

//VARIABLES GLOBALES
extern const LimitesOMS LIMITES;
//DECLARACIONES DE FUNCIONES
void leerCadena(char* buffer, int size);
int validarEnteroConRango(int min, int max);
float validarFloatConRango(float min, float max);
void configurarZonas(Zona zonas[], int* numZonas);
void ingresarLecturasActuales(Zona zonas[], int numZonas);
void mostrarDatosActuales(const Zona zonas[], int numZonas);
void verificarAlertasYRecomendaciones(const Zona zonas[], int numZonas);
void exportarReporte(const char* nombreArchivo, const Zona zonas[], int numZonas);
void guardarHistoricoCSV(const char* nombreArchivo, Zona zonas[], int numZonas);
void cargarHistoricoCSV(const char* nombreArchivo, Zona zonas[], int* numZonas);
void predecirContaminacion(Zona zonas[], int numZonas);

#endif
