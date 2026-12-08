/REVISADO POR JULIAN HERNANDEZ//

/*Calculadora de Gastos Personales
Asignatura:Fundamentos de Programacion
Carrera:Electronica y Automatizacion
Integgrantes: Centeno Andrea, Hernandez Julian
NRC:36460
*/


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


#ifdef _WIN32
#define LIMPIAR "cls"
#else
#define LIMPIAR "clear"
#endif

#define MAX_GASTOS 100
#define NUM_CATEGORIAS 5
#define MAX_LINEA 100
#define OPCION_SALIR 6
#define ARCHIVO "gastos.txt"

/*DATOS GLOBALES Y ESTRUCTURAS*/
const char *CATEGORIAS[NUM_CATEGORIAS] = {"Alimentacion", "Transporte", "Salud", "Educacion", "Otros"};

typedef struct {
    double monto;
    int categoria;      /* indice en CATEGORIAS */
    char fecha[11];     /* dd/mm/aaaa */
} Gasto;

/* Funciones*/
void leerLinea(const char *mensaje, char *destino);
double leerNumero(const char *mensaje, double min, double max, int entero);
void leerFecha(const char *mensaje, char *destino);
double sumar(const Gasto lista[], int cantidad, int categoria);
void pausar(const char *mensaje);
void mostrarCategorias(void);
int leerCategoria(void);
/* Requisitos */
void mostrarBienvenida(void);                                                   /* REQ001 */
int mostrarMenu(double saldo);                                                  /* REQ002 */
void registrarGasto(Gasto lista[], int *cantidad, double *saldo);               /* REQ003 */
void gastoPorCategoria(const Gasto lista[], int cantidad);                      /* REQ004 */
void verGastos(const Gasto lista[], int cantidad);                              /* REQ005 */
void calcularTotal(const Gasto lista[], int cantidad, double saldo);            /* REQ006 */
void limpiarPantalla(void);                                                     /* REQ007 */
double pedirSaldoInicial(void);                                                 /* REQ008 */
void guardarDatos(const Gasto lista[], int cantidad, double saldo);             /* REQ009 */
int cargarDatos(Gasto lista[], int *cantidad, double *saldo);                   /* REQ010 */
void ingresarDinero(const Gasto lista[], int cantidad, double *saldo);          /* REQ011 */
/* Control del programa */
void iniciarDatos(Gasto lista[], int *cantidad, double *saldo);
void ejecutarOpcion(int opcion, Gasto lista[], int *cantidad, double *saldo);

/*PROGRAMA PRINCIPAL*/
int main(void) {
    Gasto lista[MAX_GASTOS];
    int cantidad = 0, opcion;
    double saldo = 0;

    mostrarBienvenida();                            /*REQ001*/
    pausar("Presione Enter para continuar...");
    limpiarPantalla();                              /*REQ007*/
    iniciarDatos(lista, &cantidad, &saldo);         /*REQ008 y REQ010*/

    do {
        opcion = mostrarMenu(saldo);                /*REQ002 y REQ007*/
        ejecutarOpcion(opcion, lista, &cantidad, &saldo);
        if (opcion != OPCION_SALIR) pausar("\nPresione Enter para volver al menu...");
    } while (opcion != OPCION_SALIR);

    return 0;
}

/*FUNCIONES DE APOYO*/

/* Lee una linea completa; si se cierra la entrada, termina el programa */
void leerLinea(const char *mensaje, char *destino) {
    int c;
    printf("%s", mensaje);
    if (!fgets(destino, MAX_LINEA, stdin)) { printf("\nFin del programa.\n"); exit(0); }
    if (!strchr(destino, '\n')) while ((c = getchar()) != '\n' && c != EOF);
    destino[strcspn(destino, "\n")] = '\0';
}

/* Lee un numero entre min y max (si entero es 1, no acepta decimales).
   Sirve para montos, opciones del menu y categorias. */
double leerNumero(const char *mensaje, double min, double max, int entero) {
    char linea[MAX_LINEA], *fin;
    double valor;
    while (1) {
        leerLinea(mensaje, linea);
        valor = strtod(linea, &fin);
        while (isspace((unsigned char)*fin)) fin++;
        if (fin != linea && !*fin && valor >= min && valor <= max && (!entero || valor == (int)valor))
            return valor;
        printf("Valor invalido. Intente de nuevo.\n");
    }
}

