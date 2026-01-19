#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Funciones.h"

int main() {
    Zona zonas[MAX_ZONAS];
    int numZonas = 0;
    int opcion;

    do {
        printf("\n=== MENU PRINCIPAL ===\n");
        printf("1. Configurar Zonas de Monitoreo\n");
        printf("2. Ingresar Lecturas Actuales\n");
        printf("3. Cargar Historico desde CSV\n");
        printf("4. Mostrar Datos Actuales\n");
        printf("5. Predecir Contaminacion (24h)\n");
        printf("6. Verificar Alertas y Recomendaciones\n");
        printf("7. Exportar Reporte\n");
        printf("8. Guardar Historico en CSV\n");
        printf("0. Salir\n");
        printf("Seleccione una opcion: ");
        opcion = validarEnteroConRango(0, 8);

        switch (opcion) {
            case 1:
                configurarZonas(zonas, &numZonas);
                break;

            case 2:
                ingresarLecturasActuales(zonas, numZonas);
                break;

            case 3:
                cargarHistoricoCSV("historial.csv", zonas, &numZonas);
                break;

            case 4:
                mostrarDatosActualesInteractivo(zonas, numZonas);
                break;

            case 5:
                predecirContaminacionInteractivo(zonas, numZonas);
                break;

            case 6:
                verificarAlertasInteractivo(zonas, numZonas);
                break;

            case 7:
                exportarReporte("reporte.txt", zonas, numZonas);
                break;

            case 8:
                guardarHistoricoCSV("historial.csv", zonas, numZonas);
                break;

            case 0:
                printf("Saliendo del programa.\n");
                break;

            default:
                printf("Opcion no valida.\n");
                break;
        }

    } while (opcion != 0);

    return 0;
}
