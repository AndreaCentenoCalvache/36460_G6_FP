//revisado con crud//
/*Proyecto: Calculadora de Gastos Personales
  Asignatura: Fundamentos de Programacion
  Carrera: Electronica y Automatizacion
  Integrantes: Centeno Andrea, Hernandez Julian
  NRC: 36460

  CRUD:
    CREATE  Registrar gasto
    READ    Ver gastos
    UPDATE  Modificar gasto
    DELETE  Eliminar gasto
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* CONSTANTES */
#ifdef _WIN32
    #define LIMPIAR "cls"
#else
    #define LIMPIAR "clear"
#endif

#define MAX_GASTOS 100
#define NUM_CATEGORIAS 5
#define MAX_LINEA 100
#define NUM_OPCIONES 8
#define OPCION_SALIR 8
#define ARCHIVO "gastos.txt"

/* DATOS GLOBALES Y ESTRUCTURAS */

const char *CATEGORIAS[NUM_CATEGORIAS] = {
    "Alimentacion",
    "Transporte",
    "Salud",
    "Educacion",
    "Otros"
};

typedef struct {
    double monto;
    int categoria;
    char fecha[11];
} Gasto;

/* PROTOTIPOS */

void mostrarBienvenida(void);
double pedirSaldoInicial(void);
void mostrarCategorias(void);
int leerCategoria(void);
int buscarCategoria(const char *texto);
double sumar(const Gasto *lista, int cantidad, int categoria);
void guardarDatos(const Gasto *lista, int cantidad, double saldo);
int cargarDatos(Gasto *lista, int *cantidad, double *saldo);
void modificarGasto(Gasto *lista, int cantidad, double *saldo);
void eliminarGasto(Gasto *lista, int *cantidad, double *saldo);
void mostrarGastos(const Gasto *lista, int cantidad);
void leerLinea(const char *mensaje, char *destino);
double leerNumero(const char *mensaje, double min, double max, int entero);
void leerFecha(const char *mensaje, char *destino);
void pausar(const char *mensaje);
void limpiarPantalla(void);

/* REQ001: BIENVENIDA */

void mostrarBienvenida(void) {

    printf("        CALCULADORA DE GASTOS\n\n");
    printf(" -Bienvenido\n");
    printf(" Grupo 6\n\n");
    printf(" Esta aplicacion le permite registrar sus gastos\n");
    printf(" ver el total y saber en que categoria gasta mas\n\n");
    printf(" Autores del programa\n");
    printf(" -Andrea Centeno\n");
    printf(" -Julian Hernandez\n");
}

/* PROGRAMA PRINCIPAL */

