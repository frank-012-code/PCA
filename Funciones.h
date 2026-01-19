#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <stdio.h>

// ----------------------------
// CONSTANTES
// ----------------------------
#define DIAS_HISTORICO 30
#define MIN_ZONAS 5
#define MAX_ZONAS 20
#define MAX_NOMBRE_ZONA 64

// ----------------------------
// ESTRUCTURAS
// ----------------------------

// Estructura para contaminantes
typedef struct {
    float co2;    // Dioxido de carbono (ppm)
    float so2;    // Dioxido de azufre (ug/m3)
    float no2;    // Dioxido de nitrogeno (ug/m3)
    float pm25;   // Particulas finas PM2.5 (ug/m3)
} Contaminantes;

// Estructura para clima
typedef struct {
    float temperatura;     // °C
    float velocidadViento; // m/s
    float humedad;         // %
} Clima;

// Estructura principal de zona
typedef struct {
    char nombre[MAX_NOMBRE_ZONA];  // Nombre de la zona
    Contaminantes actual;          // Datos actuales
    Contaminantes prediccion;      // Prediccion a 24h
    Contaminantes historial[DIAS_HISTORICO]; // Ultimos 30 dias
    int historialCount;            // Numero de dias registrados
    Clima clima;                   // Datos climaticos actuales
} Zona;

// Estructura para limites de contaminantes (OMS)
typedef struct {
    float co2;
    float so2;
    float no2;
    float pm25;
} LimitesOMS;

// Variable global de limites
extern const LimitesOMS LIMITES;

// ----------------------------
// PROTOTIPOS DE FUNCIONES
// ----------------------------
void leerCadena(char* buffer, int size);
int validarEnteroConRango(int min, int max);
float validarFloatConRango(float min, float max);

// Configuracion
void configurarZonas(Zona zonas[], int* numZonas);

// Lecturas
void ingresarLecturaPorZona(Zona* zona);
void ingresarLecturasActuales(Zona zonas[], int numZonas);

// Mostrar datos
void mostrarDatosActuales(const Zona zonas[], int numZonas);
void mostrarDatosActualesInteractivo(const Zona zonas[], int numZonas);

// Prediccion
void calcularPrediccion(Zona* zona);
void predecirContaminacionInteractivo(Zona zonas[], int numZonas);

// Alertas
void mostrarAlertas(Zona* zona);
void verificarAlertasInteractivo(Zona zonas[], int numZonas);

// Archivos y reportes
void guardarHistoricoCSV(const char* nombreArchivo, Zona zonas[], int numZonas);
void cargarHistoricoCSV(const char* nombreArchivo, Zona zonas[], int* numZonas);
void exportarReporte(const char* nombreArchivo, const Zona zonas[], int numZonas);

#endif
