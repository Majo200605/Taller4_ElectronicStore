#include <stdio.h>
#include <string.h>
#include "funciones.h"

int main() {
    // Matriz que guarda la cantidad de cada recurso necesario por producto
    // Recursos[i][j] representa cuántas unidades del recurso j necesita el producto i
    int Recursos[MaximoProducto][MaximoComponente] = {0};

    // Arreglo que guarda la cantidad disponible de cada recurso en stock
    int Cantidad_Recursos[MaximoComponente] = {0};
    
    // Variables de control
    int opc = 0, countproductos = 0, seguir = 1, countrecursos = 3; // Número actual de recursos registrados (inicia con 3)

    // Arreglo que guarda los nombres de los productos
    char productos[MaximoProducto][30] = { "", "", "", "", "" };
    
    // Arreglo que guarda los nombres de los recursos (el primero es "Tiempo")
    char NRecursos[MaximoComponente][30] = {"Tiempo", "Ruedas", "BloquePlano"};

    // Bucle: se repite mientras seguir == 1
    while (seguir == 1) {
        menu();
        opc = valopc(); // Lee y valida la opción ingresada por el usuario
        switch (opc) {
            case 1:
                // Opción 1: Crear un nuevo producto
                if (countproductos < MaximoProducto) {
                    Crearproducto(Recursos, NRecursos, productos, countproductos, countrecursos);
                    countproductos++;
                } else {
                    printf("Maximo numero de productos alcanzado.\n");
                }
                break;

            case 2:
                // Opción 2: Mostrar todos los productos y sus recursos necesarios
                for (int i = 0; i < countproductos; i++) {
                    printf("Producto #%d: %s\n", i + 1, productos[i]);
                    printf("Componentes necesarios:\n");
                    printf("Recurso\tCantidad\n");
                    for (int j = 0; j < countrecursos; j++) {
                        printf("%s\t%i\n", NRecursos[j], Recursos[i][j]);
                    }
                }
                break;

            case 3: {
                // Opción 3: Submenu para añadir/editar/eliminar productos o recursos
                submenu(); // Muestra el submenu
                int subopc = valopc(); // Lee y valida la opción del submenu
                switch (subopc) {
                    case 1:
                        // Añadir un nuevo recurso
                        AgregarRecurso(NRecursos, Cantidad_Recursos, &countrecursos);
                        break;
                    case 2:
                        // Editar un producto existente
                        EditarProducto(productos, Recursos, NRecursos, countproductos, countrecursos);
                        break;
                    case 3:
                        // Eliminar un producto
                        EliminarProducto(productos, Recursos, &countproductos);
                        break;
                    case 4:
                        // Regresar al menú principal
                        break;
                    default:
                        printf("Opcion del submenu no valida.\n");
                        break;
                }
                break;
            }

            case 4:
                // Opción 4: Mostrar recursos disponibles (excepto "Tiempo")
                printf("Recurso\tCantidad\n");
                for (int i = 1; i < countrecursos; i++) {
                    printf("%s\t%i\n", NRecursos[i], Cantidad_Recursos[i]);
                }
                break;

            case 5:
                // Opción 5: Reabastecer recursos (excepto "Tiempo")
                for (int i = 1; i < countrecursos; i++) {
                    int anadir = -1;
                    do {
                        printf("Cantidad de %s a anadir: ", NRecursos[i]);
                        if (scanf("%i", &anadir) != 1 || anadir < 0) {
                            printf("Entrada invalida, debe ser numero positivo.\n");
                            while (getchar() != '\n');
                        }
                    } while (anadir < 0);
                    Cantidad_Recursos[i] += anadir;
                }
                break;

            case 6: 
                // Opción 6: Intentar producir un producto
                ProduccionProducto(productos, Recursos, NRecursos, Cantidad_Recursos, countproductos, countrecursos);
                break;
            case 7:
                // Opción 7: Salir del programa
                seguir = 0;
                break;

            default:
                // Opción invalida
                printf("Opcion no valida.\n");
                break;
        }
    }
    return 0;
}