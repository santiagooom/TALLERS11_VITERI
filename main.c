#include <stdio.h>
#include <string.h>

#define MAX_LIBROS 10
#define TITULO_LEN 100
#define AUTOR_LEN 50
#define ESTADO_LEN 10 

// ESTRUCTURA 
typedef struct {
    int id;
    char titulo[TITULO_LEN];
    char autor[AUTOR_LEN];
    int anio;
    char estado[ESTADO_LEN]; // "Disponible" o "Prestado"
    int activo;              // 1 = existe, 0 = eliminado (soft delete)
} Libro;

//  PROTOTIPOS 
void limpiarBuffer(void);
int leerEntero(const char *mensaje, int min, int max);
void leerCadena(const char *mensaje, char *dest, int tam);

int buscarPorID(Libro libros[], int n, int id);
int buscarPorTitulo(Libro libros[], int n, const char *titulo);

void registrarLibro(Libro libros[], int *n);
void mostrarLibros(Libro libros[], int n);
void buscarLibro(Libro libros[], int n);
void actualizarEstado(Libro libros[], int n);
void eliminarLibro(Libro libros[], int *n);

void imprimirEncabezadoTabla(void);
void imprimirLibroFila(const Libro *l);

// MAIN 
int main(void) {
    Libro libros[MAX_LIBROS];
    int n = 0;

    // Inicializar
    for (int i = 0; i < MAX_LIBROS; i++) {
        libros[i].activo = 0;
    }

    int opcion;
    do {
        printf("\n========== SISTEMA BIBLIOTECA SMART (Taller S11) ==========\n");
        printf("1. Registra un libro\n");
        printf("2. Muestra la lista de libros\n");
        printf("3. Busca un libro (ID o Titulo)\n");
        printf("4. Actualiza el estado del libro (Disponible/Prestado)\n");
        printf("5. Eliminar libro\n");
        printf("0. Salir\n");
        printf("===========================================================\n");

        opcion = leerEntero("Elige una opcion: ", 0, 5);

        switch (opcion) {
            case 1: registrarLibro(libros, &n); break;
            case 2: mostrarLibros(libros, n); break;
            case 3: buscarLibro(libros, n); break;
            case 4: actualizarEstado(libros, n); break;
            case 5: eliminarLibro(libros, &n); break;
            case 0: printf("Saliendo, gracias por usar el sistema.\n"); break;
        }

    } while (opcion != 0);

    return 0;
}

// UTILIDADES 
void limpiarBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

int leerEntero(const char *mensaje, int min, int max) {
    int x;
    int ok;

    do {
        printf("%s", mensaje);
        ok = scanf("%d", &x);

        if (!ok) {
            printf("Tu entrada no fue valida. Por favor ingresa SOLO numeros.\n");
            limpiarBuffer();
            continue;
        }

        if (x < min || x > max) {
            printf("Fuera de rango (%d a %d). Intenta de nuevo.\n", min, max);
        }

        limpiarBuffer();
    } while (!ok || x < min || x > max);

    return x;
}

void leerCadena(const char *mensaje, char *dest, int tam) {
    printf("%s", mensaje);
    if (fgets(dest, tam, stdin) != NULL) {
        size_t len = strlen(dest);
        if (len > 0 && dest[len - 1] == '\n') {
            dest[len - 1] = '\0';
        }
    }
}

// BUSQUEDAS 
int buscarPorID(Libro libros[], int n, int id) {
    for (int i = 0; i < n; i++) {
        if (libros[i].activo == 1 && libros[i].id == id) {
            return i;
        }
    }
    return -1;
}

int buscarPorTitulo(Libro libros[], int n, const char *titulo) {
    for (int i = 0; i < n; i++) {
        if (libros[i].activo == 1 && strcmp(libros[i].titulo, titulo) == 0) {
            return i;
        }
    }
    return -1;
}

