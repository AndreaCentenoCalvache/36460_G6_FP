/*
  CRUD de estudiantes ESPE
  Fundamentos de Programacion - Lenguaje C - Code::Blocks

  C = Create : crearEstudiante
  R = Read   : listarEstudiantes, buscarEstudiante
  U = Update : actualizarEstudiante
  D = Delete : eliminarEstudiante

  Los registros se guardan en el archivo de texto "estudiantes.txt"
  (en el directorio de trabajo del programa), un estudiante por linea:
    ID|apellidos|nombres|correo|P1|P2|P3|promedio|estado
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* COMANDO PARA LIMPIAR LA PANTALLA SEGUN EL SISTEMA */
#ifdef _WIN32
    #define LIMPIAR "cls"
#else
    #define LIMPIAR "clear"
#endif

/* ARCHIVOS */
#define ARCHIVO            "estudiantes.txt"
#define TEMPORAL           "temporal.txt"

/* CONSTANTES */
#define DOMINIO_CORREO     "@espe.edu.ec"
#define SEPARADOR          '|'

#define LONG_ID            9                  /* L + 8 digitos      */
#define TAM_ID             (LONG_ID + 1)      /* +1 para el '\0'    */
#define TAM_APELLIDOS      50
#define TAM_NOMBRES        50
#define TAM_CORREO         80
#define TAM_ESTADO         15
#define TAM_LINEA          128                /* lectura de teclado */
#define TAM_REGISTRO       512                /* lectura de archivo */

#define NOTA_MIN           1.0f
#define NOTA_MAX           20.0f
#define UMBRAL_APROBACION  14.0f

/* ESTRUCTURA ESTUDIANTE */
typedef struct
{
    char  id[TAM_ID];
    char  apellidos[TAM_APELLIDOS];
    char  nombres[TAM_NOMBRES];
    char  correo[TAM_CORREO];
    float notaP1;
    float notaP2;
    float notaP3;
    float promedio;
    char  estado[TAM_ESTADO];
} Estudiante;

/* PROTOTIPOS DE FUNCIONES */
/* Archivo */
static int  leerRegistro(FILE *archivo, Estudiante *e);
static int  escribirRegistro(FILE *archivo, const Estudiante *e);
static int  buscarRegistro(const char *id, Estudiante *destino);
static int  modificarRegistro(const char *id, const Estudiante *nuevo);

/* Validaciones */
static int  validarID(const char *id);
static int  validarCorreo(const char *correo);
static int  textoValido(const char *texto);
static int  existeID(const char *id);

/* Entrada de datos */
static void  leerLinea(char *destino, size_t tam);
static void  leerTexto(const char *mensaje, char *destino, size_t tam);
static void  pedirID(const char *mensaje, char *id);
static void  pedirCorreo(char *correo);
static float ingresarNota(const char *mensaje);
static int   preguntarSiNo(const char *mensaje);
static void  pedirDatos(Estudiante *e);

/* Logica y presentacion */
static void calcularPromedio(Estudiante *e);
static void mostrarEstudiante(const Estudiante *e);
static void limpiarPantalla(void);
static void pausar(void);

/* Operaciones del CRUD */
static void crearEstudiante(void);
static void listarEstudiantes(void);
static void buscarEstudiante(void);
static void actualizarEstudiante(void);
static void eliminarEstudiante(void);
static void menu(void);

int main(void)
{
    menu();

    printf("\nFin del programa.\n");
    return EXIT_SUCCESS;
}

