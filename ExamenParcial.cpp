#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cctype>
#include <algorithm>

using namespace std;

// Lee 60 valores desde el archivo (separados por comas, espacios o saltos de línea)
vector<int> leerFrecuencias(const string& nombreArchivo) {
    ifstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        throw runtime_error("No se pudo abrir el archivo");
    }

    string contenido;
    string linea;
    while (getline(archivo, linea)) {
        contenido += linea + " ";
    }

    // Reemplazar comas y saltos de línea por espacios
    for (char& c : contenido) {
        if (c == ',' || c == '\n') c = ' ';
    }

    vector<int> frecuencias;
    istringstream iss(contenido);
    int valor;
    while (iss >> valor) {
        frecuencias.push_back(valor);
    }

    if (frecuencias.size() != 60) {
        throw runtime_error("El archivo debe contener exactamente 60 valores. Encontrados: " + to_string(frecuencias.size()));
    }
    return frecuencias;
}

// Detecta taquicardia sostenida (mas de 5 consecutivos >100)
// Devuelve true si la hay, y los minutos de inicio y fin (1-indexados) por referencia
bool detectarTaquicardia(const vector<int>& fc, int& minInicio, int& minFin) {
    int mejorInicio = -1, mejorFin = -1;
    int i = 0;
    while (i < (int)fc.size()) {
        if (fc[i] > 100) {
            int j = i;
            while (j < (int)fc.size() && fc[j] > 100) ++j;
            int largo = j - i;
            if (largo > 5) { // mas de 5 = al menos 6
                if (mejorInicio == -1) { // guardar el primer bloque encontrado
                    mejorInicio = i;
                    mejorFin = j - 1;
                }
            }
            i = j;
        } else {
            ++i;
        }
    }
    if (mejorInicio != -1) {
        minInicio = mejorInicio + 1;
        minFin = mejorFin + 1;
        return true;
    }
    return false;
}

// Detecta fatiga por esfuerzo: promedio ultimos 10 min > 20% del promedio primeros 10 min
// Devuelve true si se cumple, y los promedios por referencia
bool detectarFatiga(const vector<int>& fc, double& promPrimeros, double& promUltimos) {
    double sumaPrimeros = 0, sumaUltimos = 0;
    for (int i = 0; i < 10; ++i) sumaPrimeros += fc[i];
    for (int i = fc.size() - 10; i < (int)fc.size(); ++i) sumaUltimos += fc[i];
    promPrimeros = sumaPrimeros / 10.0;
    promUltimos = sumaUltimos / 10.0;
    return (promUltimos > promPrimeros * 1.20);
}

int main() {
    string archivo;
    char opcion;

    do {
        cout << "\nIngrese el nombre del archivo con las FC (ej: hulk.txt): ";
        getline(cin, archivo);

        try {
            vector<int> fc = leerFrecuencias(archivo);

            cout << "\n[INFO] Analizando " << archivo << " ...\n\n";

            // Taquicardia sostenida
            int minInicio, minFin;
            bool taqui = detectarTaquicardia(fc, minInicio, minFin);
            if (taqui) {
                cout << "[TAQUICARDIA] Sostenida: desde el minuto " << minInicio << " hasta el minuto " << minFin << ".\n";
            } else {
                cout << "[TAQUICARDIA] No se detecto.\n";
            }

            // Fatiga por esfuerzo
            double promPrim, promUlt;
            bool fatiga = detectarFatiga(fc, promPrim, promUlt);
            if (fatiga) {
                cout << "[FATIGA] Por esfuerzo:\n";
                printf("   Promedio primeros 10 min: %.2f bpm\n", promPrim);
                printf("   Promedio ultimos 10 min : %.2f bpm\n", promUlt);
                printf("   Incremento >20%% (%.1f%%)\n", (promUlt/promPrim - 1)*100);
            } else {
                cout << "[FATIGA] No se detecto.\n";
                printf("   Promedio primeros 10 min: %.2f bpm\n", promPrim);
                printf("   Promedio ultimos 10 min : %.2f bpm\n", promUlt);
            }

            if (!taqui && !fatiga) {
                cout << "\n[RESULTADO] Paciente sin complicaciones cardiacas.\n";
            }

        } catch (const exception& e) {
            cerr << "\n[ERROR] " << e.what() << "\n";
        }

        cout << "\n¿Evaluar otro paciente? (s/n): ";
        cin >> opcion;
        cin.ignore(); // limpiar el buffer
    } while (opcion == 's' || opcion == 'S');

    cout << "\nPrograma finalizado.\n";
    return 0;
}
