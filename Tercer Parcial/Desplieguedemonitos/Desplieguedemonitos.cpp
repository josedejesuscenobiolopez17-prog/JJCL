//UPT Programacion Estructurada Jose de Jesus Cenobio Lopez Arturo Negrete Medellin 
//El codigo despliega los monitos del ahorcado pero sin el resto del juego solo los despliega 

#include "conArchivos03.h"

static bool esSeparador(const char* linea) {
	return strstr(linea, "*********") != nullptr;
} 

static Monito* crearMonito(Monito* lista[], int* cntdr) {
	if (*cntdr >= MAX_MONITOS) {
		return nullptr;
	}
	Monito* nuevo = (Monito*)malloc(sizeof(Monito));
	if (nuevo == nullptr) {
		return nullptr;
	}
	nuevo->elementos = 0;
	lista[*cntdr] = nuevo;
	*cntdr = *cntdr + 1;
	return nuevo;
}

int main() {
	Monito* lista[MAX_MONITOS] = { nullptr };
	int cuenta = 0;

	int estado = lectura(lista, &cuenta);
	if (estado != 0) {
		return estado;
	}

	printf("%d Monitos han sido cargados desde el archivo \n", cuenta);
	printf("Presiona Enter para ir mostrando cada monito...\n");
	getchar();

	for (int i = 0; i < cuenta; i++) {
		printf("\n--- Monito %d ---\n\n", i + 1);
		for (int j = 0; j < lista[i]->elementos; j++) {
			printf("%s", lista[i]->arreglo[j]);
		}
		printf("\n------------------------\n");

		if (i < cuenta - 1) {
			getchar();
		}
	}

	for (int i = 0; i < cuenta; i++) {
		if (lista[i] != nullptr) {
			for (int j = 0; j < lista[i]->elementos; j++) {
				free(lista[i]->arreglo[j]);
			}
			free(lista[i]);
		}
	}

	return 0;
}

int lectura(Monito* lista[], int* cntdr) {
	FILE* archivo = nullptr;
	char* apunte = nullptr;
	char linea[100];
	Monito* aptMonito = nullptr;

	errno_t result = fopen_s(&archivo, "C:\\Users\\DELL\\source\\repos\\JJCL\\Desplieguedemonitos\\ahorcado.txt", "r");
	if (result != 0 || archivo == nullptr) {
		printf("Error: No se puede abrir el archivo. Verificar que exista\n");
		return 1;
	}

	aptMonito = crearMonito(lista, cntdr);
	if (aptMonito == nullptr) {
		printf("Error: No se pudo asignar memoria para el Monito\n");
		fclose(archivo);
		return 2;
	}

	while (fgets(linea, sizeof(linea), archivo) != nullptr) {
		if (esSeparador(linea)) {
			if (aptMonito->elementos > 0) {
				aptMonito = crearMonito(lista, cntdr);
				if (aptMonito == nullptr) {
					printf("Advertencia: Se ha alcanzado el limite de Monitos en la lista\n");
					break;
				}
			}
			continue;
		}

		apunte = (char*)malloc(strlen(linea) + 1);
		if (apunte == nullptr) {
			printf("Error: No se pudo asignar memoria para la linea \n");
			fclose(archivo);
			return 2;
		}
		strcpy_s(apunte, strlen(linea) + 1, linea);

		if (aptMonito->elementos < MAX_LINEAS_MONITO) {
			aptMonito->arreglo[aptMonito->elementos] = apunte;
			aptMonito->elementos++;
		}
		else {
			printf("Advertencia: Se ha alcanzado el limite de elementos en el Monito\n");
			free(apunte);
		}
	}

	if (*cntdr > 0 && lista[*cntdr - 1] != nullptr && lista[*cntdr - 1]->elementos == 0) {
		free(lista[*cntdr - 1]);
		lista[*cntdr - 1] = nullptr;
		*cntdr = *cntdr - 1;
	}

	printf("\n---- La lista se ha cargado ----\n");
	fclose(archivo);
	return 0;
}