static void menu(void)
{
    char linea[TAM_LINEA];
    char *fin;
    long opcion;

    do
    {
        limpiarPantalla();

        printf("\n");
        printf("        CRUD DE ESTUDIANTES ESPE\n");
        printf("\n");
        printf(" 1. Registrar estudiante\n");
        printf(" 2. Listar estudiantes\n");
        printf(" 3. Buscar estudiante por ID\n");
        printf(" 4. Actualizar estudiante\n");
        printf(" 5. Eliminar estudiante\n");
        printf(" 0. Salir\n");
        printf("\n");
        printf("Seleccione una opcion: ");

        leerLinea(linea, sizeof(linea));
        opcion = strtol(linea, &fin, 10);

        if (fin == linea || *fin != '\0')
            opcion = -1;

        switch (opcion)
        {
            case 1: crearEstudiante();      break;
            case 2: listarEstudiantes();    break;
            case 3: buscarEstudiante();     break;
            case 4: actualizarEstudiante(); break;
            case 5: eliminarEstudiante();   break;
            case 0:                         break;
            default: printf("\nERROR: Opcion no valida.\n");
        }

        if (opcion != 0)
            pausar();

    } while (opcion != 0);
}

/*
 * Lee el siguiente registro valido del archivo.
 * Devuelve 1 si lo leyo y 0 al llegar al final.
 * Se lee la linea completa y luego se separa con sscanf: asi el estado
 * "NO APROBADO" (con espacio) se lee completo y una linea danada no
 * desordena las siguientes.
 * Los limites de %N[...] son el tamano de cada arreglo menos 1.
 */
static int leerRegistro(FILE *archivo, Estudiante *e)
{
    char linea[TAM_REGISTRO];

    while (fgets(linea, sizeof(linea), archivo) != NULL)
    {
        if (sscanf(linea,
                   "%9[^|]|%49[^|]|%49[^|]|%79[^|]|%f|%f|%f|%f|%14[^\n]",
                   e->id, e->apellidos, e->nombres, e->correo,
                   &e->notaP1, &e->notaP2, &e->notaP3,
                   &e->promedio, e->estado) == 9)
        {
            return 1;
        }
    }
    return 0;
}

/* Escribe un registro en el formato del archivo. */
static int escribirRegistro(FILE *archivo, const Estudiante *e)
{
    return fprintf(archivo,
                   "%s%c%s%c%s%c%s%c%.2f%c%.2f%c%.2f%c%.2f%c%s\n",
                   e->id,        SEPARADOR,
                   e->apellidos, SEPARADOR,
                   e->nombres,   SEPARADOR,
                   e->correo,    SEPARADOR,
                   e->notaP1,    SEPARADOR,
                   e->notaP2,    SEPARADOR,
                   e->notaP3,    SEPARADOR,
                   e->promedio,  SEPARADOR,
                   e->estado) > 0;
}

/* Busca un ID en el archivo y, si existe, copia el registro en destino. */
static int buscarRegistro(const char *id, Estudiante *destino)
{
    FILE *archivo = fopen(ARCHIVO, "r");
    Estudiante e;
    int encontrado = 0;

    if (archivo == NULL)
        return 0;

    while (!encontrado && leerRegistro(archivo, &e))
    {
        if (strcmp(e.id, id) == 0)
        {
            *destino = e;
            encontrado = 1;
        }
    }

    fclose(archivo);
    return encontrado;
}

/* Reemplaza (nuevo != NULL) o elimina (nuevo == NULL) el registro con ese ID. */
static int modificarRegistro(const char *id, const Estudiante *nuevo)
{
    FILE *origen = fopen(ARCHIVO, "r");
    FILE *temporal;
    Estudiante e;
    int ok = 1;

    if (origen == NULL)
        return 0;

    temporal = fopen(TEMPORAL, "w");
    if (temporal == NULL)
    {
        fclose(origen);
        return 0;
    }

    while (leerRegistro(origen, &e))
    {
        if (strcmp(e.id, id) == 0)
        {
            if (nuevo != NULL && !escribirRegistro(temporal, nuevo))
                ok = 0;
        }
        else if (!escribirRegistro(temporal, &e))
        {
            ok = 0;
        }
    }

    fclose(origen);
    if (fclose(temporal) != 0)
        ok = 0;

    if (!ok || remove(ARCHIVO) != 0)
    {
        remove(TEMPORAL);
        return 0;
    }

    return rename(TEMPORAL, ARCHIVO) == 0;
}

