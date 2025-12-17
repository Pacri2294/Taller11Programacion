#include <stdio.h>
#include <string.h>

#define MAXTit 100
#define MAXaut 50
#define MAXLibros 10
#define MAXEstado 15

#define ID_MIN 1
#define ID_MAX 99999
#define ANIO_MIN 1900
#define ANIO_MAX 2025

struct Libro {
    int IDLibro;
    char titulo[MAXTit];
    char autor[MAXaut];
    int anioPub;
    char estado[MAXEstado];
};

void registrarLibro(struct Libro libros[], int *cantidadLibros, int indice);
void mostrarLibros(struct Libro libros[], int cantidadLibros);
void buscarLibro(struct Libro libros[], int cantidadLibros);
void actualizarEstado(struct Libro libros[], int cantidadLibros);
void eliminarLibro(struct Libro libros[], int *cantidadLibros);
int validIDUnico(struct Libro libros[], int cantidadLibros, int id);
int leerEnteroValidado(const char mensaje[], int min, int max);

int main() {
    struct Libro libros[MAXLibros];
    int numLibros = 0;
    int opcion;
    int iniciales;

    printf("*** SISTEMA DE BIBLIOTECA ***\n");

    do {
        iniciales = leerEnteroValidado(
            "Cuantos libros desea ingresar inicialmente (0 a 10): ", 0, MAXLibros);
    } while (iniciales < 0 || iniciales > MAXLibros);

    for (int i = 0; i < iniciales; i++) {
        printf("\n--- Registro del libro %d ---\n", i + 1);
        registrarLibro(libros, &numLibros, numLibros);
    }

    do {
        printf("\n1. Registrar libro adicional\n");
        printf("2. Mostrar libros\n");
        printf("3. Buscar libro\n");
        printf("4. Actualizar estado\n");
        printf("5. Eliminar libro\n");
        printf("0. Salir\n");

        opcion = leerEnteroValidado("Opcion: ", 0, 5);

        switch (opcion) {
            case 1:
                if (numLibros < MAXLibros)
                    registrarLibro(libros, &numLibros, numLibros);
                else
                    printf("No se pueden registrar mas de 10 libros.\n");
                break;
            case 2: 
            mostrarLibros(libros, numLibros); 
            break;

            case 3: 
            buscarLibro(libros, numLibros); 
            break;

            case 4: 
            actualizarEstado(libros, numLibros); 
            break;

            case 5: 
            eliminarLibro(libros, &numLibros); 
            break;
        }
    } while (opcion != 0);

    return 0;
}


int leerEnteroValidado(const char mensaje[], int min, int max) {
    int valor, r, c;
    int valido = 0 ;

    while (!valido) {
        printf("%s", mensaje);
        r = scanf("%d", &valor);
        while ((c = getchar()) != '\n' && c != EOF);

        if (r == 1 && valor >= min && valor <= max) {
            valido = 1;
        } else {
            printf("Error: Ingrese un numero entre %d y %d.\n", min, max);
        }
    }
    return valor;
}

int validIDUnico(struct Libro libros[], int cantidadLibros, int id) {
    for (int i = 0; i < cantidadLibros; i++)
        if (libros[i].IDLibro == id)
            return 0;
    return 1;
}

void registrarLibro(struct Libro libros[], int *cantidadLibros, int indice) {
    int i, c, id;

    do {
        id = leerEnteroValidado("Ingrese el ID del libro: ", ID_MIN, ID_MAX);
        if (!validIDUnico(libros, *cantidadLibros, id)){
            printf("Error: ID repetido.\n");
        }
    } while (!validIDUnico(libros, *cantidadLibros, id));

    libros[indice].IDLibro = id;

    while ((c = getchar()) != '\n' && c != EOF);  //Nota: no usar '\0' porque no ha sido lo mismo que EOF

    printf("Ingrese el titulo: ");
    fgets(libros[indice].titulo, MAXTit, stdin);
    libros[indice].titulo[strcspn(libros[indice].titulo, "\n")] = '\0';

    printf("Ingrese el autor: ");
    fgets(libros[indice].autor, MAXaut, stdin);
    libros[indice].autor[strcspn(libros[indice].autor, "\n")] = '\0';

    libros[indice].anioPub =leerEnteroValidado("Ingrese el anio de publicacion: ", ANIO_MIN, ANIO_MAX);

    const char *estado = "Disponible";
    for (i = 0; i < MAXEstado - 1 && estado[i] != '\0'; i++){
        libros[indice].estado[i] = estado[i];
    }
    libros[indice].estado[i] = '\0';
    (*cantidadLibros)++;
}

