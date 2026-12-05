#pragma once
#include <stdio.h>

// Cadena usada para dar sangría a los mensajes en consola
static const char* sangria = "\t\t";

// Función que muestra el menú de la calculadora
inline void elMenu() {
    printf("\n%s=== CALCULADORA BASICA ===\n", sangria);
    printf("%s1. Suma\n", sangria);
    printf("%s2. Resta\n", sangria);
    printf("%s3. Multiplicacion\n", sangria);
    printf("%s4. Division real\n", sangria);
    printf("%s5. Division entera\n", sangria);
    printf("%s6. Residuo\n", sangria);
    printf("%s7. Salir\n", sangria);
    printf("%s--------------------------\n", sangria);
}