/*
 * VALIDAR ID. Ejemplo correcto: L00465921
 *  - 9 caracteres
 *  - primer caracter: L
 *  - los 8 siguientes: digitos
 */
static int validarID(const char *id)
{
    int i;

    if (strlen(id) != LONG_ID || id[0] != 'L')
        return 0;

    for (i = 1; i < LONG_ID; i++)
    {
        if (!isdigit((unsigned char)id[i]))
            return 0;
    }
    return 1;
}

/* VALIDAR CORREO INSTITUCIONAL: debe terminar en @espe.edu.ec */
static int validarCorreo(const char *correo)
{
    size_t longitudCorreo  = strlen(correo);
    size_t longitudDominio = strlen(DOMINIO_CORREO);
    size_t i;

    if (longitudCorreo <= longitudDominio || strchr(correo, SEPARADOR) != NULL)
        return 0;

    for (i = 0; i < longitudDominio; i++)
    {
        if (tolower((unsigned char)correo[longitudCorreo - longitudDominio + i])
            != DOMINIO_CORREO[i])
            return 0;
    }
    return 1;
}

/* Texto no vacio (ni solo espacios) y sin el separador del archivo. */
static int textoValido(const char *texto)
{
    int hayContenido = 0;

    for (; *texto != '\0'; texto++)
    {
        if (*texto == SEPARADOR)
            return 0;
        if (!isspace((unsigned char)*texto))
            hayContenido = 1;
    }
    return hayContenido;
}

/* COMPROBAR SI YA EXISTE UN ID */
static int existeID(const char *id)
{
    Estudiante e;
    return buscarRegistro(id, &e);
}

/* Lee una linea completa, quita el '\n' y descarta lo que sobre. */
static void leerLinea(char *destino, size_t tam)
{
    size_t len;
    int c;

    if (fgets(destino, (int)tam, stdin) == NULL)
    {
        printf("\nEntrada cerrada. Se termina el programa.\n");
        exit(EXIT_FAILURE);
    }

    len = strcspn(destino, "\n");
    if (destino[len] == '\n')
    {
        destino[len] = '\0';
    }
    else
    {
        while ((c = getchar()) != '\n' && c != EOF)
        {
        }
    }
}

/* Pide un texto (apellidos / nombres) hasta que sea valido. */
static void leerTexto(const char *mensaje, char *destino, size_t tam)
{
    do
    {
        printf("%s", mensaje);
        leerLinea(destino, tam);

        if (!textoValido(destino))
            printf("ERROR: No puede estar vacio ni contener '%c'.\n", SEPARADOR);

    } while (!textoValido(destino));
}

/* Pide un ID con formato valido (acepta 'l' minuscula y la corrige). */
static void pedirID(const char *mensaje, char *id)
{
    char linea[TAM_LINEA];

    do
    {
        printf("%s", mensaje);
        leerLinea(linea, sizeof(linea));

        if (linea[0] != '\0')
            linea[0] = (char)toupper((unsigned char)linea[0]);

        if (!validarID(linea))
            printf("ERROR: El ID debe tener formato L00465921.\n");

    } while (!validarID(linea));

    strcpy(id, linea);   /* seguro: validarID garantiza 9 caracteres */
}

/* Pide el correo institucional hasta que sea valido. */
static void pedirCorreo(char *correo)
{
    do
    {
        printf("Ingrese correo institucional: ");
        leerLinea(correo, TAM_CORREO);

        if (!validarCorreo(correo))
            printf("ERROR: El correo debe terminar en %s\n", DOMINIO_CORREO);

    } while (!validarCorreo(correo));
}

