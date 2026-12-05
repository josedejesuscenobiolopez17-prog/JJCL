#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>

void clrscr() {
	system("cls");
}

void setTerminalLanguage() {
	setlocale(LC_ALL, "es_ES.UTF-8");
}

long fSize(const char* archivo) {
	FILE* fp;
	fopen_s(&fp, archivo, "rb");
	if (fp == NULL) {
		return -1;
	}

	if (fseek(fp, 0, SEEK_END) != 0) {
		fclose(fp);
		return -1;
	}

	long fsize = ftell(fp);
	fclose(fp);

	return fsize;

}

long fLineas(const char* nombre_archivo) {
	FILE* fp;
	fopen_s(&fp, nombre_archivo, "r");
	if (fp == NULL) {
		return -1;
	}
	long lineas = 0;
	int ch;
	int ultimo_caracter = '\0';

	while ((ch = fgetc(fp)) != EOF) {
		if (ch == '\n') {
			lineas++;
		}
		ultimo_caracter = ch;
	}

	if(ultimo_caracter != '\0' && ultimo_caracter != '\n') {
		lineas++;
	}

	fclose(fp);
	return lineas;
}