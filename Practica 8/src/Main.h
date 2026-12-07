#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define ERROR false

#define MAX_TEXTO 10000
#define MAX_BIN   2000000
#define MAX_CHARS 256

typedef struct nodo {
    char caracter;
    int frecuencia;
    struct nodo *izq;
    struct nodo *der;
} Nodo;

typedef struct {
    char caracter;
    int frecuencia;
} Frecuencia;

bool abrir_archivos(int *opcion);
void cerrar_archivos();

Nodo *crear_nodo(char c, int freq);
Nodo *construir_arbol(Frecuencia *freqs, int num_distintos);
void generar_codigos(Nodo *raiz, char *codigo, int profundidad, char **codigos);
void codificar(const char *texto, char **codigos, char *salida);
void decodificar(const char *binario, Nodo *raiz, char *salida);
void liberar_arbol(Nodo *raiz);

bool contar_frecuencias(const char *texto, int *freq);
void swap_frec(Frecuencia *a, Frecuencia *b);
int particion(Frecuencia *arr, int ini, int fin);
void quick_sort2(Frecuencia *arr, int n);
int costo_total(int *freq, char **codigos);
void imprimir_codigos(char **codigos, int *freq);
bool leer_linea(char *buffer, int max);

bool guardar_tabla(char **codigos, int *freq);
bool cargar_tabla(char **codigos);
Nodo *arbol_desde_codigos(char **codigos);

#endif