int main(void) {

    Gasto lista[MAX_GASTOS];
    int cantidad = 0;
    int opcion;
    double saldo = 0.0;

    mostrarBienvenida();
    pausar("Presione Enter para continuar:");
    limpiarPantalla();

    /* Cargar datos o solicitar saldo inicial */

    if (cargarDatos(lista, &cantidad, &saldo)) {

        printf("Se cargaron los datos guardados (%d gastos).\n",
               cantidad);

        pausar("Presione Enter para ir al menu:");

    } else {

        saldo = pedirSaldoInicial();
        cantidad = 0;
        guardarDatos(lista, cantidad, saldo);
    }

    /* MENU PRINCIPAL */

    do {

        limpiarPantalla();

        printf("             MENU PRINCIPAL\n\n");
        printf("Dinero disponible: $%.2f\n\n", saldo);

        printf("1. Registrar gasto\n");
        printf("2. Calcular total\n");
        printf("3. Gasto por categoria\n");
        printf("4. Ver gastos\n");
        printf("5. Ingresar dinero\n");
        printf("6. Modificar gasto\n");
        printf("7. Eliminar gasto\n");
        printf("8. Salir\n\n");

        opcion = (int)leerNumero(
            "Elija una opcion: ", 1, NUM_OPCIONES, 1
        );

        switch (opcion) {

            /* CREATE: REGISTRAR GASTO */

            case 1:

                if (cantidad >= MAX_GASTOS) {

                    printf("La lista de gastos esta llena.\n");

                } else {

                    Gasto g;

                    limpiarPantalla();

                    printf(" REGISTRAR GASTO\n");
                    printf("Dinero disponible: $%.2f\n\n", saldo);

                    g.monto = leerNumero(
                        "Monto: $", 0.01, 1e9, 0
                    );

                    if (g.monto > saldo) {

                        printf("No alcanza el dinero.\n");
                        printf("Disponible: $%.2f\n", saldo);

                    } else {

                        mostrarCategorias();
                        g.categoria = leerCategoria();

                        leerFecha(
                            "Fecha (dd/mm/aaaa): ", g.fecha
                        );

                        saldo -= g.monto;

                        lista[cantidad] = g;
                        cantidad++;

                        guardarDatos(lista, cantidad, saldo);

                        printf("\nGasto registrado con exito.\n");
                        printf("Dinero disponible: $%.2f\n", saldo);
                    }
                }

                break;

            /* CALCULAR TOTAL */

            case 2:

                printf("\nRESUMEN DE CUENTA\n");

                printf("Gastos registrados: %d\n", cantidad);

                printf("Total gastado: $%.2f\n",
                       sumar(lista, cantidad, -1));

                printf("Dinero disponible: $%.2f\n", saldo);

                break;

            /* GASTO POR CATEGORIA */

            case 3: {

                int c;

                printf("\nGASTO POR CATEGORIA\n\n");

                for (c = 0; c < NUM_CATEGORIAS; c++) {

                    printf("%-15s: $%.2f\n",
                           CATEGORIAS[c],
                           sumar(lista, cantidad, c));
                }

                printf("%-15s: $%.2f\n",
                       "TOTAL GASTADO",
                       sumar(lista, cantidad, -1));

                break;
            }

            /* READ: VER GASTOS */

            case 4:

                mostrarGastos(lista, cantidad);

                break;

            /* INGRESAR DINERO */

            case 5: {

                double montoIngreso;

                printf("\nINGRESAR DINERO\n");
                printf("Dinero disponible: $%.2f\n\n", saldo);

                montoIngreso = leerNumero(
                    "Monto a ingresar: $", 0.01, 1e9, 0
                );

                saldo += montoIngreso;

                guardarDatos(lista, cantidad, saldo);

                printf("\nDinero ingresado con exito.\n");
                printf("Dinero disponible: $%.2f\n", saldo);

                break;
            }

            /* UPDATE: MODIFICAR GASTO */

            case 6:

                modificarGasto(lista, cantidad, &saldo);

                break;

            /* DELETE: ELIMINAR GASTO */

            case 7:

                eliminarGasto(lista, &cantidad, &saldo);

                break;

            /* SALIR */

            case 8:

                guardarDatos(lista, cantidad, saldo);

                printf("\nDatos guardados en %s\n", ARCHIVO);
                printf("Hasta luego.\n");

                break;

            default:

                printf("Opcion no valida.\n");

                break;
        }

        if (opcion != OPCION_SALIR) {

            pausar("\nPresione Enter para volver al menu.");

        }

    } while (opcion != OPCION_SALIR);

    return 0;
}

/* REQ002: DINERO DISPONIBLE */

double pedirSaldoInicial(void) {

    return leerNumero(
        "Ingrese el monto disponible: $", 0.01, 1e9, 0
    );
}

/* REQ004: CATALOGO DE CATEGORIAS */

void mostrarCategorias(void) {

    int i;

    printf("\nCategorias:\n");

    for (i = 0; i < NUM_CATEGORIAS; i++) {

        printf("%d. %s\n", i + 1, CATEGORIAS[i]);

    }
}

int leerCategoria(void) {

    return (int)leerNumero(
        "Elija la categoria: ", 1, NUM_CATEGORIAS, 1
    ) - 1;
}

/* BUSCAR CATEGORIA */

int buscarCategoria(const char *texto) {

    int i;
    char *fin;
    long n;

    for (i = 0; i < NUM_CATEGORIAS; i++) {

        if (strcmp(texto, CATEGORIAS[i]) == 0) {

            return i;
        }
    }

    n = strtol(texto, &fin, 10);

    if (fin != texto && *fin == '\0' &&
        n >= 0 && n < NUM_CATEGORIAS) {

        return (int)n;
    }

    return -1;
}

