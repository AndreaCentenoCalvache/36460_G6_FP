//Revision del codio se hizo 04/12/2026b JRUIZ
//hola

//Revisado por Julian Hernandez/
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

const char *CATEGORIAS[NUM_CATEGORIAS] = {"Alimentacion", "Transporte", "Salud", "Educacion", "Otros"};

typedef struct {
    double monto;
    int categoria;      /* indice en CATEGORIAS */
    char fecha[11];     /* dd/mm/aaaa */
} Gasto;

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

/*REQ003: Registrar gasto (opcion 1). Paso por referencia: cambia lista, cantidad y saldo*/
void registrarGasto(Gasto lista[], int *cantidad, double *saldo) {
    Gasto *g = lista + *cantidad;   /* el gasto nuevo se llena directamente */
    int i;

    if (*cantidad >= MAX_GASTOS) { printf("\nLa lista esta llena.\n"); return; }
    printf("Registrar gasto \n");
    g->monto = leerNumero("Monto: $", 0.01, 1e9, 0);
    if (g->monto > *saldo) {        /* no puede superar el dinero disponible */
        printf("\nNo alcanza el dinero. Disponible: $%.2f\n", *saldo);
        return;
    }
    printf("Categorias:\n");
    for (i = 0; i < NUM_CATEGORIAS; i++) printf("  %d. %s\n", i + 1, CATEGORIAS[i]);
    g->categoria = (int)leerNumero("Elija la categoria: ", 1, NUM_CATEGORIAS, 1) - 1;
    leerFecha("Fecha (dd/mm/aaaa): ", g->fecha);
    *saldo -= g->monto;             /* se resta del dinero disponible */
    (*cantidad)++;
    printf("\nGasto registrado. Dinero disponible: $%.2f\n", *saldo);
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

int main(void) {
    Gasto lista[MAX_GASTOS];
    int cantidad = 0, opcion;
    double saldo;
    char tmp[MAX_LINEA];

    /*REQ001: Bienvenida*/
    printf("   CALCULADORA DE GASTOS\n   Grupo 6\n\nBienvenido\n");
    printf("Este programa le permite registrar sus gastos,\nver el total y saber en que categoria gasta mas.\n");
    leerLinea("Presione Enter para continuar...", tmp);

    /*REQ008: Dinero disponible (saldo inicial)*/
    saldo = leerNumero("\nIngrese el dinero que tiene disponible.\nDinero disponible: $", 0.01, 1e9, 0);

    do {
        system(LIMPIAR);            /*REQ007: limpiar pantalla automatico*/
        /*REQ002: Menu principal*/
        printf("MENU PRINCIPAL \nDinero disponible: $%.2f\n\n", saldo);
        printf("1. Registrar gasto\n2. Calcular total\n3. Gasto por categoria\n4. Ver gastos\n5. Salir\n");
        opcion = (int)leerNumero("Elija una opcion: ", 1, 5, 1);

        switch (opcion) {
            case 1: registrarGasto(lista, &cantidad, &saldo); break;
            case 2: printf("\nTotal de gastos (%d registrados): $%.2f\nDinero disponible: $%.2f\n",
                           cantidad, sumar(lista, cantidad, -1), saldo); break;
            case 3: gastoPorCategoria(lista, cantidad); break;
            case 4: verGastos(lista, cantidad); break;
            case 5: printf("\nHasta luego.\n"); break;
        }
        if (opcion != 5) leerLinea("\nPresione Enter para volver al menu...", tmp);
    } while (opcion != 5);

    return 0;
}
