/Revisado por Julian Hernandez/

/*Calculadora de Gastos Personales
Asignatura:Fundamentos de Programacion
Carrera:Electronica y Automatizacion
Integgrantes: Centeno Andrea, Hernández Julián
NRC:36460
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#ifdef _WIN32
#define COMANDO_LIMPIAR "cls"
#else
#define COMANDO_LIMPIAR "clear"
#endif

/* Valores fijos en un solo lugar */
#define MAX_GASTOS 100
#define NUM_CATEGORIAS 5
#define MAX_LINEA 100
#define MAX_FECHA 11
#define NOMBRE_PROGRAMA "CALCULADORA DE GASTOS"
#define GRUPO "Grupo 6"

const char *CATEGORIAS[NUM_CATEGORIAS] = {
    "Alimentacion", "Transporte", "Salud", "Educacion", "Otros"
};

typedef struct {
    double monto;
    int categoria;
    char fecha[MAX_FECHA];
} Gasto;

/*NUEVAS FUNCIONES DE REDUCCIÓN DE CÓDIGO*/

/* Retorna 1 si está vacía e imprime el aviso, reduciendo código repetido */
int verificarListaVacia(int cantidad) {
    if (cantidad == 0) {
        printf("\nAun no hay gastos registrados.\n");
        return 1;
    }
    return 0;
}

/* Centraliza la impresión estandarizada de montos */
void imprimirLineaTotal(const char *texto, double valor) {
    printf("%-15s $%.2f\n", texto, valor);
}

/*LECTURA SEGURA DE DATOS*/