void mostrarLibros(struct Libro libros[], int cantidadLibros) {
    if (cantidadLibros == 0) {
        printf("\n============= Biblioteca sin libros =========\n");
        return;
    }

    printf("\n=========================================================================================\n");
    printf("|  ID   | Titulo                           | Autor                 | Anio   | Estado      |\n");
    printf("===========================================================================================\n");

    for (int i = 0; i < cantidadLibros; i++) {
        printf("| %-5d | %-35.35s | %-20.20s | %-4d | %-11.11s |\n", libros[i].IDLibro, libros[i].titulo, libros[i].autor, libros[i].anioPub, libros[i].estado);
    }

    printf("===========================================================================================\n");
}


void buscarLibro(struct Libro libros[], int cantidadLibros) {
    if (cantidadLibros == 0) {
        printf("*** No hay libros registrados ***\n");
        return;
    }

    int opcion = leerEnteroValidado("Buscar por ID (1) o Titulo (2): ", 1, 2);
    int c, encontrado = 0;

    if (opcion == 1) {
        int id = leerEnteroValidado("Ingrese ID: ", ID_MIN, ID_MAX);
        for (int i = 0; i < cantidadLibros; i++) {
            if (libros[i].IDLibro == id) {
                printf("Titulo: %s\nAutor: %s\nAnio: %d\nEstado: %s\n",
                       libros[i].titulo, libros[i].autor,
                       libros[i].anioPub, libros[i].estado);
                encontrado = 1;
                break;
            }
        }
    } else {
        char titulo[MAXTit];
        while ((c = getchar()) != '\n' && c != EOF);

        printf("Ingrese titulo: ");
        fgets(titulo, MAXTit, stdin);
        titulo[strcspn(titulo, "\n")] = 0;

        for (int i = 0; i < cantidadLibros; i++) {
            if (strcmp(libros[i].titulo, titulo) == 0) {
                printf("ID: %d\nAutor: %s\nAnio: %d\nEstado: %s\n",
                       libros[i].IDLibro, libros[i].autor,
                       libros[i].anioPub, libros[i].estado);
                encontrado = 1;
                break;
            }
        }
    }

    if (!encontrado)
        printf("*** Libro no encontrado ***\n");
}

void actualizarEstado(struct Libro libros[], int cantidadLibros) {
    int id = leerEnteroValidado("Ingrese ID del libro: ", ID_MIN, ID_MAX);

    for (int i = 0; i < cantidadLibros; i++) {
        if (libros[i].IDLibro == id) {

            const char *nuevoEstado;
            if (strcmp(libros[i].estado, "Disponible") == 0) {
                nuevoEstado = "Prestado";
            } else {
                nuevoEstado = "Disponible";
            }

            int j = 0;
            while (nuevoEstado[j] != '\0') {
                libros[i].estado[j] = nuevoEstado[j];
                j++;
            }
            libros[i].estado[j] = '\0';

            printf("====== Estado actualizado =====\n");
            return;
        }
    }
    printf("*** Libro no encontrado ***\n");
}


void eliminarLibro(struct Libro libros[], int *cantidadLibros) {
    int id = leerEnteroValidado("Ingrese ID a eliminar: ", ID_MIN, ID_MAX);
    char r;
    int c;

    for (int i = 0; i < *cantidadLibros; i++) {
        if (libros[i].IDLibro == id) {
            printf("Confirmar eliminacion (S/N): ");
            while ((c = getchar()) != '\n' && c != EOF);
            scanf(" %c", &r);

            if (r == 'S' || r == 's') {
                for (int j = i; j < *cantidadLibros - 1; j++)
                    libros[j] = libros[j + 1];
                (*cantidadLibros)--;
                printf("*** Libro eliminado ***\n");
            }
            return;
        }
    }
    printf("*** Libro no encontrado ***\n");
}


