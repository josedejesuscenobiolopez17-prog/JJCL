//UPT Programacion Estructurada Jose de Jesus Cenobio Lopez Arturo Negrete Medellin
//Desplegar y liberar 

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

string limpiarLinea(string linea) {
    // Quitar '\r' (Windows CRLF)
    if (!linea.empty() && linea.back() == '\r') {
        linea.pop_back();
    }
    // Quitar UTF-8 BOM si el archivo se guardo como UTF-8 con BOM
    if (linea.size() >= 3 &&
        static_cast<unsigned char>(linea[0]) == 0xEF &&
        static_cast<unsigned char>(linea[1]) == 0xBB &&
        static_cast<unsigned char>(linea[2]) == 0xBF) {
        linea.erase(0, 3);
    }
    return linea;
}

bool esSeparadorAsteriscos(const string& linea) {
    // Considera separador si contiene 5 o mas '*' seguidos
    return linea.find("*****") != string::npos;
}

vector<string> cargarMonitos(const string& nombreArchivo) {
    ifstream archivo(nombreArchivo);
    vector<string> monitos;
    string linea;
    string bloque;

    if (!archivo.is_open()) {
        return monitos;
    }

    while (getline(archivo, linea)) {
        linea = limpiarLinea(linea);

        if (esSeparadorAsteriscos(linea)) {
            if (!bloque.empty()) {
                monitos.push_back(bloque);
                bloque.clear();
            }
        }
        else {
            bloque += linea + "\n";
        }
    }

    if (!bloque.empty()) {
        monitos.push_back(bloque);
    }

    return monitos;
}

void desplegarEstado(const vector<string>& monitos, int errores, const string& oculta,
    const char* letrasUsadas, int numUsadas) {
    int indice = errores;
    if (indice >= static_cast<int>(monitos.size())) {
        indice = static_cast<int>(monitos.size()) - 1;
    }
    if (indice < 0) {
        indice = 0;
    }

    cout << "\n----------------------------------------\n";
    cout << "Errores: " << errores << endl;

    if (!monitos.empty()) {
        cout << monitos[indice];
    }
    else {
        cout << "[Sin dibujo disponible]\n";
    }

    cout << "Palabra: ";
    for (char c : oculta) {
        cout << c << ' ';
    }
    cout << endl;

    cout << "Letras usadas: ";
    for (int i = 0; i < numUsadas; ++i) {
        cout << letrasUsadas[i] << (i + 1 < numUsadas ? ", " : "");
    }
    cout << "\n----------------------------------------\n";
}

void liberarMemoria(char*& arreglo) {
    delete[] arreglo;
    arreglo = nullptr;
    cout << "Memoria dinamica liberada correctamente.\n";
}

int main() {
    cout << "=== DESPLIEGUE CON DESPLEGAR Y LIBERAR ===" << endl;

    vector<string> monitos = cargarMonitos("ahorcado.txt");
    if (monitos.empty()) {
        cout << "No se pudo cargar ahorcado.txt. Verifica que este en la carpeta del proyecto.\n";
        system("pause");
        return 1;
    }

    // Si hay 7 dibujos (0 a 6 errores), maxErrores sera 6
    int maxErrores = static_cast<int>(monitos.size()) - 1;
    if (maxErrores < 1) {
        maxErrores = 6;
    }

    string secreta;
    cout << "Ingresa una palabra secreta: ";
    cin >> secreta;

    string oculta(secreta.length(), '_');
    const int maxLetras = 26;
    char* letrasUsadas = new char[maxLetras];
    int numUsadas = 0;
    int errores = 0;

    while (errores < maxErrores && oculta != secreta) {
        desplegarEstado(monitos, errores, oculta, letrasUsadas, numUsadas);

        char intento;
        cout << "Ingresa una letra: ";
        cin >> intento;

        if (numUsadas < maxLetras) {
            letrasUsadas[numUsadas++] = intento;
        }

        bool encontrada = false;
        for (size_t i = 0; i < secreta.length(); ++i) {
            if (secreta[i] == intento) {
                oculta[i] = intento;
                encontrada = true;
            }
        }

        if (!encontrada) {
            ++errores;
        }
    }

    desplegarEstado(monitos, errores, oculta, letrasUsadas, numUsadas);
    if (oculta == secreta) {
        cout << "Felicidades! Completaste la palabra: " << secreta << endl;
    }
    else {
        cout << "Juego terminado. La palabra era: " << secreta << endl;
    }

    liberarMemoria(letrasUsadas);

    system("pause");
    return 0;
}