/* Lee y valida una fecha dd/mm/aaaa (incluye anios bisiestos) */
void leerFecha(const char *mensaje, char *destino) {
    int diasMes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}, d, m, a;
    char linea[MAX_LINEA];
    while (1) {
        leerLinea(mensaje, linea);
        if (strlen(linea) == 10 && strspn(linea, "0123456789/") == 10 && linea[2] == '/' && linea[5] == '/') {
            sscanf(linea, "%d/%d/%d", &d, &m, &a);
            diasMes[1] = 28 + ((a % 4 == 0 && a % 100 != 0) || a % 400 == 0);
            if (a >= 2000 && a <= 2100 && m >= 1 && m <= 12 && d >= 1 && d <= diasMes[m - 1]) {
                strcpy(destino, linea);
                return;
            }
        }
        printf("Fecha invalida. Use el formato dd/mm/aaaa (ejemplo: 09/11/2026).\n");
    }
}

/* Acumula los montos de una categoria (o de todas si categoria es -1) */
double sumar(const Gasto lista[], int cantidad, int categoria) {
    double acumulador = 0;
    int i;
    for (i = 0; i < cantidad; i++)
        if (categoria < 0 || lista[i].categoria == categoria) acumulador += lista[i].monto;
    return acumulador;
}

/* Espera a que el usuario presione Enter */
void pausar(const char *mensaje) {
    char tmp[MAX_LINEA];
    leerLinea(mensaje, tmp);
}

/* Muestra la lista numerada de categorias */
void mostrarCategorias(void) {
    int i;
    printf("Categorias:\n");
    for (i = 0; i < NUM_CATEGORIAS; i++) printf("  %d. %s\n", i + 1, CATEGORIAS[i]);
}

/* Muestra las categorias y devuelve el indice elegido (0 a NUM_CATEGORIAS-1) */
int leerCategoria(void) {
    mostrarCategorias();
    return (int)leerNumero("Elija la categoria: ", 1, NUM_CATEGORIAS, 1) - 1;
}

/*REQUISITOS (en orden de la matriz)*/

/*REQ001: Bienvenida*/
void mostrarBienvenida(void) {
    printf("**************************************************\n");
printf("              CALCULADORA DE GASTOS               \n");
printf("**************************************************\n");
printf("                  Bienvenido                 \n");
printf("Grupo 6:\n");
printf("-Andrea Centeno\n");
printf("-Julian Hernandez\n");
printf("..................................................\n");
printf("Esta aplicacion le ayuda a tomar el control de su dinero:\n");
printf("Registre sus gastos de forma sencilla y visualice\n");
printf("sus totales al instante.\n");
printf("..................................................\n");

}

/*REQ002: Menu principal (limpia la pantalla antes de mostrarlo, REQ007)*/
int mostrarMenu(double saldo) {
    limpiarPantalla();
    printf("MENU PRINCIPAL \nDinero disponible: $%.2f\n\n", saldo);
    printf("1. Registrar gasto\n2. Calcular total\n3. Gasto por categoria\n4. Ver gastos\n5. Ingresar dinero\n6. Salir\n");
    return (int)leerNumero("Elija una opcion: ", 1, 6, 1);
}

/*REQ003: Registrar gasto (opcion 1). Paso por referencia: cambia lista, cantidad y saldo.
  Limpia la pantalla despues de pedir cada dato*/
void registrarGasto(Gasto lista[], int *cantidad, double *saldo) {
    Gasto *g = lista + *cantidad;   /* el gasto nuevo se llena directamente */

    if (*cantidad >= MAX_GASTOS) { printf("\nLa lista esta llena.\n"); return; }
    limpiarPantalla();
    printf("REGISTRAR GASTO\nDinero disponible: $%.2f\n\n", *saldo);
    g->monto = leerNumero("Monto: $", 0.01, 1e9, 0);
    if (g->monto > *saldo) {        /* no puede superar el dinero disponible */
        printf("\nNo alcanza el dinero. Disponible: $%.2f\n", *saldo);
        return;
    }

    limpiarPantalla();
    printf("REGISTRAR GASTO\nMonto: $%.2f\n\n", g->monto);
    g->categoria = leerCategoria();

    limpiarPantalla();
    printf("REGISTRAR GASTO\nMonto: $%.2f\nCategoria: %s\n\n", g->monto, CATEGORIAS[g->categoria]);
    leerFecha("Fecha (dd/mm/aaaa): ", g->fecha);

    limpiarPantalla();
    *saldo -= g->monto;             /* se resta del dinero disponible */
    (*cantidad)++;
    guardarDatos(lista, *cantidad, *saldo);
    printf("Gasto registrado. Dinero disponible: $%.2f\n", *saldo);
}

/*REQ004: Gasto por categoria (opcion 3)*/
void gastoPorCategoria(const Gasto lista[], int cantidad) {
    int c;
    printf("\nGasto por categoria\n");
    for (c = 0; c < NUM_CATEGORIAS; c++)
        printf("%-15s $%.2f\n", CATEGORIAS[c], sumar(lista, cantidad, c));
    printf("\n%-15s $%.2f\n", "TOTAL", sumar(lista, cantidad, -1));
}

