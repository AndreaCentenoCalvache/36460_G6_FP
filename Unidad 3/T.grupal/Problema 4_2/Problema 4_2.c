#include <stdio.h>
#include <stdlib.h>

#define TAM 8            /* filas y columnas de cada mapa */
#define NUM_LETRAS 27    /* letras del alfabeto */
#define ENIE '~'         /* representa a la letra enie */

struct letras
{
    char cod_ASCII;   /* letra representada */
    int mptos[TAM][TAM];  /* mapa de puntos */
};

/* Prototipos */
void cargar_tabla(struct letras tab_let[NUM_LETRAS]);
void leer_matriz(int mp[TAM][TAM]);
int contar_coincidencias(const int mp[TAM][TAM], const int letra[TAM][TAM]);
char busca_caracter(const int mp[TAM][TAM], const struct letras tab_let[NUM_LETRAS]);
void imprimir_letra(char letra);

/* Dibujos de las 27 letras: cada numero es una fila de 8 puntos.
   El caracter '~' representa a la letra enie. */
void cargar_tabla(struct letras tab_let[NUM_LETRAS])
{
    const char codigos[] = "abcdefghijklmn~opqrstuvwxyz";
    const unsigned char filas[NUM_LETRAS][TAM] = {
        {0x3C,0x42,0x02,0x3C,0x42,0x82,0x42,0x3D}, /* a */
        {0x40,0x40,0x40,0x7C,0x42,0x42,0x42,0x7C}, /* b */
        {0x00,0x00,0x3C,0x42,0x40,0x40,0x42,0x3C}, /* c */
        {0x02,0x02,0x02,0x3E,0x42,0x42,0x42,0x3E}, /* d */
        {0x00,0x00,0x3C,0x42,0x7E,0x40,0x40,0x3C}, /* e */
        {0x0C,0x12,0x10,0x7C,0x10,0x10,0x10,0x10}, /* f */
        {0x00,0x3E,0x42,0x42,0x3E,0x02,0x42,0x3C}, /* g */
        {0x40,0x40,0x40,0x5C,0x62,0x42,0x42,0x42}, /* h */
        {0x10,0x00,0x30,0x10,0x10,0x10,0x10,0x38}, /* i */
        {0x04,0x00,0x0C,0x04,0x04,0x04,0x44,0x38}, /* j */
        {0x40,0x40,0x44,0x48,0x70,0x48,0x44,0x42}, /* k */
        {0x30,0x10,0x10,0x10,0x10,0x10,0x10,0x38}, /* l */
        {0x00,0x00,0x76,0x49,0x49,0x49,0x49,0x49}, /* m */
        {0x00,0x00,0x5C,0x62,0x42,0x42,0x42,0x42}, /* n */
        {0x3C,0x00,0x5C,0x62,0x42,0x42,0x42,0x42}, /* enie */
        {0x00,0x00,0x3C,0x42,0x42,0x42,0x42,0x3C}, /* o */
        {0x00,0x7C,0x42,0x42,0x7C,0x40,0x40,0x40}, /* p */
        {0x00,0x3E,0x42,0x42,0x3E,0x02,0x02,0x02}, /* q */
        {0x00,0x00,0x5C,0x62,0x40,0x40,0x40,0x40}, /* r */
        {0x00,0x00,0x3E,0x40,0x3C,0x02,0x02,0x7C}, /* s */
        {0x10,0x10,0x7C,0x10,0x10,0x10,0x12,0x0C}, /* t */
        {0x00,0x00,0x42,0x42,0x42,0x42,0x46,0x3A}, /* u */
        {0x00,0x00,0x42,0x42,0x42,0x24,0x24,0x18}, /* v */
        {0x00,0x00,0x41,0x49,0x49,0x49,0x49,0x36}, /* w */
        {0x00,0x00,0x42,0x24,0x18,0x18,0x24,0x42}, /* x */
        {0x00,0x42,0x42,0x42,0x3E,0x02,0x42,0x3C}, /* y */
        {0x00,0x00,0x7E,0x04,0x08,0x10,0x20,0x7E}  /* z */
    };
    int k, i, j;

    for (k = 0; k < NUM_LETRAS; k++)
    {
        tab_let[k].cod_ASCII = codigos[k];
        for (i = 0; i < TAM; i++)
            for (j = 0; j < TAM; j++)
                tab_let[k].mptos[i][j] = (filas[k][i] >> (TAM - 1 - j)) & 1;
    }
}

/* Pide los 64 valores de la matriz */
void leer_matriz(int mp[TAM][TAM])
{
    int i, j;

    printf("Ingrese la matriz (solo 0 y 1):\n");
    for (i = 0; i < TAM; i++)
    {
        for (j = 0; j < TAM; j++)
        {
            do
            {
                printf("Fila %d, columna %d: ", i + 1, j + 1);
                if (scanf("%d", &mp[i][j]) != 1)
                {
                    printf("Dato incorrecto, fin del programa.\n");
                    exit(1);
                }
            } while (mp[i][j] != 0 && mp[i][j] != 1);
        }
    }
}

/* Cuenta los puntos iguales entre dos matrices */
int contar_coincidencias(const int mp[TAM][TAM], const int letra[TAM][TAM])
{
    int i, j, contador = 0;

    for (i = 0; i < TAM; i++)
    {
        for (j = 0; j < TAM; j++)
        {
            if (mp[i][j] == letra[i][j])
            {
                contador++;
            }
        }
    }
    return contador;
}

/* Devuelve la letra mas parecida */
char busca_caracter(const int mp[TAM][TAM], const struct letras tab_let[NUM_LETRAS])
{
    int k;
    float similitud, max = -1;
    char caracter = ' ';

    for (k = 0; k < NUM_LETRAS; k++)
    {
        similitud = contar_coincidencias(mp, tab_let[k].mptos) / (float)(TAM * TAM);

        if (similitud > max)
        {
            max = similitud;
            caracter = tab_let[k].cod_ASCII;
        }
    }
    return caracter;
}

/* Muestra el resultado en pantalla */
void imprimir_letra(char letra)
{
    if (letra == ENIE)
    {
        printf("La letra mas parecida es: enie\n");
    }
    else
    {
        printf("La letra mas parecida es: %c\n", letra);
    }
}

int main(void)
{
    int mp[TAM][TAM] = {0};
    struct letras tab_let[NUM_LETRAS];
    char letra;

    cargar_tabla(tab_let);
    leer_matriz(mp);
    letra = busca_caracter((const int (*)[TAM])mp, tab_let);
    imprimir_letra(letra);

    return 0;
}