// FUNCIONES PRINCIPALES
void registrarLibro(Libro libros[], int *n) {
    if (*n >= MAX_LIBROS) {
        printf("No es posible agregar mas de %d libros.\n", MAX_LIBROS);
        return;
    }

    Libro nuevo;

    nuevo.id = leerEntero("ID del libro (entero): ", 1, 1000000);

    if (buscarPorID(libros, *n, nuevo.id) != -1) {
        printf("Error: el ID ya existe. Debe ser unico.\n");
        return;
    }

    leerCadena("Titulo: ", nuevo.titulo, TITULO_LEN);
    leerCadena("Autor: ", nuevo.autor, AUTOR_LEN);
    nuevo.anio = leerEntero("Ano de publicacion: ", 0, 2100);

    // Estado inicial por defecto
    strcpy(nuevo.estado, "Disponible");
    nuevo.activo = 1;

    libros[*n] = nuevo;
    (*n)++;

    printf("El libro se registro de manera exitosa :D\n");
}

void mostrarLibros(Libro libros[], int n) {
    int hay = 0;
    imprimirEncabezadoTabla();

    for (int i = 0; i < n; i++) {
        if (libros[i].activo == 1) {
            imprimirLibroFila(&libros[i]);
            hay = 1;
        }
    }

    if (!hay) {
        printf("(No se encuentran registrados)\n");
    }
}

void buscarLibro(Libro libros[], int n) {
    if (n == 0) {
        printf("No se encuentran libros para buscar.\n");
        return;
    }

    int opcion = leerEntero("Buscar por: 1) ID  2) Titulo : ", 1, 2);

    if (opcion == 1) {
        int id = leerEntero("Ingresa el ID: ", 1, 1000000);
        int idx = buscarPorID(libros, n, id);
        if (idx == -1) {
            printf("No se encontro un libro con ese ID.\n");
        } else {
            printf("\nLibro encontrado:\n");
            imprimirEncabezadoTabla();
            imprimirLibroFila(&libros[idx]);
        }
    } else {
        char titulo[TITULO_LEN];
        leerCadena("Ingresa el titulo exacto: ", titulo, TITULO_LEN);
        int idx = buscarPorTitulo(libros, n, titulo);
        if (idx == -1) {
            printf("No se encontro un libro con ese titulo.\n");
        } else {
            printf("\nLibro encontrado exitosamente:\n");
            imprimirEncabezadoTabla();
            imprimirLibroFila(&libros[idx]);
        }
    }
}

void actualizarEstado(Libro libros[], int n) {
    if (n == 0) {
        printf("No hay libros para actualizar.\n");
        return;
    }

    int id = leerEntero("Ingresa el ID del libro a actualizar: ", 1, 1000000);
    int idx = buscarPorID(libros, n, id);

    if (idx == -1) {
        printf("No se encontro un libro con ese ID.\n");
        return;
    }

    // Toggle de estado
    if (strcmp(libros[idx].estado, "Disponible") == 0) {
        strcpy(libros[idx].estado, "Prestado");
    } else {
        strcpy(libros[idx].estado, "Disponible");
    }

    printf("Estado actualizado exitosamente.\n");
}

void eliminarLibro(Libro libros[], int *n) {
    if (*n == 0) {
        printf("No se encontraron libros para eliminar.\n");
        return;
    }

    int id = leerEntero("Ingresa el ID del libro que vas a eliminar: ", 1, 1000000);
    int idx = buscarPorID(libros, *n, id);

    if (idx == -1) {
        printf("No existe un libro con ese ID.\n");
        return;
    }

    libros[idx].activo = 0;
    printf("Libro eliminado correctamente.\n");
}

// TABLA 
void imprimirEncabezadoTabla(void) {
    printf("\n%-6s | %-35s | %-20s | %-6s | %-10s\n", "ID", "TITULO", "AUTOR", "ANIO", "ESTADO");
    printf("---------------------------------------------------------------------------------------------\n");
}

void imprimirLibroFila(const Libro *l) {
    printf("%-6d | %-35s | %-20s | %-6d | %-10s\n",
           l->id, l->titulo, l->autor, l->anio, l->estado);
}
