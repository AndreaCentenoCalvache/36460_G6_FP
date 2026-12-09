//Revisado por Julian Hernandez//

/*Proyecto: Calculadora de Gastos Personales
  Asignatura: Fundamentos de Programación
  Carrera: Electrónica y Automatización
  Integrantes: Centeno Andrea, Hernández Julián
  NRC: 36460

  Organización del código (según los REQ del HU):
    REQ001  Bienvenida
    REQ002  Dinero disponible
    REQ003  Menú principal (do-while + switch en main)
    REQ004  Catálogo de categorías
    REQ005  Registrar gasto          (case 1)
    REQ008  Calcular total           (case 2)
    REQ006  Gasto por categoría      (case 3)
    REQ007  Ver gastos               (case 4)
    REQ009  Ingresar dinero          (case 5)
    REQ003  Salir                    (case 6)
    REQ0010 Guardado automático en archivo
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/*CONSTANTES*/
#ifdef _WIN32
    #define LIMPIAR "cls"
#else
    #define LIMPIAR "clear"
#endif

#define MAX_GASTOS      100
#define NUM_CATEGORIAS  5
#define MAX_LINEA       100
#define NUM_OPCIONES    6
#define OPCION_SALIR    6
#define ARCHIVO         "gastos.txt"

/*DATOS GLOBALES Y ESTRUCTURAS*/
const char *CATEGORIAS[NUM_CATEGORIAS] = {
    "Alimentacion",
    "Transporte",
    "Salud",
    "Educacion",
    "Otros"
};

typedef struct {
    double monto;
    int categoria;  /* Índice en CATEGORIAS */
    char fecha[11]; /* dd/mm/aaaa */
} Gasto;

/*PROTOTIPOS*/
void mostrarBienvenida(void);
double pedirSaldoInicial(void);
void mostrarCategorias(void);
int leerCategoria(void);
int buscarCategoria(const char *texto);
double sumar(const Gasto *lista, int cantidad, int categoria);
void guardarDatos(const Gasto *lista, int cantidad, double saldo);
int cargarDatos(Gasto *lista, int *cantidad, double *saldo);
void leerLinea(const char *mensaje, char *destino);
double leerNumero(const char *mensaje, double min, double max, int entero);
void leerFecha(const char *mensaje, char *destino);
void pausar(const char *mensaje);
void limpiarPantalla(void);

/*REQ001: BIENVENIDA
  Muestra nombre del programa, grupo y mensaje de bienvenida.*/

void mostrarBienvenida(void) {
    printf("====================================================\n");
    printf("        CALCULADORA DE GASTOS\n");
    printf("====================================================\n");
    printf(" -Bienvenido \n   ");
    printf("Grupo 6\n     ");
    printf("\n----------------------------------------------------\n");
    printf(" Esta aplicacion le permite registrar sus gastos\n");
    printf(" ver el total y saber en que categoria gasta mas\n");
    printf("====================================================\n");
    printf("  Autores del programa\n");
    printf("  -Andrea Centeno\n");
    printf("  -Julian Hernandez\n");
}

