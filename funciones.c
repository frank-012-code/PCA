#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Funciones.h"

const LimitesOMS LIMITES = {1000.0f, 40.0f, 200.0f, 15.0f};

// ----------------------------------------------------
// FUNCIONES GENERALES
// ----------------------------------------------------
void leerCadena(char* buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') buffer[len - 1] = '\0';
    }
}

int validarEnteroConRango(int min, int max) {
    char buffer[50];
    int valor;
    while (1) {
        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            if (sscanf(buffer, "%d", &valor) == 1 && valor >= min && valor <= max)
                return valor;
        }
        printf("Dato no valido. Ingrese un numero entre %d y %d: ", min, max);
    }
}

float validarFloatConRango(float min, float max) {
    char buffer[50];
    float valor;
    while (1) {
        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            for (int i = 0; buffer[i] != '\0'; i++) if (buffer[i] == ',') buffer[i] = '.';
            if (sscanf(buffer, "%f", &valor) == 1 && valor >= min && valor <= max)
                return valor;
        }
        printf("Dato no valido. Ingrese un numero entre %.2f y %.2f: ", min, max);
    }
}

// ----------------------------------------------------
// CONFIGURAR ZONAS (ahora una por una con confirmación)
// ----------------------------------------------------
void configurarZonas(Zona zonas[], int* numZonas) {
    printf("\n=== CONFIGURAR ZONAS DE MONITOREO ===\n");

    if (*numZonas >= MAX_ZONAS) {
        printf("Ya se han registrado el máximo de zonas (%d).\n", MAX_ZONAS);
        return;
    }

    int continuar = 1;
    while (continuar && *numZonas < MAX_ZONAS) {
        printf("\nIngrese el nombre de la zona %d: ", *numZonas + 1);
        leerCadena(zonas[*numZonas].nombre, MAX_NOMBRE_ZONA);
        zonas[*numZonas].historialCount = 0;
        (*numZonas)++;

        if (*numZonas < MAX_ZONAS) {
            printf("¿Desea ingresar otra zona? (1 = Sí, 0 = No): ");
            continuar = validarEnteroConRango(0, 1);
        } else {
            printf("Se alcanzó el número máximo de zonas (%d).\n", MAX_ZONAS);
            break;
        }
    }

    if (*numZonas >= MIN_ZONAS)
        printf("\nZonas configuradas correctamente.\n");
    else
        printf("\nAdvertencia: Debe registrar al menos %d zonas.\n", MIN_ZONAS);

    for (int i = 0; i < *numZonas; i++)
        printf("Zona %d: %s\n", i + 1, zonas[i].nombre);
}

// ----------------------------------------------------
// INGRESAR LECTURAS (todas o por zona)
// ----------------------------------------------------
void ingresarLecturaPorZona(Zona* zona) {
    printf("\nZona: %s\n", zona->nombre);
    printf("CO2 (ppm): ");
    zona->actual.co2 = validarFloatConRango(300, 2000);
    printf("SO2 (ug/m3): ");
    zona->actual.so2 = validarFloatConRango(0, 200);
    printf("NO2 (ug/m3): ");
    zona->actual.no2 = validarFloatConRango(0, 300);
    printf("PM2.5 (ug/m3): ");
    zona->actual.pm25 = validarFloatConRango(0, 200);
    printf("Temperatura (C): ");
    zona->clima.temperatura = validarFloatConRango(-10, 40);
    printf("Velocidad del viento (m/s): ");
    zona->clima.velocidadViento = validarFloatConRango(0, 15);
    printf("Humedad (%%): ");
    zona->clima.humedad = validarFloatConRango(0, 100);
}

void ingresarLecturasActuales(Zona zonas[], int numZonas) {
    if (numZonas < MIN_ZONAS) {
        printf("Primero configure al menos %d zonas.\n", MIN_ZONAS);
        return;
    }

    printf("\n=== INGRESAR LECTURAS ACTUALES ===\n");
    printf("¿Desea ingresar lecturas para todas las zonas? (1 = Sí, 0 = No): ");
    int opcionGlobal = validarEnteroConRango(0, 1);

    if (opcionGlobal == 1) {
        for (int i = 0; i < numZonas; i++)
            ingresarLecturaPorZona(&zonas[i]);
    } else {
        int continuar = 1;
        while (continuar) {
            printf("\nZonas disponibles:\n");
            for (int i = 0; i < numZonas; i++)
                printf("%d. %s\n", i + 1, zonas[i].nombre);
            printf("Seleccione la zona: ");
            int seleccion = validarEnteroConRango(1, numZonas);
            ingresarLecturaPorZona(&zonas[seleccion - 1]);
            printf("¿Desea ingresar otra zona? (1 = Sí, 0 = No): ");
            continuar = validarEnteroConRango(0, 1);
        }
    }

    guardarHistoricoCSV("historial.csv", zonas, numZonas);
}

