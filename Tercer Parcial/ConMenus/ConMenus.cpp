//UPT Programacion Estructurada Jose de Jesus Cenobio Lopez Arturo Negrete Medellin
//El codigo crea un menu para recopilar datos 

// UPT Programacion Estructurada Jose de Jesus Cenobio Lopez Arturo Negrete Medellin
// El codigo crea un menu para recopilar datos y realizar operaciones basicas

#include <stdio.h>
#include "conMenus.h"

void capturaValores(int* a, int* b) {
    printf("%sIngrese el primer valor: ", sangria);
    scanf_s("%d", a);
    printf("%sIngrese el segundo valor: ", sangria);
    scanf_s("%d", b);
}

int Suma(int a, int b);
int Resta(int a, int b);
int Multiplicacion(int a, int b);
float Division(int a, int b);
int DivisionEntera(int a, int b);
int Residuo(int a, int b);

int main() {
    int valor1 = 0, valor2 = 0;
    int opcion = 0;

    do {
        elMenu();
        printf("%sIngrese una opcion: ", sangria);
        scanf_s("%d", &opcion);

        if (opcion >= 1 && opcion <= 6) {
            capturaValores(&valor1, &valor2);

            switch (opcion) {
            case 1:
                printf("%sEl resultado de la suma es: %d\n", sangria, Suma(valor1, valor2));
                break;
            case 2:
                printf("%sEl resultado de la resta es: %d\n", sangria, Resta(valor1, valor2));
                break;
            case 3:
                printf("%sEl resultado de la multiplicacion es: %d\n", sangria, Multiplicacion(valor1, valor2));
                break;
            case 4:
                if (valor2 != 0) {
                    printf("%sEl resultado de la division real es: %.2f\n", sangria, Division(valor1, valor2));
                }
                else {
                    Division(valor1, valor2);
                }
                break;
            case 5:
                if (valor2 != 0) {
                    printf("%sEl resultado de la division entera es: %d\n", sangria, DivisionEntera(valor1, valor2));
                }
                else {
                    DivisionEntera(valor1, valor2);
                }
                break;
            case 6:
                if (valor2 != 0) {
                    printf("%sEl resultado del residuo es: %d\n", sangria, Residuo(valor1, valor2));
                }
                else {
                    Residuo(valor1, valor2);
                }
                break;
            }
        }
        else if (opcion == 7) {
            printf("%sSaliendo del programa...\n", sangria);
        }
        else {
            printf("%sOpcion no valida. Intente de nuevo.\n", sangria);
        }

    } while (opcion != 7);

    return 0;
}

int Suma(int a, int b) {
    return a + b;
}

int Resta(int a, int b) {
    return a - b;
}

int Multiplicacion(int a, int b) {
    return a * b;
}

float Division(int a, int b) {
    if (b == 0) {
        printf("%sError: Division entre cero no permitida.\n", sangria);
        return 0.0f;
    }
    return (float)a / (float)b;
}

int DivisionEntera(int a, int b) {
    if (b == 0) {
        printf("%sError: Division entre cero no permitida.\n", sangria);
        return 0;
    }
    return a / b;
}

int Residuo(int a, int b) {
    if (b == 0) {
        printf("%sError: Division entre cero no permitida.\n", sangria);
        return 0;
    }
    return a % b;
} 