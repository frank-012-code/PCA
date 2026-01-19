#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <stdio.h>

#define DIAS_HISTORICO 30
#define MIN_ZONAS 5
#define MAX_ZONAS 20
#define MAX_NOMBRE_ZONA 64

typedef struct {
    float co2, so2, no2, pm25;
} Contaminantes;

typedef struct {
    float temperatura, velocidadViento, humedad;
} Clima;

typedef struct {
    char nombre[MAX_NOMBRE_ZONA];
    Contaminantes actual, prediccion, historial[DIAS_HISTORICO];
    int historialCount;
    Clima clima;
} Zona;

typedef struct {
    float co2, so2, no2, pm25;
} LimitesOMS;

extern const LimitesOMS LIMITES;

// Funciones generales
void leerCadena(char* buffer, int size);
int validarEnteroConRango(int min, int max);
float validarFloatConRango(float min, float max);

// Zonas y lecturas
void configurarZonas(Zona zonas[], int* numZonas);
void ingresarLecturaPorZona(Zona* zona);
void ingresarLecturasActuales(Zona zonas[], int numZonas);

// Mostrar datos
void mostrarDatosActuales(const Zona zonas[], int numZonas);
void mostrarDatosActualesInteractivo(const Zona zonas[], int numZonas);

// Predicción
void calcularPrediccion(Zona* zona);
void predecirContaminacionInteractivo(Zona zonas[], int numZonas);

// Alertas
void mostrarAlertas(Zona* zona);
void verificarAlertasInteractivo(Zona zonas[], int numZonas);

// CSV y reportes
void guardarHistoricoCSV(const char* nombreArchivo, Zona zonas[], int numZonas);
void cargarHistoricoCSV(const char* nombreArchivo, Zona zonas[], int* numZonas);
void exportarReporte(const char* nombreArchivo, const Zona zonas[], int numZonas);

#endif
