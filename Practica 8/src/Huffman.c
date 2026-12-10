#include "main.h"

//Crea un nuevo nodo hoja (sus dos nodos hijos se inicializan en null)
Nodo *crear_nodo(char c, int freq) {
    Nodo *nuevo = (Nodo *)malloc(sizeof(Nodo));
    if (nuevo == NULL) 
        return NULL;
    nuevo->caracter = c;
    nuevo->frecuencia = freq;
    nuevo->izq = NULL;
    nuevo->der = NULL;
    return nuevo;
}

/*Construye el arbol: ordena las frecuencias con quicksort, crea un nodo hoja por cada caracter
distinto y los pone en un arreglo. Aquí comienza el proceso de tomar los dos de menor frecuencia,
los saca del arreglo (recorre la posición de los restantes) y crea un nodo padre con la suma de
las frecuencias para volver a insertarlo. Esto ocurre siempre que exista más de 1 nodo en el arreglo*/
Nodo *construir_arbol(Frecuencia *freqs, int num_distintos) {
    if (num_distintos == 0) 
        return NULL;

    quick_sort2(freqs, num_distintos);

    Nodo *nodos[MAX_CHARS];
    int total = num_distintos;

    for (int i = 0; i < num_distintos; i++) {
        nodos[i] = crear_nodo(freqs[i].caracter, freqs[i].frecuencia);
        if (nodos[i] == NULL) 
            return NULL;
    }

    while (total > 1) {
        Nodo *a = nodos[0];
        Nodo *b = nodos[1];

        for (int i = 2; i < total; i++) {
            nodos[i - 2] = nodos[i];
        }
        total -= 2;

        Nodo *padre = crear_nodo('\0', a->frecuencia + b->frecuencia);
        if (padre == NULL) 
            return NULL;
        padre->izq = a;
        padre->der = b;

        int pos = total;
        while (pos > 0 && nodos[pos - 1]->frecuencia > padre->frecuencia) {
            nodos[pos] = nodos[pos - 1];
            pos--;
        }
        nodos[pos] = padre;
        total++;
    }

    return nodos[0];
}

void liberar_arbol(Nodo *raiz) {
    if (raiz == NULL) 
        return;
    liberar_arbol(raiz->izq);
    liberar_arbol(raiz->der);
    free(raiz);
}

/*Recorre el arbol y asigna un código. Si es una hoja, asigna caracter nulo, a menos que sea el 
único nodo del arbol, en ese caso asiga 0. Cuando tiene hijos, agrega 0 al codigo si va por el
hijo izquierdo o 1 si es por el hijo derecho.*/ 
void generar_codigos(Nodo *raiz, char *codigo, int profundidad, char **codigos) {
    if (raiz == NULL) return;

    if (raiz->izq == NULL && raiz->der == NULL) {
        codigo[profundidad] = '\0';

        if (profundidad == 0) {
            codigos[(unsigned char)raiz->caracter] = (char *)malloc(2);
            codigos[(unsigned char)raiz->caracter][0] = '0';
            codigos[(unsigned char)raiz->caracter][1] = '\0';
            return;
        }

        int len = strlen(codigo);
        codigos[(unsigned char)raiz->caracter] = (char *)malloc(len + 1);
        strcpy(codigos[(unsigned char)raiz->caracter], codigo);
        return;
    }

    codigo[profundidad] = '0';
    generar_codigos(raiz->izq, codigo, profundidad + 1, codigos);

    codigo[profundidad] = '1';
    generar_codigos(raiz->der, codigo, profundidad + 1, codigos);
}

//Recorre la cadena caracter por caracter y va concatenando 
void codificar(const char *texto, char **codigos, char *salida) {
    salida[0] = '\0';
    int i = 0;
    while (texto[i] != '\0') {
        char *c = codigos[(unsigned char)texto[i]];
        if (c != NULL) 
            strcat(salida, c);
        i++;
    }
}

/*Empieza por la raiz. Si el codigo es cero, baja a la izuiqerda, de lo contrario lo hace a la
derecha. Cuando llega a una hoja (izquierdo y derecho nulos), toma el caracter de ese y regresa
a raíz*/
void decodificar(const char *binario, Nodo *raiz, char *salida) {
    salida[0] = '\0';
    if (raiz == NULL) 
        return;

    if (raiz->izq == NULL && raiz->der == NULL) {
        int i = 0;
        while (binario[i] != '\0') {
            salida[i] = raiz->caracter;
            i++;
        }
        salida[i] = '\0';
        return;
    }

    Nodo *actual = raiz;
    int i = 0, k = 0;
    while (binario[i] != '\0') {
        if (binario[i] == '0') 
            actual = actual->izq;
        else 
            actual = actual->der;

        if (actual->izq == NULL && actual->der == NULL) {
            salida[k++] = actual->caracter;
            actual = raiz;
        }
        i++;
    }
    salida[k] = '\0';
}

//recorre arreglo freq y suma 1 en la posicion del caracter cada vez que aparece
bool contar_frecuencias(const char *texto, int *freq) {
    if (texto == NULL || freq == NULL) return ERROR;

    for (int i = 0; i < MAX_CHARS; i++) freq[i] = 0;

    int i = 0;
    while (texto[i] != '\0') {
        freq[(unsigned char)texto[i]]++;
        i++;
    }
    return true;
}

//intercambia dos estructuras frecuencia 
void swap_frec(Frecuencia *a, Frecuencia *b) {
    Frecuencia aux = *a;
    *a = *b;
    *b = aux;
}

int particion(Frecuencia *arr, int ini, int fin) {
    int pivote = arr[fin].frecuencia;
    int i = ini - 1;

    for (int j = ini; j < fin; j++) {
        if (arr[j].frecuencia <= pivote) {
            i++;
            if (i != j) swap_frec(&arr[i], &arr[j]);
        }
    }
    swap_frec(&arr[i + 1], &arr[fin]);
    return i + 1;
}

void quick_sort2(Frecuencia *arr, int n) {
    if (n < 2) return;

    while (n > 1) {
        int piv = particion(arr, 0, n - 1);

        if (piv < n - piv - 1) {
            quick_sort2(arr, piv);
            arr += piv + 1;
            n   -= piv + 1;
        } else {
            quick_sort2(arr + piv + 1, n - piv - 1);
            n = piv;
        }
    }
}

//Va recorriendo la cadena codificada y multiplica su frecuencia por su longitud, para sumar todo
int costo_total(int *freq, char **codigos) {
    int total = 0;
    for (int i = 0; i < MAX_CHARS; i++) {
        if (freq[i] > 0 && codigos[i] != NULL) {
            total += freq[i] * (int)strlen(codigos[i]);
        }
    }
    return total;
}

void imprimir_codigos(char **codigos, int *freq) {
    printf("\nTabla de codigos:\n\n");
    printf("Caracter\tFrecuencia\tCodigo\n");
    for (int i = 0; i < MAX_CHARS; i++) {
        if (freq[i] > 0) {
            if (i == ' ') printf("'ESPACIO'\t%d\t\t%s\n", freq[i], codigos[i]);
            else printf("'%c'\t\t%d\t\t%s\n", (char)i, freq[i], codigos[i]);
        }
    }
}

bool leer_linea(char *buffer, int max) {
    if (fgets(buffer, max, stdin) == NULL) 
        return false;

    int len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') 
        buffer[len - 1] = '\0';
    return true;
}