/* INGRESAR Y VALIDAR UNA NOTA ENTRE NOTA_MIN Y NOTA_MAX (solo numeros) */
static float ingresarNota(const char *mensaje)
{
    char linea[TAM_LINEA];
    char *fin;
    float nota;

    for (;;)
    {
        printf("%s", mensaje);
        leerLinea(linea, sizeof(linea));

        nota = strtof(linea, &fin);

        if (fin == linea)
        {
            printf("ERROR: Ingrese un numero valido.\n");
            continue;
        }

        while (isspace((unsigned char)*fin))
            fin++;

        if (*fin != '\0')
        {
            printf("ERROR: Ingrese solo el numero, sin otros caracteres.\n");
            continue;
        }

        if (nota < NOTA_MIN || nota > NOTA_MAX)
        {
            printf("ERROR: La nota debe estar entre %.0f y %.0f.\n",
                   NOTA_MIN, NOTA_MAX);
            continue;
        }

        return nota;
    }
}

/* Pregunta S/N hasta recibir una respuesta valida. */
static int preguntarSiNo(const char *mensaje)
{
    char linea[TAM_LINEA];
    char r;

    for (;;)
    {
        printf("%s (S/N): ", mensaje);
        leerLinea(linea, sizeof(linea));
        r = (char)toupper((unsigned char)linea[0]);

        if (linea[1] == '\0' && r == 'S')
            return 1;
        if (linea[1] == '\0' && r == 'N')
            return 0;

        printf("ERROR: Responda S o N.\n");
    }
}

/* Pide apellidos, nombres, correo y notas, y calcula el promedio.
 * Lo usan crearEstudiante y actualizarEstudiante (el ID no se toca aqui). */
static void pedirDatos(Estudiante *e)
{
    leerTexto("Ingrese apellidos: ", e->apellidos, sizeof(e->apellidos));
    leerTexto("Ingrese nombres: ",   e->nombres,   sizeof(e->nombres));
    pedirCorreo(e->correo);

    e->notaP1 = ingresarNota("Ingrese Nota P1: ");
    e->notaP2 = ingresarNota("Ingrese Nota P2: ");
    e->notaP3 = ingresarNota("Ingrese Nota P3: ");

    calcularPromedio(e);
}

/*
   CALCULAR PROMEDIO Y ESTADO
   Promedio >= 14 -> APROBADO
   Promedio <  14 -> NO APROBADO
 */
static void calcularPromedio(Estudiante *e)
{
    e->promedio = (e->notaP1 + e->notaP2 + e->notaP3) / 3.0f;

    snprintf(e->estado, sizeof(e->estado), "%s",
             (e->promedio >= UMBRAL_APROBACION) ? "APROBADO" : "NO APROBADO");
}

static void mostrarEstudiante(const Estudiante *e)
{
    printf("\n  ID        : %s\n",   e->id);
    printf("  Apellidos : %s\n",     e->apellidos);
    printf("  Nombres   : %s\n",     e->nombres);
    printf("  Correo    : %s\n",     e->correo);
    printf("  Nota P1   : %.2f\n",   e->notaP1);
    printf("  Nota P2   : %.2f\n",   e->notaP2);
    printf("  Nota P3   : %.2f\n",   e->notaP3);
    printf("  Promedio  : %.2f\n",   e->promedio);
    printf("  Estado    : %s\n",     e->estado);
}

/* Limpia la consola */
static void limpiarPantalla(void)
{
    system(LIMPIAR);
}

/* Espera Enter para que el usuario alcance a leer el resultado */
static void pausar(void)
{
    char tmp[TAM_LINEA];

    printf("\nPresione Enter para volver al menu...");
    leerLinea(tmp, sizeof(tmp));
}

/* CREATE: CREAR / ADICIONAR ESTUDIANTE */
static void crearEstudiante(void)
{
    FILE *archivo;
    Estudiante e;
    int repetido;
    int ok;

    limpiarPantalla();
    memset(&e, 0, sizeof(e));

    printf("\n");
    printf("        REGISTRAR ESTUDIANTE ESPE\n");
    printf("\n");

    /* Ingresar y validar ID (formato y que no este repetido) */
    do
    {
        pedirID("\nIngrese ID Ej. L00465921: ", e.id);

        repetido = existeID(e.id);
        if (repetido)
            printf("ERROR: El ID ya se encuentra registrado.\n");

    } while (repetido);

    pedirDatos(&e);

    printf("\nPromedio: %.2f", e.promedio);
    printf("\nEstado  : %s\n", e.estado);

    /* Abrir archivo en modo adicion: conserva los registros anteriores */
    archivo = fopen(ARCHIVO, "a");
    if (archivo == NULL)
    {
        printf("\nERROR: No se pudo abrir el archivo.\n");
        return;
    }

    ok = escribirRegistro(archivo, &e);
    if (fclose(archivo) != 0)
        ok = 0;

    if (ok)
        printf("\nEstudiante registrado correctamente.\n");
    else
        printf("\nERROR: No se pudo guardar el registro.\n");
}

