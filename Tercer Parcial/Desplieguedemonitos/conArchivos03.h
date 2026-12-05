#pragma once

#include <cstdio>
#include <cstdlib>
#include <cstring>

#define MAX_MONITOS 10
#define MAX_LINEAS_MONITO 12

typedef struct {
	char* arreglo[MAX_LINEAS_MONITO];
	int elementos;
} Monito;

int lectura(Monito* lista[], int* cntdr);