/*PROGRAMA PRINCIPAL*/
int main(void) {
    Gasto lista[MAX_GASTOS];
    int cantidad = 0;
    int opcion;
    double saldo = 0.0;

    /* REQ001: la bienvenida se muestra una sola vez, antes de cualquier pantalla */
    mostrarBienvenida();
    pausar("Presione Enter para continuar:");
    limpiarPantalla();

    /* REQ0010 y REQ002: cargar datos guardados o pedir el dinero disponible */
    if (cargarDatos(lista, &cantidad, &saldo)) {
        printf("Se cargaron los datos guardados (%d gastos).\n", cantidad);
        pausar("Presione Enter para ir al menu:");
    } else {
        saldo = pedirSaldoInicial();
        cantidad = 0;
        guardarDatos(lista, cantidad, saldo);
    }

    /* REQ003: menú con do-while y switch hasta que el usuario elija salir */
    do {
        limpiarPantalla();
        printf("-----------------------------------------\n");
        printf("             MENU PRINCIPAL\n");
        printf("-----------------------------------------\n");
        printf("   Dinero disponible : $%.2f\n ", saldo);
        printf("\n.........................................\n");
        printf("1. Registrar gasto\n");
        printf("2. Calcular total\n");
        printf("3. Gasto por categoria\n");
        printf("4. Ver gastos\n");
        printf("5. Ingresar dinero\n");
        printf("6. Salir\n");

        opcion = (int)leerNumero("Elija una opcion: ", 1, NUM_OPCIONES, 1);

        switch (opcion) {

            case 1: /* REQ005: Registrar gasto (monto, categoría y fecha) */
                if (cantidad >= MAX_GASTOS) {
                    printf("La lista de gastos esta llena.\n");
                } else {
                    Gasto g;

                    limpiarPantalla();
                    printf(" REGISTRAR GASTO \n");
                    printf("Dinero disponible : $%.2f\n\n", saldo);

                    g.monto = leerNumero("Monto: $", 0.01, 1e9, 0);

                    if (g.monto > saldo) {
                        printf("No alcanza el dinero. Disponible: $%.2f\n", saldo);
                    } else {
                        /* REQ004: catálogo de categorías */
                        limpiarPantalla();
                        printf(" REGISTRAR GASTO \n");
                        printf("Dinero disponible : $%.2f\n", saldo);
                        printf("Monto del gasto   : $%.2f\n\n", g.monto);
                        g.categoria = leerCategoria();

                        limpiarPantalla();
                        printf(" REGISTRAR GASTO \n");
                        printf("Dinero disponible : $%.2f\n", saldo);
                        printf("Monto del gasto   : $%.2f\n", g.monto);
                        printf("Categoria         : %s\n\n", CATEGORIAS[g.categoria]);
                        leerFecha("Fecha (dd/mm/aaaa): ", g.fecha);

                        saldo -= g.monto;
                        lista[cantidad] = g;
                        cantidad++;

                        guardarDatos(lista, cantidad, saldo); /* REQ0010 */

                        limpiarPantalla();
                        printf("Gasto registrado con exito.\n");
                        printf("Dinero disponible: $%.2f\n", saldo);
                    }
                }
                break;

            case 2: /* REQ008: Calcular total */
                printf("RESUMEN DE CUENTA\n");
                printf("Gastos registrados     : %d\n", cantidad);
                printf("Total gastado          : $%.2f\n", sumar(lista, cantidad, -1));
                printf("Dinero disponible      : $%.2f\n", saldo);
                break;

            case 3: /* REQ006: Gasto por categoría */
                {
                    int c;
                    printf("GASTO POR CATEGORIA\n");
                    for (c = 0; c < NUM_CATEGORIAS; c++) {
                        printf("%-15s: $%.2f\n", CATEGORIAS[c], sumar(lista, cantidad, c));
                    }
                    printf("%-15s: $%.2f\n", "TOTAL GASTADO", sumar(lista, cantidad, -1));
                }
                break;

            case 4: /* REQ007: Ver gastos */
                if (cantidad == 0) {
                    printf("Aun no hay gastos registrados.\n");
                } else {
                    int i;
                    printf("%-5s %-15s %-12s %s\n", "N.", "Categoria", "Fecha", "Monto");
                    for (i = 0; i < cantidad; i++) {
                        printf("%-5d %-15s %-12s $%.2f\n",
                               i + 1,
                               CATEGORIAS[lista[i].categoria],
                               lista[i].fecha,
                               lista[i].monto);
                    }
                    printf("\n");
                }
                break;

            case 5: /* REQ009: Ingresar dinero */
                {
                    double montoIngreso;

                    limpiarPantalla();
                    printf(" INGRESAR DINERO \n");
                    printf(" Dinero disponible: $%.2f\n\n", saldo);
                    montoIngreso = leerNumero("Monto a ingresar: $", 0.01, 1e9, 0);
                    saldo += montoIngreso;
                    guardarDatos(lista, cantidad, saldo); /* REQ0010 */

                    limpiarPantalla();
                    printf(" Dinero ingresado con exito.\n");
                    printf(" Dinero disponible: $%.2f\n", saldo);
                }
                break;

            case 6: /* REQ003 y REQ0010: Salir guardando los datos */
                guardarDatos(lista, cantidad, saldo);
                printf("  Datos guardados en %s\n", ARCHIVO);
                printf("    Hasta luego \n");
                break;

            default:
                printf("Opcion no valida.\n");
                break;
        }

        if (opcion != OPCION_SALIR) {
            pausar(" Presione Enter para volver al menu.");
        }
    } while (opcion != OPCION_SALIR);

    return 0;
}