/* READ: LISTAR TODOS LOS ESTUDIANTES */
static void listarEstudiantes(void)
{
    FILE *archivo;
    Estudiante e;
    int total = 0;

    limpiarPantalla();
    archivo = fopen(ARCHIVO, "r");

    if (archivo == NULL)
    {
        printf("\nNo existen registros.\n");
        return;
    }

    printf("\n%-10s %-18s %-18s %-28s %5s %5s %5s %6s  %s\n",
           "ID", "APELLIDOS", "NOMBRES", "CORREO",
           "P1", "P2", "P3", "PROM", "ESTADO");
    while (leerRegistro(archivo, &e))
    {
        printf("%-10s %-18.18s %-18.18s %-28.28s %5.2f %5.2f %5.2f %6.2f  %s\n",
               e.id, e.apellidos, e.nombres, e.correo,
               e.notaP1, e.notaP2, e.notaP3, e.promedio, e.estado);
        total++;
    }

    fclose(archivo);

    if (total == 0)
        printf("No existen registros.\n");
    else
        printf("\nTotal de estudiantes: %d\n", total);
}

/* READ: BUSCAR ESTUDIANTE POR ID */
static void buscarEstudiante(void)
{
    char idBuscar[TAM_ID];
    Estudiante e;

    limpiarPantalla();
    pedirID("\nIngrese ID a buscar: ", idBuscar);

    if (buscarRegistro(idBuscar, &e))
        mostrarEstudiante(&e);
    else
        printf("\nNo se encontro un estudiante con el ID %s.\n", idBuscar);
}

/* UPDATE: ACTUALIZAR ESTUDIANTE (el ID no se modifica) */
static void actualizarEstudiante(void)
{
    char idBuscar[TAM_ID];
    Estudiante e;

    limpiarPantalla();
    pedirID("\nIngrese ID a actualizar: ", idBuscar);

    if (!buscarRegistro(idBuscar, &e))
    {
        printf("\nNo se encontro un estudiante con el ID %s.\n", idBuscar);
        return;
    }

    printf("\nDatos actuales:");
    mostrarEstudiante(&e);

    printf("\nIngrese los nuevos datos (el ID no cambia).\n");
    pedirDatos(&e);

    printf("\nNuevo promedio: %.2f", e.promedio);
    printf("\nNuevo estado  : %s\n", e.estado);

    if (modificarRegistro(idBuscar, &e))
        printf("\nEstudiante actualizado correctamente.\n");
    else
        printf("\nERROR: No se pudo actualizar el registro.\n");
}

/* DELETE: ELIMINAR ESTUDIANTE */
static void eliminarEstudiante(void)
{
    char idBuscar[TAM_ID];
    Estudiante e;

    limpiarPantalla();
    pedirID("\nIngrese ID a eliminar: ", idBuscar);

    if (!buscarRegistro(idBuscar, &e))
    {
        printf("\nNo se encontro un estudiante con el ID %s.\n", idBuscar);
        return;
    }

    mostrarEstudiante(&e);

    if (!preguntarSiNo("\nDesea eliminar este estudiante?"))
    {
        printf("\nOperacion cancelada.\n");
        return;
    }

    if (modificarRegistro(idBuscar, NULL))
        printf("\nEstudiante eliminado correctamente.\n");
    else
        printf("\nERROR: No se pudo eliminar el registro.\n");
}
