
/*
===============================================================================
PROYECTO: CRUD DE ESTUDIANTES ESPE
CÓDIGO DOCUMENTADO CON BUENAS PRÁCTICAS

Buenas prácticas:
1. Organizar el programa mediante funciones.
2. Utilizar nombres descriptivos.
3. Validar los datos antes de guardarlos.
4. Limitar la lectura de cadenas para evitar desbordamientos.
5. Comprobar la apertura de archivos.
6. Cerrar los archivos después de utilizarlos.
7. Reutilizar funciones.
8. Utilizar punteros para modificar estructuras.
===============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <direct.h>

#define CARPETA "ESTUDIANTE_CRUD"
#define ARCHIVO "ESTUDIANTE_CRUD/ESTUDIANTE CRUD.txt"

/*
RF01: Estructura que agrupa los datos de cada estudiante.
*/
typedef struct
{
    char id[10];
    char apellidos[50];
    char nombres[50];
    char correo[80];
    float notaP1;
    float notaP2;
    float notaP3;
    float promedio;
    char estado[15];
} Estudiante;

/* Declaración de funciones */
void crearCarpeta(void);
void limpiarBuffer(void);
int validarID(char id[]);
int validarCorreo(char correo[]);
float ingresarNota(char mensaje[]);
void calcularPromedio(Estudiante *e);
void registrarEstudiante(void);
void mostrarMenu(void);
void listarEstudiantes(void);
void buscarEstudiante(void);
void actualizarEstudiante(void);
void eliminarEstudiante(void);

/*
FUNCIÓN PRINCIPAL
El menú permite seleccionar las operaciones CRUD.
*/
int main()
{
    int opcion;

    crearCarpeta();

    do
    {
        mostrarMenu();
        scanf("%d", &opcion);
        limpiarBuffer();

        switch (opcion)
        {
            case 1:
                registrarEstudiante();
                break;

            case 2:
                listarEstudiantes();
                break;

            case 3:
                buscarEstudiante();
                break;

            case 4:
                actualizarEstudiante();
                break;

            case 5:
                eliminarEstudiante();
                break;

            case 6:
                printf("\nFin del programa.\n");
                break;

            default:
                printf("\nOpcion no valida.\n");
                break;
        }

    } while (opcion != 6);

    return 0;
}

/*
MENÚ PRINCIPAL
*/
void mostrarMenu(void)
{
    printf("\n========================================\n");
    printf("         CRUD ESTUDIANTES ESPE\n");
    printf("========================================\n");
    printf("1. Registrar estudiante\n");
    printf("2. Listar estudiantes\n");
    printf("3. Buscar estudiante\n");
    printf("4. Actualizar estudiante\n");
    printf("5. Eliminar estudiante\n");
    printf("6. Salir\n");
    printf("----------------------------------------\n");
    printf("Seleccione una opcion: ");
}

/*
RF07: Crear la carpeta donde se almacenaran los registros.
*/
void crearCarpeta(void)
{
    _mkdir(CARPETA);
}

