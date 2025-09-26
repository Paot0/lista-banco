#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Cliente {
    char nombre[30];
    int tipo; // 0 = normal, 1 = preferente
    struct Cliente *sig;
} Cliente;


Cliente* crearCliente(char nombre[], int tipo) {
    Cliente *nuevo = (Cliente*)malloc(sizeof(Cliente));
    strcpy(nuevo->nombre, nombre);
    nuevo->tipo = tipo;
    nuevo->sig = NULL;
    return nuevo;
}

void insertar(Cliente **inicio, Cliente **fin, char nombre[], int tipo) {
    Cliente *nuevo = crearCliente(nombre, tipo);
    if (*inicio == NULL) {
        *inicio = *fin = nuevo;
    } else if (tipo == 1) {
        nuevo->sig = *inicio;
        *inicio = nuevo;
    } else {
        (*fin)->sig = nuevo;
        *fin = nuevo;
    }
}

void atender(Cliente **inicio, Cliente **fin) {
    if (*inicio == NULL) {
        printf("No hay clientes en la fila.\n");
        return;
    }
    Cliente *temp = *inicio;
    printf("Atendiendo a: %s\n", temp->nombre);
    *inicio = (*inicio)->sig;
    if (*inicio == NULL) *fin = NULL;
    free(temp);
}

void mostrar(Cliente *inicio) {
    if (inicio == NULL) {
        printf("La fila está vacía.\n");
        return;
    }
    while (inicio != NULL) {
        printf("[%s - %s] -> ", inicio->nombre,
               inicio->tipo == 1 ? "Pref" : "Norm");
        inicio = inicio->sig;
    }
    printf("NULL\n");
}

// divide la fila en dos
void dividirFila(Cliente *fila,  Cliente **prefIni, Cliente **prefFin,  Cliente **normIni, Cliente **normFin) {
    while (fila != NULL) {
        Cliente *siguiente = fila->sig;
        fila->sig = NULL;
        if (fila->tipo == 1) {
            if (*prefIni == NULL) *prefIni = *prefFin = fila;
            else { (*prefFin)->sig = fila; *prefFin = fila; }
        } else {
            if (*normIni == NULL) *normIni = *normFin = fila;
            else { (*normFin)->sig = fila; *normFin = fila; }
        }
        fila = siguiente;
    }
}

int main() {
    Cliente *inicio = NULL, *fin = NULL;
    int opcion, tipo;
    char nombre[30];

    do {
        printf("\n BANCO \n");
        printf("1. Agregar cliente\n");
        printf("2. Atender cliente\n");
        printf("3. Mostrar fila\n");
        printf("4. Dividir fila (Pref/Norm)\n");
        printf("5. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);
        getchar();

        switch (opcion) {
            case 1:
                printf("Nombre del cliente: ");
                fgets(nombre, sizeof(nombre), stdin);
                nombre[strcspn(nombre, "\n")] = 0;
                printf("Tipo (0 = Normal, 1 = Preferente): ");
                scanf("%d", &tipo);
                insertar(&inicio, &fin, nombre, tipo);
                break;
            case 2:
                atender(&inicio, &fin);
                break;
            case 3:
                mostrar(inicio);
                break;
            case 4: {
                Cliente *prefIni=NULL, *prefFin=NULL;
                Cliente *normIni=NULL, *normFin=NULL;
                dividirFila(inicio, &prefIni, &prefFin, &normIni, &normFin);
                printf("\nFila de preferentes:\n");
                mostrar(prefIni);
                printf("\nFila de normales:\n");
                mostrar(normIni);
                inicio = fin = NULL;
                break;
            }
            case 5:
                printf("Saliendo...\n");
                break;
            default:
                printf("Opcion invalida.\n");
        }
    } while (opcion != 5);

    return 0;
}