/* SUMAR GASTOS */

double sumar(const Gasto *lista, int cantidad, int categoria) {

    double acumulador = 0.0;
    int i;

    for (i = 0; i < cantidad; i++) {

        if (categoria == -1 ||
            lista[i].categoria == categoria) {

            acumulador += lista[i].monto;
        }
    }

    return acumulador;
}

/* READ: MOSTRAR GASTOS */

void mostrarGastos(const Gasto *lista, int cantidad) {

    int i;

    printf("\nLISTA DE GASTOS REGISTRADOS\n\n");

    if (cantidad == 0) {

        printf("Aun no hay gastos registrados.\n");

        return;
    }

    printf("%-5s %-15s %-12s %s\n",
           "N.", "Categoria", "Fecha", "Monto");

    for (i = 0; i < cantidad; i++) {

        printf("%-5d %-15s %-12s $%.2f\n",
               i + 1,
               CATEGORIAS[lista[i].categoria],
               lista[i].fecha,
               lista[i].monto);
    }
}

/* UPDATE: MODIFICAR GASTO */

void modificarGasto(Gasto *lista, int cantidad, double *saldo) {

    int numero;
    int indice;
    double montoAnterior;
    double montoNuevo;
    double saldoDisponible;

    if (cantidad == 0) {

        printf("\nNo existen gastos para modificar.\n");

        return;
    }

    mostrarGastos(lista, cantidad);

    printf("\nMODIFICAR GASTO\n");

    numero = (int)leerNumero(
        "Ingrese el numero del gasto que desea modificar: ",
        1, cantidad, 1
    );

    indice = numero - 1;

    montoAnterior = lista[indice].monto;

    /* Se devuelve temporalmente el monto anterior */

    saldoDisponible = *saldo + montoAnterior;

    printf("\nGasto seleccionado:\n");
    printf("Monto anterior: $%.2f\n", montoAnterior);
    printf("Categoria: %s\n",
           CATEGORIAS[lista[indice].categoria]);
    printf("Fecha: %s\n", lista[indice].fecha);

    printf("\nIngrese los nuevos datos:\n");

    montoNuevo = leerNumero(
        "Nuevo monto: $", 0.01, saldoDisponible, 0
    );

    mostrarCategorias();

    lista[indice].categoria = leerCategoria();

    leerFecha(
        "Nueva fecha (dd/mm/aaaa): ",
        lista[indice].fecha
    );

    /* Actualizar el saldo */

    *saldo = saldoDisponible - montoNuevo;

    /* Actualizar el monto del gasto */

    lista[indice].monto = montoNuevo;

    guardarDatos(lista, cantidad, *saldo);

    printf("\nGasto modificado con exito.\n");
    printf("Nuevo monto: $%.2f\n", montoNuevo);
    printf("Nuevo saldo disponible: $%.2f\n", *saldo);
}

/* DELETE: ELIMINAR GASTO */

void eliminarGasto(Gasto *lista, int *cantidad, double *saldo) {

    int numero;
    int indice;
    int i;
    int confirmar;

    if (*cantidad == 0) {

        printf("\nNo existen gastos para eliminar.\n");

        return;
    }

    mostrarGastos(lista, *cantidad);

    printf("\nELIMINAR GASTO\n");

    numero = (int)leerNumero(
        "Ingrese el numero del gasto que desea eliminar: ",
        1, *cantidad, 1
    );

    indice = numero - 1;

    printf("\nGasto seleccionado:\n");

    printf("Monto: $%.2f\n", lista[indice].monto);

    printf("Categoria: %s\n",
           CATEGORIAS[lista[indice].categoria]);

    printf("Fecha: %s\n", lista[indice].fecha);

    confirmar = (int)leerNumero(
        "\nDesea eliminar este gasto? (1=Si / 2=No): ",
        1, 2, 1
    );

    if (confirmar == 1) {

        /* Devolver el dinero al saldo */

        *saldo += lista[indice].monto;

        /* Desplazar los gastos para eliminar el registro */

        for (i = indice; i < *cantidad - 1; i++) {

            lista[i] = lista[i + 1];

        }

        (*cantidad)--;

        guardarDatos(lista, *cantidad, *saldo);

        printf("\nGasto eliminado con exito.\n");

        printf("Dinero devuelto: $%.2f\n",
               lista[indice].monto);

        printf("Nuevo saldo disponible: $%.2f\n", *saldo);

    } else {

        printf("\nEliminacion cancelada.\n");
    }
}