/*
Limpiar el buffer de entrada.
*/
void limpiarBuffer(void)
{
    int c;

    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

/*
RF02: Validar que el ID tenga 9 caracteres:
una L seguida de 8 digitos.
*/
int validarID(char id[])
{
    int i;

    if (strlen(id) != 9)
        return 0;

    if (id[0] != 'L' && id[0] != 'l')
        return 0;

    for (i = 1; i < 9; i++)
    {
        if (!isdigit(id[i]))
            return 0;
    }

    id[0] = 'L';

    return 1;
}

/*
RF04: Validar que el correo termine en @espe.edu.ec.
*/
int validarCorreo(char correo[])
{
    char dominio[] = "@espe.edu.ec";

    int lc = strlen(correo);
    int ld = strlen(dominio);

    if (lc <= ld)
        return 0;

    return strcmp(correo + lc - ld, dominio) == 0;
}

/*
RF05: Ingresar y validar las notas entre 0 y 20.
*/
float ingresarNota(char mensaje[])
{
    float nota;

    do
    {
        printf("%s", mensaje);
        scanf("%f", &nota);
        limpiarBuffer();

        if (nota < 0 || nota > 20)
        {
            printf("ERROR: La nota debe estar entre 0 y 20.\n");
        }

    } while (nota < 0 || nota > 20);

    return nota;
}

/*
RF06: Calcular el promedio y determinar el estado.
Se utiliza un puntero para modificar los datos del estudiante.
*/
void calcularPromedio(Estudiante *e)
{
    e->promedio = (e->notaP1 + e->notaP2 + e->notaP3) / 3.0;

    if (e->promedio >= 14)
        strcpy(e->estado, "APROBADO");
    else
        strcpy(e->estado, "NO APROBADO");
}

/*
RF03, RF05, RF06 y RF08:
Registrar un estudiante y guardar sus datos en el archivo.
*/
void registrarEstudiante(void)
{
    FILE *archivo;
    Estudiante e;

    printf("\n========================================\n");
    printf("      REGISTRAR ESTUDIANTE ESPE\n");
    printf("========================================\n");

    /* Validar ID */
    do
    {
        printf("Ingrese ID Ej. L00007077: ");
        scanf("%9s", e.id);
        limpiarBuffer();

        if (!validarID(e.id))
            printf("ERROR: Formato de ID incorrecto.\n");

    } while (!validarID(e.id));

    /* Ingresar apellidos */
    printf("Ingrese apellidos: ");
    fgets(e.apellidos, sizeof(e.apellidos), stdin);
    e.apellidos[strcspn(e.apellidos, "\n")] = '\0';

    /* Ingresar nombres */
    printf("Ingrese nombres: ");
    fgets(e.nombres, sizeof(e.nombres), stdin);
    e.nombres[strcspn(e.nombres, "\n")] = '\0';

    /* Validar correo institucional */
    do
    {
        printf("Ingrese correo institucional: ");
        fgets(e.correo, sizeof(e.correo), stdin);
        e.correo[strcspn(e.correo, "\n")] = '\0';

        if (!validarCorreo(e.correo))
            printf("ERROR: El correo debe terminar en @espe.edu.ec\n");

    } while (!validarCorreo(e.correo));

    /* Ingresar las tres notas */
    e.notaP1 = ingresarNota("Ingrese Nota P1: ");
    e.notaP2 = ingresarNota("Ingrese Nota P2: ");
    e.notaP3 = ingresarNota("Ingrese Nota P3: ");

    /* Calcular promedio */
    calcularPromedio(&e);

    printf("\nPromedio: %.2f\n", e.promedio);
    printf("Estado  : %s\n", e.estado);

    /*
    RF08: El modo "a" permite agregar registros sin borrar los anteriores.
    */
    archivo = fopen(ARCHIVO, "a");

    if (archivo == NULL)
    {
        printf("ERROR: No se pudo abrir el archivo.\n");
        return;
    }

    fprintf(archivo,
            "%s|%s|%s|%s|%.2f|%.2f|%.2f|%.2f|%s\n",
            e.id,
            e.apellidos,
            e.nombres,
            e.correo,
            e.notaP1,
            e.notaP2,
            e.notaP3,
            e.promedio,
            e.estado);

    fclose(archivo);

    printf("Registro guardado correctamente.\n");
}

/*
LISTAR ESTUDIANTES
Leer y mostrar todos los registros guardados.
*/
void listarEstudiantes(void)
{
    FILE *archivo = fopen(ARCHIVO, "r");

    char linea[350];
    Estudiante e;
    int n = 0;

    printf("\n========================================\n");
    printf("         LISTAR ESTUDIANTES ESPE\n");
    printf("========================================\n");

    if (archivo == NULL)
    {
        printf("No hay registros guardados.\n");
        return;
    }

    while (fgets(linea, sizeof(linea), archivo) != NULL)
    {
        linea[strcspn(linea, "\r\n")] = '\0';

        if (sscanf(linea,
                   "%9[^|]|%49[^|]|%49[^|]|%79[^|]|%f|%f|%f|%f|%14[^\n]",
                   e.id,
                   e.apellidos,
                   e.nombres,
                   e.correo,
                   &e.notaP1,
                   &e.notaP2,
                   &e.notaP3,
                   &e.promedio,
                   e.estado) == 9)
        {
            n++;

            printf("%d. %s | %s | %s | %s | %.2f | %.2f | %.2f | %.2f | %s\n",
                   n,
                   e.id,
                   e.apellidos,
                   e.nombres,
                   e.correo,
                   e.notaP1,
                   e.notaP2,
                   e.notaP3,
                   e.promedio,
                   e.estado);
        }
    }

    if (n == 0)
        printf("No hay registros guardados.\n");

    fclose(archivo);
}

/*
BUSCAR ESTUDIANTE
Buscar un registro utilizando el ID.
*/
void buscarEstudiante(void)
{
    FILE *archivo = fopen(ARCHIVO, "r");

    char linea[350], idBuscado[10];
    Estudiante e;
    int encontrado = 0;

    printf("\n========================================\n");
    printf("          BUSCAR ESTUDIANTE ESPE\n");
    printf("========================================\n");

    if (archivo == NULL)
    {
        printf("No hay registros guardados.\n");
        return;
    }

    printf("Ingrese ID Ej. L00007077: ");
    scanf("%9s", idBuscado);
    limpiarBuffer();

    if (idBuscado[0] == 'l')
        idBuscado[0] = 'L';

    while (fgets(linea, sizeof(linea), archivo) != NULL)
    {
        linea[strcspn(linea, "\r\n")] = '\0';

        if (sscanf(linea,
                   "%9[^|]|%49[^|]|%49[^|]|%79[^|]|%f|%f|%f|%f|%14[^\n]",
                   e.id,
                   e.apellidos,
                   e.nombres,
                   e.correo,
                   &e.notaP1,
                   &e.notaP2,
                   &e.notaP3,
                   &e.promedio,
                   e.estado) == 9)
        {
            if (strcmp(e.id, idBuscado) == 0)
            {
                printf("ID       : %s\n", e.id);
                printf("Apellidos: %s\n", e.apellidos);
                printf("Nombres  : %s\n", e.nombres);
                printf("Correo   : %s\n", e.correo);
                printf("Nota P1  : %.2f\n", e.notaP1);
                printf("Nota P2  : %.2f\n", e.notaP2);
                printf("Nota P3  : %.2f\n", e.notaP3);
                printf("Promedio : %.2f\n", e.promedio);
                printf("Estado   : %s\n", e.estado);

                encontrado = 1;
                break;
            }
        }
    }

    if (!encontrado)
        printf("Estudiante no encontrado.\n");

    fclose(archivo);
}

/*
ACTUALIZAR ESTUDIANTE
Modificar los datos de un estudiante mediante un archivo temporal.
*/
void actualizarEstudiante(void)
{
    FILE *archivo = fopen(ARCHIVO, "r");
    FILE *temp;

    char linea[350], idBuscado[10];
    Estudiante e;
    int encontrado = 0;

    printf("\n========================================\n");
    printf("        ACTUALIZAR ESTUDIANTE ESPE\n");
    printf("========================================\n");

    if (archivo == NULL)
    {
        printf("No hay registros guardados.\n");
        return;
    }

    temp = fopen("ESTUDIANTE_CRUD/temp.txt", "w");

    if (temp == NULL)
    {
        printf("ERROR: No se pudo crear archivo temporal.\n");
        fclose(archivo);
        return;
    }

    printf("Ingrese ID Ej. L00007077: ");
    scanf("%9s", idBuscado);
    limpiarBuffer();

    if (idBuscado[0] == 'l')
        idBuscado[0] = 'L';

    while (fgets(linea, sizeof(linea), archivo) != NULL)
    {
        linea[strcspn(linea, "\r\n")] = '\0';

        if (sscanf(linea,
                   "%9[^|]|%49[^|]|%49[^|]|%79[^|]|%f|%f|%f|%f|%14[^\n]",
                   e.id,
                   e.apellidos,
                   e.nombres,
                   e.correo,
                   &e.notaP1,
                   &e.notaP2,
                   &e.notaP3,
                   &e.promedio,
                   e.estado) == 9)
        {
            if (strcmp(e.id, idBuscado) == 0)
            {
                encontrado = 1;

                printf("Ingrese apellidos: ");
                fgets(e.apellidos, sizeof(e.apellidos), stdin);
                e.apellidos[strcspn(e.apellidos, "\n")] = '\0';

                printf("Ingrese nombres: ");
                fgets(e.nombres, sizeof(e.nombres), stdin);
                e.nombres[strcspn(e.nombres, "\n")] = '\0';

                do
                {
                    printf("Ingrese correo institucional: ");
                    fgets(e.correo, sizeof(e.correo), stdin);
                    e.correo[strcspn(e.correo, "\n")] = '\0';

                    if (!validarCorreo(e.correo))
                        printf("ERROR: El correo debe terminar en @espe.edu.ec\n");

                } while (!validarCorreo(e.correo));

                e.notaP1 = ingresarNota("Ingrese Nota P1: ");
                e.notaP2 = ingresarNota("Ingrese Nota P2: ");
                e.notaP3 = ingresarNota("Ingrese Nota P3: ");

                calcularPromedio(&e);
            }

            fprintf(temp,
                    "%s|%s|%s|%s|%.2f|%.2f|%.2f|%.2f|%s\n",
                    e.id,
                    e.apellidos,
                    e.nombres,
                    e.correo,
                    e.notaP1,
                    e.notaP2,
                    e.notaP3,
                    e.promedio,
                    e.estado);
        }
    }

    fclose(archivo);
    fclose(temp);

    remove(ARCHIVO);
    rename("ESTUDIANTE_CRUD/temp.txt", ARCHIVO);

    if (encontrado)
        printf("Registro actualizado correctamente.\n");
    else
        printf("Estudiante no encontrado.\n");
}

/*
ELIMINAR ESTUDIANTE
Eliminar un registro utilizando un archivo temporal.
*/
void eliminarEstudiante(void)
{
    FILE *archivo = fopen(ARCHIVO, "r");
    FILE *temp;

    char linea[350], idBuscado[10];
    Estudiante e;
    int encontrado = 0;

    printf("\n========================================\n");
    printf("         ELIMINAR ESTUDIANTE ESPE\n");
    printf("========================================\n");

    if (archivo == NULL)
    {
        printf("No hay registros guardados.\n");
        return;
    }

    temp = fopen("ESTUDIANTE_CRUD/temp.txt", "w");

    if (temp == NULL)
    {
        printf("ERROR: No se pudo crear archivo temporal.\n");
        fclose(archivo);
        return;
    }

    printf("Ingrese ID Ej. L00007077: ");
    scanf("%9s", idBuscado);
    limpiarBuffer();

    if (idBuscado[0] == 'l')
        idBuscado[0] = 'L';

    while (fgets(linea, sizeof(linea), archivo) != NULL)
    {
        linea[strcspn(linea, "\r\n")] = '\0';

        if (sscanf(linea,
                   "%9[^|]|%49[^|]|%49[^|]|%79[^|]|%f|%f|%f|%f|%14[^\n]",
                   e.id,
                   e.apellidos,
                   e.nombres,
                   e.correo,
                   &e.notaP1,
                   &e.notaP2,
                   &e.notaP3,
                   &e.promedio,
                   e.estado) == 9)
        {
            if (strcmp(e.id, idBuscado) == 0)
            {
                encontrado = 1;
                continue;
            }

            fprintf(temp,
                    "%s|%s|%s|%s|%.2f|%.2f|%.2f|%.2f|%s\n",
                    e.id,
                    e.apellidos,
                    e.nombres,
                    e.correo,
                    e.notaP1,
                    e.notaP2,
                    e.notaP3,
                    e.promedio,
                    e.estado);
        }
    }

    fclose(archivo);
    fclose(temp);

    remove(ARCHIVO);
    rename("ESTUDIANTE_CRUD/temp.txt", ARCHIVO);

    if (encontrado)
        printf("Registro eliminado correctamente.\n");
    else
        printf("Estudiante no encontrado.\n");
}
