//UPT Programacion Estructurada Jose de Jesus Cenobio Lopez Arturo Negrete Medellin 
//El coidgo plantea un diccionario con 1500 palabras distintas y aleatorias

#include "conPalabras.h"

int main() {
    clrscr();
    setTerminalLanguage();
    srand((unsigned int)time(NULL));

    const char* ruta = "C:\\Users\\DELL\\source\\repos\\JJCL\\Diccionario\\diccionario.txt"; 
    long max = fLineas(ruta);

    if (max <= 0) {
        printf("No se pudieron leer lineas del archivo o esta vacio.\n");
        return 1;
    }

    int limite = rand() % max; 
    char linea[50];
    int byte;

    printf("El numero de lineas del archivo es: %ld\n", max);

    FILE* archivo = NULL;
    errno_t result = fopen_s(&archivo, ruta, "r");
    if (result != 0 || archivo == NULL) {
        printf("Error al abrir el archivo.\n");
        return 1;
    }

    int apunte = 0;
    while (fgets(linea, sizeof(linea), archivo) != NULL) {
        if (apunte == limite) {
            printf("La palabra leida es: %s\n", linea);
            printf(" : ");
            for (byte = 0; linea[byte] != '\0'; byte++) {
                printf("%d,", (unsigned char)linea[byte]);
            }
            printf("\n");
            break; 
        }
        apunte++;
    }

    fclose(archivo);
    return 0;
}