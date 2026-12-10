#include "main.h"

int main() {
    int opcion;
    char texto[MAX_TEXTO];
    char *codigos[MAX_CHARS];

    for (int i = 0; i < MAX_CHARS; i++) codigos[i] = NULL;

    if (!abrir_archivos(&opcion)) {
        cerrar_archivos();
        return 1;
    }

    if (opcion == 1) {
        if (!leer_linea(texto, sizeof(texto))) {
            printf("Error al leer el texto\n");
            cerrar_archivos();
            return 1;
        }

        if (strlen(texto) == 0) {
            printf("Texto vacio\n");
            cerrar_archivos();
            return 1;
        }

        int freq[MAX_CHARS];
        contar_frecuencias(texto, freq);

        Frecuencia freqs[MAX_CHARS];
        int num_distintos = 0;
        for (int i = 0; i < MAX_CHARS; i++) {
            if (freq[i] > 0) {
                freqs[num_distintos].caracter = (char)i;
                freqs[num_distintos].frecuencia = freq[i];
                num_distintos++;
            }
        }

        Nodo *raiz = construir_arbol(freqs, num_distintos);
        if (raiz == NULL) {
            printf("Error al construir el arbol\n");
            cerrar_archivos();
            return 1;
        }

        char codigo[MAX_CHARS];
        generar_codigos(raiz, codigo, 0, codigos);

        imprimir_codigos(codigos, freq);

        char *binario = (char *)malloc(strlen(texto) * MAX_CHARS + 1);
        if (binario == NULL) {
            printf("Error de memoria\n");
            liberar_arbol(raiz);
            cerrar_archivos();
            return 1;
        }
        codificar(texto, codigos, binario);

        printf("\nCadena codificada:\n%s\n", binario);

        int bits_codificados = costo_total(freq, codigos);
        int bits_original    = (int)strlen(texto) * 8;

        printf("\nCosto total:    %d bits\n", bits_codificados);
        printf("Costo original: %d bits\n", bits_original);

        if (bits_original > 0) {
            float ahorro = 100.0f - ((float)bits_codificados * 100.0f / (float)bits_original);
            printf("Ahorro:         %.1f%%\n", ahorro);
        }

        if (!guardar_tabla(codigos, freq)) {
            printf("Error: no se pudo guardar tabla.txt\n");
        }

        for (int i = 0; i < MAX_CHARS; i++) if (codigos[i]) free(codigos[i]);
        liberar_arbol(raiz);
        free(binario);
    }
    else if (opcion == 2) {
        char binario[MAX_BIN];

        if (!leer_linea(binario, sizeof(binario))) {
            printf("Error al leer la cadena binaria\n");
            cerrar_archivos();
            return 1;
        }

        if (strlen(binario) == 0) {
            printf("Cadena vacia\n");
            cerrar_archivos();
            return 1;
        }

        if (!cargar_tabla(codigos)) {
            cerrar_archivos();
            return 1;
        }

        Nodo *raiz = arbol_desde_codigos(codigos);
        if (raiz == NULL) {
            printf("Error al reconstruir el arbol\n");
            for (int i = 0; i < MAX_CHARS; i++) if (codigos[i]) free(codigos[i]);
            cerrar_archivos();
            return 1;
        }

        char *decodificado = (char *)malloc(strlen(binario) + 1);
        if (decodificado == NULL) {
            printf("Error de memoria\n");
            liberar_arbol(raiz);
            for (int i = 0; i < MAX_CHARS; i++) if (codigos[i]) free(codigos[i]);
            cerrar_archivos();
            return 1;
        }
        decodificar(binario, raiz, decodificado);

        printf("\nCadena decodificada:\n%s\n", decodificado);

        liberar_arbol(raiz);
        for (int i = 0; i < MAX_CHARS; i++) if (codigos[i]) free(codigos[i]);
        free(decodificado);
    }
    else {
        printf("Opcion invalida\n");
    }

    cerrar_archivos();
    return 0;
}