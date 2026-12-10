#include "main.h"

bool abrir_archivos(int *opcion) {
    freopen("entrada.txt", "r", stdin);
    freopen("resultado.txt", "w", stdout);

    if (stdin == NULL || stdout == NULL) {
        fprintf(stderr, "Error al abrir los archivos\n");
        return ERROR;
    }

    char buffer[50];
    if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        *opcion = atoi(buffer);
        printf("%d\n", *opcion);
    } else {
        printf("Error al leer la opcion\n");
        return ERROR;
    }

    return true;
}

void cerrar_archivos() {
    fflush(stdout);
    fclose(stdin);
    fclose(stdout);
}