/*REQ005: Ver gastos (opcion 4)*/
void verGastos(const Gasto lista[], int cantidad) {
    int i;
    if (!cantidad) { printf("\nAun no hay gastos registrados.\n"); return; }
    printf("\n%-5s %-15s %-12s %s\n", "N", "Categoria", "Fecha", "Monto");
    for (i = 0; i < cantidad; i++)
        printf("%-5d %-15s %-12s $%.2f\n", i + 1, CATEGORIAS[lista[i].categoria], lista[i].fecha, lista[i].monto);
}

/*REQ006: Calcular total (opcion 2)*/
void calcularTotal(const Gasto lista[], int cantidad, double saldo) {
    printf("\nTotal de gastos (%d registrados): $%.2f\nDinero disponible: $%.2f\n",
           cantidad, sumar(lista, cantidad, -1), saldo);
}

/*REQ007: Limpiar pantalla automatico*/
void limpiarPantalla(void) {
    system(LIMPIAR);
}

/*REQ008: Dinero disponible (saldo inicial)*/
double pedirSaldoInicial(void) {
    return leerNumero("Ingrese el dinero que tiene disponible.\nDinero disponible: $", 0.01, 1e9, 0);
}

/*REQ009: Guardar en el archivero. Formato: primera linea = dinero disponible,
  luego una linea por gasto: monto categoria fecha*/
void guardarDatos(const Gasto lista[], int cantidad, double saldo) {
    FILE *f = fopen(ARCHIVO, "w");
    int i;
    if (!f) { printf("\nAviso: no se pudo guardar en %s\n", ARCHIVO); return; }
    fprintf(f, "%.2f\n", saldo);
    for (i = 0; i < cantidad; i++)
        fprintf(f, "%.2f %d %s\n", lista[i].monto, lista[i].categoria, lista[i].fecha);
    fclose(f);
}

/*REQ010: Cargar del archivero al iniciar. Devuelve 1 si habia datos guardados, 0 si no*/
int cargarDatos(Gasto lista[], int *cantidad, double *saldo) {
    FILE *f = fopen(ARCHIVO, "r");
    double monto;
    int cat;
    char fecha[MAX_LINEA];
    if (!f) return 0;
    if (fscanf(f, "%lf", saldo) != 1) { fclose(f); return 0; }
    *cantidad = 0;
    while (*cantidad < MAX_GASTOS && fscanf(f, "%lf %d %10s", &monto, &cat, fecha) == 3) {
        if (cat < 0 || cat >= NUM_CATEGORIAS) continue;     /* ignora lineas danadas */
        lista[*cantidad].monto = monto;
        lista[*cantidad].categoria = cat;
        strcpy(lista[*cantidad].fecha, fecha);
        (*cantidad)++;
    }
    fclose(f);
    return 1;
}

/*REQ011: Ingresar dinero (opcion 5). El monto se suma al dinero disponible*/
void ingresarDinero(const Gasto lista[], int cantidad, double *saldo) {
    double monto;
    limpiarPantalla();
    printf("INGRESAR DINERO\nDinero disponible: $%.2f\n\n", *saldo);
    monto = leerNumero("Monto a ingresar: $", 0.01, 1e9, 0);
    limpiarPantalla();
    *saldo += monto;
    guardarDatos(lista, cantidad, *saldo);
    printf("Dinero ingresado. Dinero disponible: $%.2f\n", *saldo);
}

/*CONTROL DEL PROGRAMA*/

/* Carga el archivero; si no existe, pide el dinero inicial */
void iniciarDatos(Gasto lista[], int *cantidad, double *saldo) {
    if (cargarDatos(lista, cantidad, saldo))
    {
        printf("Se cargaron los datos guardados (%d gastos).\n", *cantidad);
        pausar("Presione Enter para ir al menu...");
    }
    else {
        *saldo = pedirSaldoInicial();
        guardarDatos(lista, *cantidad, *saldo);
    }
}

/* Ejecuta la opcion elegida en el menu */
void ejecutarOpcion(int opcion, Gasto lista[], int *cantidad, double *saldo) {
    switch (opcion) {
        case 1: registrarGasto(lista, cantidad, saldo); break;
        case 2: calcularTotal(lista, *cantidad, *saldo); break;
        case 3: gastoPorCategoria(lista, *cantidad); break;
        case 4: verGastos(lista, *cantidad); break;
        case 5: ingresarDinero(lista, *cantidad, saldo); break;
        case 6: printf("Datos guardados en %s. Hasta luego fue un gusto ayudarle.\n", ARCHIVO); break;
    }
}
