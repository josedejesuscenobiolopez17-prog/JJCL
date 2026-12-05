//UPT Programacion Estructurada Jose de Jesus Cenobio Lopez Arturo Negrte Medellin
//Despliega los monitos y realiza una lectura 

#include <iostream>
#include <string>

using namespace std;

void desplegarPalabra(const string& oculta) {
    cout << "Palabra: ";
    for (char c : oculta) {
        cout << c << ' ';
    }
    cout << endl;
}

int main() {
    string palabraSecreta;
    cout << "=== DESPLIEGUE CON LECTURA ===" << endl;
    cout << "Ingresa la palabra secreta: ";
    cin >> palabraSecreta;

    string palabraOculta(palabraSecreta.length(), '_');
    char letra;
    int intentos =7;

    while (intentos > 0 && palabraOculta != palabraSecreta) {
        cout << "\nIntentos restantes: " << intentos << endl;
        desplegarPalabra(palabraOculta);

        cout << "Ingresa una letra: ";
        cin >> letra;

        bool acierto = false;
        for (size_t i = 0; i < palabraSecreta.length(); ++i) {
            if (palabraSecreta[i] == letra) {
                palabraOculta[i] = letra;
                acierto = true;
            }
        }

        if (acierto) {
            cout << "Bien hecho, la letra '" << letra << "' esta en la palabra." << endl;
        }
        else {
            cout << "La letra '" << letra << "' no esta en la palabra." << endl;
            --intentos;
        }
    }

    cout << "\nResultado final:\n";
    desplegarPalabra(palabraOculta);
    if (palabraOculta == palabraSecreta) {
        cout << "Ganaste! Adivinaste la palabra." << endl;
    }
    else {
        cout << "Se acabaron los intentos. La palabra era: " << palabraSecreta << endl;
    }

    system("pause");
    return 0;
}