// ----------------------------------------------------
// MOSTRAR DATOS (todas o por zona)
// ----------------------------------------------------
void mostrarDatosActuales(const Zona zonas[], int numZonas) {
    for (int i = 0; i < numZonas; i++) {
        printf("\nZona: %s\n", zonas[i].nombre);
        printf("CO2: %.2f ppm | SO2: %.2f | NO2: %.2f | PM2.5: %.2f\n",
               zonas[i].actual.co2, zonas[i].actual.so2, zonas[i].actual.no2, zonas[i].actual.pm25);
        printf("Clima: %.1f°C, %.1f m/s, %.0f%% humedad\n",
               zonas[i].clima.temperatura, zonas[i].clima.velocidadViento, zonas[i].clima.humedad);
    }
}

void mostrarDatosActualesInteractivo(const Zona zonas[], int numZonas) {
    if (numZonas == 0) {
        printf("No hay datos cargados.\n");
        return;
    }

    printf("¿Desea mostrar todas las zonas? (1 = Sí, 0 = No): ");
    int todas = validarEnteroConRango(0, 1);
    int continuar = 1;

    while (continuar) {
        if (todas) {
            mostrarDatosActuales(zonas, numZonas);
            break;
        } else {
            printf("Seleccione la zona (1-%d): ", numZonas);
            int i = validarEnteroConRango(1, numZonas) - 1;
            mostrarDatosActuales(&zonas[i], 1);
            printf("¿Desea mostrar otra zona? (1 = Sí, 0 = No): ");
            continuar = validarEnteroConRango(0, 1);
        }
    }
}

// ----------------------------------------------------
// PREDICCION DE CONTAMINACION (por zona o todas)
// ----------------------------------------------------
void calcularPrediccion(Zona* zona) {
    float factor = 1.0;
    factor *= (1.0 + (zona->clima.humedad - 50.0) / 500.0);
    factor *= (1.0 - zona->clima.velocidadViento / 50.0);
    factor *= (1.0 + (zona->clima.temperatura - 20.0) / 200.0);

    zona->prediccion.co2 = zona->actual.co2 * factor;
    zona->prediccion.so2 = zona->actual.so2 * factor;
    zona->prediccion.no2 = zona->actual.no2 * factor;
    zona->prediccion.pm25 = zona->actual.pm25 * factor;

    printf("\nZona: %s\n", zona->nombre);
    printf("Prediccion CO2: %.2f ppm\n", zona->prediccion.co2);
    printf("Prediccion SO2: %.2f µg/m3\n", zona->prediccion.so2);
    printf("Prediccion NO2: %.2f µg/m3\n", zona->prediccion.no2);
    printf("Prediccion PM2.5: %.2f µg/m3\n", zona->prediccion.pm25);
}

void predecirContaminacionInteractivo(Zona zonas[], int numZonas) {
    if (numZonas == 0) {
        printf("No hay datos cargados para predecir.\n");
        return;
    }

    printf("¿Desea predecir todas las zonas? (1 = Sí, 0 = No): ");
    int todas = validarEnteroConRango(0, 1);
    int continuar = 1;

    while (continuar) {
        if (todas) {
            for (int i = 0; i < numZonas; i++) calcularPrediccion(&zonas[i]);
            break;
        } else {
            printf("Seleccione la zona (1-%d): ", numZonas);
            int i = validarEnteroConRango(1, numZonas) - 1;
            calcularPrediccion(&zonas[i]);
            printf("¿Desea predecir otra zona? (1 = Sí, 0 = No): ");
            continuar = validarEnteroConRango(0, 1);
        }
    }
}

// ----------------------------------------------------
// ALERTAS (por zona o todas)
// ----------------------------------------------------
void mostrarAlertas(Zona* zona) {
    int alertas = 0;
    printf("\nZona: %s\n", zona->nombre);
    if (zona->actual.co2 > LIMITES.co2) { printf("CO2 supera %.0f ppm\n", LIMITES.co2); alertas++; }
    if (zona->actual.so2 > LIMITES.so2) { printf("SO2 supera %.0f µg/m3\n", LIMITES.so2); alertas++; }
    if (zona->actual.no2 > LIMITES.no2) { printf("NO2 supera %.0f µg/m3\n", LIMITES.no2); alertas++; }
    if (zona->actual.pm25 > LIMITES.pm25) { printf("PM2.5 supera %.0f µg/m3\n", LIMITES.pm25); alertas++; }
    if (!alertas) printf("Todo dentro de limites seguros.\n");
}

void verificarAlertasInteractivo(Zona zonas[], int numZonas) {
    if (numZonas == 0) {
        printf("No hay datos para verificar.\n");
        return;
    }

    printf("¿Desea revisar alertas de todas las zonas? (1 = Sí, 0 = No): ");
    int todas = validarEnteroConRango(0, 1);
    int continuar = 1;

    while (continuar) {
        if (todas) {
            for (int i = 0; i < numZonas; i++) mostrarAlertas(&zonas[i]);
            break;
        } else {
            printf("Seleccione la zona (1-%d): ", numZonas);
            int i = validarEnteroConRango(1, numZonas) - 1;
            mostrarAlertas(&zonas[i]);
            printf("¿Desea revisar otra zona? (1 = Sí, 0 = No): ");
            continuar = validarEnteroConRango(0, 1);
        }
    }
}