/*REQ002: DINERO DISPONIBLE
 Se pide una sola vez al iniciar; debe ser mayor a 0.*/
double pedirSaldoInicial(void) {
    return leerNumero("  Ingrese el monto disponible: $", 0.01, 1e9, 0);
}

/* REQ004: CATÁLOGO DE CATEGORÍAS*/
void mostrarCategorias(void) {
    int i;
    printf("Categorias:\n");
    for (i = 0; i < NUM_CATEGORIAS; i++) {
        printf("  %d. %s\n", i + 1, CATEGORIAS[i]);
    }
}

int leerCategoria(void) {
    mostrarCategorias();
    return (int)leerNumero("Elija la categoria: ", 1, NUM_CATEGORIAS, 1) - 1;
}

/* Devuelve el índice de una categoría a partir de su nombre ("Salud" -> 2).
   También acepta el índice numérico (0 a 4) de archivos guardados antes.
   Devuelve -1 si no es una categoría válida. */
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
    if (fin != texto && *fin == '\0' && n >= 0 && n < NUM_CATEGORIAS) {
        return (int)n;
    }
    return -1;
}

/*REQ006 y REQ008: SUMA DE GASTOS
Con categoria = -1 suma todos los gastos.*/

double sumar(const Gasto *lista, int cantidad, int categoria) {
    double acumulador = 0.0;
    int i;

    for (i = 0; i < cantidad; i++) {
        if (categoria == -1 || lista[i].categoria == categoria) {
            acumulador += lista[i].monto;
        }
    }
    return acumulador;
}

/*REQ0010: GUARDADO AUTOMÁTICO
Formato: línea 1 = saldo; luego "monto Categoria fecha" por gasto,
por ejemplo: 50.00 Transporte 10/12/2026*/

void guardarDatos(const Gasto *lista, int cantidad, double saldo) {
    FILE *f = fopen(ARCHIVO, "w");
    int i;

    if (!f) {
        printf("Aviso: No se pudo guardar en %s\n", ARCHIVO);
        return;
    }

    fprintf(f, "%.2f\n", saldo);
    for (i = 0; i < cantidad; i++) {
        fprintf(f, "%.2f %s %s\n", lista[i].monto, CATEGORIAS[lista[i].categoria], lista[i].fecha);
    }
    fclose(f);
}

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
    while (*cantidad < MAX_GASTOS && fscanf(f, "%lf %99s %10s", &monto, nombreCat, fecha) == 3) {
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

/*FUNCIONES DE APOYO Y VALIDACIÓN*/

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

double leerNumero(const char *mensaje, double min, double max, int entero) {
    char linea[MAX_LINEA];
    char *fin;
    double valor;

    while (1) {
        leerLinea(mensaje, linea);
        valor = strtod(linea, &fin);

        while (*fin && isspace((unsigned char)*fin)) {
            fin++;
        }

        if (fin != linea && *fin == '\0' && valor >= min && valor <= max) {
            if (!entero || (valor == (int)valor)) {
                return valor;
            }
        }
        printf("Valor invalido. Intente de nuevo.\n");
    }
}

void leerFecha(const char *mensaje, char *destino) {
    int diasMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int d, m, a;
    char linea[MAX_LINEA];

    while (1) {
        leerLinea(mensaje, linea);
        if (strlen(linea) == 10 && linea[2] == '/' && linea[5] == '/') {
            if (sscanf(linea, "%d/%d/%d", &d, &m, &a) == 3) {
                if ((a % 4 == 0 && a % 100 != 0) || (a % 400 == 0)) {
                    diasMes[1] = 29;
                } else {
                    diasMes[1] = 28;
                }

                if (a >= 2000 && a <= 2100 && m >= 1 && m <= 12 &&
                    d >= 1 && d <= diasMes[m - 1]) {
                    strcpy(destino, linea);
                    return;
                }
            }
        }
        printf("Fecha invalida. Use el formato dd/mm/aaaa (ejemplo: 02/01/2006).\n");
    }
}

void pausar(const char *mensaje) {
    char tmp[MAX_LINEA];
    leerLinea(mensaje, tmp);
}

void limpiarPantalla(void) {
    system(LIMPIAR);
}