void leerLinea(const char *mensaje, char *destino, int tam) {
    printf("%s", mensaje);
    if (fgets(destino, tam, stdin) == NULL) {
        printf("\nEntrada cerrada. Fin del programa.\n");
        exit(0);
    }
    if (strchr(destino, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
    destino[strcspn(destino, "\n")] = '\0';
}

int leerEntero(const char *mensaje) {
    char linea[MAX_LINEA], *fin;
    long valor;
    while (1) {
        leerLinea(mensaje, linea, MAX_LINEA);
        valor = strtol(linea, &fin, 10);
        while (isspace((unsigned char)*fin)) fin++;
        if (fin != linea && *fin == '\0' && valor >= -1000000 && valor <= 1000000) return (int)valor;
        printf("Entrada invalida. Escriba un numero entero.\n");
    }
}

double leerMonto(const char *mensaje) {
    char linea[MAX_LINEA], *fin;
    double valor;
    while (1) {
        leerLinea(mensaje, linea, MAX_LINEA);
        valor = strtod(linea, &fin);
        while (isspace((unsigned char)*fin)) fin++;
        if (fin != linea && *fin == '\0' && isfinite(valor) && valor > 0) return valor;
        printf("Monto invalido. Debe ser un numero mayor que 0.\n");
    }
}

int esFechaValida(const char *f) {
    int diasMes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (strlen(f) != 10 || f[2] != '/' || f[5] != '/') return 0;
    for (int i = 0; i < 10; i++) {
        if (i != 2 && i != 5 && !isdigit((unsigned char)f[i])) return 0;
    }
    int dia = (f[0] - '0') * 10 + (f[1] - '0');
    int mes = (f[3] - '0') * 10 + (f[4] - '0');
    int anio = atoi(f + 6);
    if (anio < 2000 || anio > 2100 || mes < 1 || mes > 12) return 0;
    if (mes == 2 && ((anio % 4 == 0 && anio % 100 != 0) || anio % 400 == 0)) diasMes[1] = 29;
    return dia >= 1 && dia <= diasMes[mes - 1];
}

void leerFecha(const char *mensaje, char *destino) {
    char linea[MAX_LINEA];
    while (1) {
        leerLinea(mensaje, linea, MAX_LINEA);
        if (esFechaValida(linea)) { strcpy(destino, linea); return; }
        printf("Fecha invalida. Use el formato dd/mm/aaaa (ejemplo: 09/11/2026).\n");
    }
}

int leerCategoria(void) {
    printf("Categorias:\n");
    for (int i = 0; i < NUM_CATEGORIAS; i++) printf("  %d. %s\n", i + 1, CATEGORIAS[i]);
    int opcion = leerEntero("Elija la categoria: ");
    while (opcion < 1 || opcion > NUM_CATEGORIAS) {
        printf("Categoria invalida. Elija un numero del 1 al %d.\n", NUM_CATEGORIAS);
        opcion = leerEntero("Elija la categoria: ");
    }
    return opcion - 1;
}

/*REQUERIMIENTOS DE INTERFAZ*/

void mostrarBienvenida(void) {
    char tmp[MAX_LINEA];
    printf("   %s\n   %s\nBienvenido\n", NOMBRE_PROGRAMA, GRUPO);
    printf("Este programa le permite registrar sus gastos,\nver el total y saber en que categoria gasta mas.\n");
    leerLinea("Presione Enter para continuar...", tmp, MAX_LINEA);
}

double pedirSaldoInicial(void) {
    printf("\nIngrese el dinero que tiene disponible.\n");
    return leerMonto("Dinero disponible: $");
}

void mostrarMenu(double saldo) {
    printf("MENU PRINCIPAL \nDinero disponible: $%.2f\n\n", saldo);
    printf("1. Registrar gasto\n2. Calcular total\n3. Gasto por categoria\n4. Ver gastos\n5. Salir\n");
}

void limpiarPantalla(void) { system(COMANDO_LIMPIAR); }
void pausar(void) { char tmp[MAX_LINEA]; leerLinea("\nPresione Enter para volver al menu...", tmp, MAX_LINEA); }

/*REQUERIMIENTOS DE LOGICA*/

void registrarGasto(Gasto lista[], int *cantidad, double *saldo) {
    if (*cantidad >= MAX_GASTOS) { printf("\nLa lista esta llena.\n"); return; }
    printf("Registrar gasto \n");
    double monto = leerMonto("Monto: $");
    if (monto > *saldo) { printf("\nNo alcanza el dinero. Disponible: $%.2f\n", *saldo); return; }

    int categoria = leerCategoria();
    char fecha[MAX_FECHA];
    leerFecha("Fecha (dd/mm/aaaa): ", fecha);

    lista[*cantidad].monto = monto;
    lista[*cantidad].categoria = categoria;
    strcpy(lista[*cantidad].fecha, fecha);
    (*cantidad)++;
    *saldo -= monto;

    printf("Gasto registrado. Dinero disponible: $%.2f\n", *saldo);
}

void calcularTotal(const Gasto lista[], int cantidad, double saldo) {
    double total = 0;
    if (verificarListaVacia(cantidad)) {
        imprimirLineaTotal("Total:", 0.0);
        printf("Dinero disponible: $%.2f\n", saldo);
        return;
    }
    for (int i = 0; i < cantidad; i++) total += lista[i].monto;
    printf("Total de gastos (%d registrados): $%.2f\n", cantidad, total);
    printf("Dinero disponible: $%.2f\n", saldo);
}

void gastoPorCategoria(const Gasto lista[], int cantidad) {
    if (verificarListaVacia(cantidad)) return;
    double acumulador, totalGeneral = 0;
    printf("Gasto por categoria\n");
    for (int c = 0; c < NUM_CATEGORIAS; c++) {
        acumulador = 0;
        for (int i = 0; i < cantidad; i++) {
            if (lista[i].categoria == c) acumulador += lista[i].monto;
        }
        totalGeneral += acumulador;
        imprimirLineaTotal(CATEGORIAS[c], acumulador);
    }
    printf("\n");
    imprimirLineaTotal("TOTAL", totalGeneral);
}

void verGastos(const Gasto lista[], int cantidad) {
    if (verificarListaVacia(cantidad)) return;
    printf("\n%-5s %-15s %-12s %s\n", "N", "Categoria", "Fecha", "Monto");
    for (int i = 0; i < cantidad; i++) {
        printf("%-5d %-15s %-12s $%.2f\n", i + 1, CATEGORIAS[lista[i].categoria], lista[i].fecha, lista[i].monto);
    }
}

int main(void) {
    Gasto lista[MAX_GASTOS];
    int cantidad = 0, opcion;
    double saldo;

    mostrarBienvenida();
    saldo = pedirSaldoInicial();

    do {
        limpiarPantalla();
        mostrarMenu(saldo);
        opcion = leerEntero("Elija una opcion: ");

        switch (opcion) {
            case 1: registrarGasto(lista, &cantidad, &saldo); break;
            case 2: calcularTotal(lista, cantidad, saldo); break;
            case 3: gastoPorCategoria(lista, cantidad); break;
            case 4: verGastos(lista, cantidad); break;
            case 5: printf("\nHasta luego\n"); break;
            default: printf("\nOpcion no valida\n");
        }
        if (opcion != 5) pausar();
    } while (opcion != 5);

    return 0;
}