/* REQ0010: GUARDADO AUTOMATICO */

void guardarDatos(const Gasto *lista, int cantidad, double saldo) {

    FILE *f = fopen(ARCHIVO, "w");

    int i;

    if (!f) {

        printf("Aviso: No se pudo guardar en %s\n", ARCHIVO);

        return;
    }

    fprintf(f, "%.2f\n", saldo);

    for (i = 0; i < cantidad; i++) {

        fprintf(f, "%.2f %s %s\n",
                lista[i].monto,
                CATEGORIAS[lista[i].categoria],
                lista[i].fecha);
    }

    fclose(f);
}

/* CARGAR DATOS GUARDADOS */

int cargarDatos(Gasto *lista, int *cantidad, double *saldo) {

    FILE *f = fopen(ARCHIVO, "r");

    double monto;
    int cat;

    char nombreCat[MAX_LINEA];
    char fecha[MAX_LINEA];

    if (!f) {

        return 0;
    }

    if (fscanf(f, "%lf", saldo) != 1) {

        fclose(f);

        return 0;
    }

    *cantidad = 0;

    while (*cantidad < MAX_GASTOS &&
           fscanf(f, "%lf %99s %10s",
                  &monto, nombreCat, fecha) == 3) {

        cat = buscarCategoria(nombreCat);

        if (cat < 0) {

            continue;
        }

        lista[*cantidad].monto = monto;
        lista[*cantidad].categoria = cat;

        strcpy(lista[*cantidad].fecha, fecha);

        (*cantidad)++;
    }

    fclose(f);

    return 1;
}

/* FUNCIONES DE APOYO Y VALIDACION */

/* LEER LINEAS */

void leerLinea(const char *mensaje, char *destino) {

    int c;

    printf("%s", mensaje);

    if (!fgets(destino, MAX_LINEA, stdin)) {

        printf("Fin del programa.\n");

        exit(0);
    }

    if (!strchr(destino, '\n')) {

        while ((c = getchar()) != '\n' && c != EOF);
    }

    destino[strcspn(destino, "\n")] = '\0';
}

/* VALIDAR NUMEROS */

double leerNumero(const char *mensaje,
                  double min,
                  double max,
                  int entero) {

    char linea[MAX_LINEA];

    char *fin;

    double valor;

    while (1) {

        leerLinea(mensaje, linea);

        valor = strtod(linea, &fin);

        while (*fin && isspace((unsigned char)*fin)) {

            fin++;
        }

        if (fin != linea && *fin == '\0' &&
            valor >= min && valor <= max) {

            if (!entero || valor == (int)valor) {

                return valor;
            }
        }

        printf("Valor invalido. Intente de nuevo.\n");
    }
}

/* VALIDAR FECHAS */

void leerFecha(const char *mensaje, char *destino) {

    int diasMes[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    int d, m, a;

    char linea[MAX_LINEA];

    while (1) {

        leerLinea(mensaje, linea);

        if (strlen(linea) == 10 &&
            linea[2] == '/' &&
            linea[5] == '/') {

            if (sscanf(linea, "%d/%d/%d", &d, &m, &a) == 3) {

                if ((a % 4 == 0 && a % 100 != 0) ||
                    (a % 400 == 0)) {

                    diasMes[1] = 29;

                } else {

                    diasMes[1] = 28;
                }

                if (a >= 2000 && a <= 2100 &&
                    m >= 1 && m <= 12 &&
                    d >= 1 && d <= diasMes[m - 1]) {

                    strcpy(destino, linea);

                    return;
                }
            }
        }

        printf("Fecha invalida. Use dd/mm/aaaa.\n");
    }
}

/* PAUSAR PROGRAMA */

void pausar(const char *mensaje) {

    char tmp[MAX_LINEA];

    leerLinea(mensaje, tmp);
}

/* LIMPIAR PANTALLA */

void limpiarPantalla(void) {

    system(LIMPIAR);
}
