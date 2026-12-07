#include "main.h"

bool guardar_tabla(char **codigos, int *freq) {
    FILE *f = fopen("tabla.txt", "w");
    if (f == NULL) return false;

    int contador = 0;
    for (int i = 0; i < MAX_CHARS; i++) {
        if (freq[i] > 0 && codigos[i] != NULL) contador++;
    }
    fprintf(f, "%d\n", contador);

    for (int i = 0; i < MAX_CHARS; i++) {
        if (freq[i] > 0 && codigos[i] != NULL) {
            fprintf(f, "%d %s\n", i, codigos[i]);
        }
    }

    fclose(f);
    return true;
}

//Lee el archivo u en cada linea lee el ascii y su codigo correspondiente, para copiarlo en un arreglo
bool cargar_tabla(char **codigos) {
    FILE *f = fopen("tabla.txt", "r");
    if (f == NULL) {
        printf("Error: no se encontro 'tabla.txt'\n");
        printf("Ejecuta primero la opcion de codificar.\n");
        return false;
    }

    for (int i = 0; i < MAX_CHARS; i++) codigos[i] = NULL;

    int total = 0;
    if (fscanf(f, "%d", &total) != 1) {
        fclose(f);
        return false;
    }

    for (int i = 0; i < total; i++) {
        int ascii;
        char buffer[256];

        if (fscanf(f, "%d %255s", &ascii, buffer) != 2) 
            break;

        int len = strlen(buffer);
        codigos[ascii] = (char *)malloc(len + 1);
        if (codigos[ascii] != NULL) 
            strcpy(codigos[ascii], buffer);
    }

    fclose(f);
    return true;
}

/*Crea el nodo raíz. Recorre el código bit por bit; si hay un cero, crea el hijo iz uierdo si no existe y baja;
si es 1, crea el derecho si no existe y baja. A cada nodo se le guarda el caracter*/
Nodo *arbol_desde_codigos(char **codigos) {
    int distintos = 0, unico = -1;
    for (int i = 0; i < MAX_CHARS; i++) {
        if (codigos[i] != NULL) {
            distintos++;
            unico = i;
        }
    }
    if (distintos == 0) 
        return NULL;

    Nodo *raiz = crear_nodo('\0', 0);
    if (raiz == NULL) 
        return NULL;

    if (distintos == 1) {
        raiz->izq = crear_nodo((char)unico, 0);
        return raiz;
    }

    for (int i = 0; i < MAX_CHARS; i++) {
        if (codigos[i] == NULL) 
            continue;

        Nodo *actual = raiz;
        char *c = codigos[i];
        int j = 0;
        while (c[j] != '\0') {
            if (c[j] == '0') {
                if (actual->izq == NULL) actual->izq = crear_nodo('\0', 0);
                actual = actual->izq;
            } else {
                if (actual->der == NULL) actual->der = crear_nodo('\0', 0);
                actual = actual->der;
            }
            j++;
        }
        actual->caracter = (char)i;
    }

    return raiz;
}