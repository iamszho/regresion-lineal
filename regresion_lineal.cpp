#include <iostream>
#include <vector>
#include <iomanip>
#include <stdexcept>
#include <libpq-fe.h>

using namespace std;

const string CONN_STR = "postgresql://neondb_owner:npg_7axSIVwvTz4o@ep-little-sun-apvcqrck-pooler.c-7.us-east-1.aws.neon.tech/neondb?sslmode=require&channel_binding=require";

using Punto = pair<double, double>;
using Datos = vector<Punto>;

struct Recta {
    double a, b;
    double evaluar(double x) const { return a + b * x; }
};

void inicializarDB(PGconn* conn) {
    const char* sql = "CREATE TABLE IF NOT EXISTS registros (x DOUBLE PRECISION, y DOUBLE PRECISION);";
    PGresult* res = PQexec(conn, sql);
    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        string msg = PQerrorMessage(conn);
        PQclear(res);
        throw runtime_error("Error al crear tabla: " + msg);
    }
    PQclear(res);
}

Datos leerRegistros(PGconn* conn) {
    Datos datos;
    PGresult* res = PQexec(conn, "SELECT x, y FROM registros;");

    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        string msg = PQerrorMessage(conn);
        PQclear(res);
        throw runtime_error("Error al leer registros: " + msg);
    }

    int n = PQntuples(res);
    for (int i = 0; i < n; i++)
        datos.push_back({stod(PQgetvalue(res, i, 0)), stod(PQgetvalue(res, i, 1))});

    PQclear(res);
    return datos;
}

Recta calcularRecta(const Datos& datos) {
    int n = datos.size();
    double sumaX = 0, sumaY = 0, sumaXY = 0, sumaX2 = 0;

    for (auto& [x, y] : datos) {
        sumaX  += x;
        sumaY  += y;
        sumaXY += x * y;
        sumaX2 += x * x;
    }

    double mediaX = sumaX / n;
    double mediaY = sumaY / n;

    double b = (sumaXY - n * mediaX * mediaY) / (sumaX2 - n * mediaX * mediaX);
    double a = mediaY - b * mediaX;

    return {a, b};
}

void agregarRegistro(PGconn* conn) {
    double x, y;
    cout << "Ingresa el valor de X: "; cin >> x;
    cout << "Ingresa el valor de Y: "; cin >> y;

    string sx = to_string(x);
    string sy = to_string(y);
    const char* params[2] = {sx.c_str(), sy.c_str()};

    PGresult* res = PQexecParams(conn,
        "INSERT INTO registros (x, y) VALUES ($1, $2);",
        2, nullptr, params, nullptr, nullptr, 0);

    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        string msg = PQerrorMessage(conn);
        PQclear(res);
        throw runtime_error("Error al insertar registro: " + msg);
    }
    PQclear(res);
    cout << "Registro (" << x << ", " << y << ") guardado." << endl;
}

void calcularProyeccion(PGconn* conn) {
    Datos datos = leerRegistros(conn);

    if (datos.size() < 2) {
        cout << "Se necesitan al menos 2 registros para calcular la regresion." << endl;
        return;
    }

    int n = datos.size();
    double sumaX = 0, sumaY = 0, sumaXY = 0, sumaX2 = 0;

    cout << fixed << setprecision(4);

    // --- Tabla de datos ---
    cout << "\n=== DATOS ===\n";
    cout << setw(6)  << "i"
         << setw(12) << "X"
         << setw(12) << "Y"
         << setw(12) << "X*Y"
         << setw(12) << "X^2" << "\n";
    cout << string(54, '-') << "\n";

    for (int i = 0; i < n; i++) {
        auto [x, y] = datos[i];
        double xy = x * y, x2 = x * x;
        sumaX  += x;
        sumaY  += y;
        sumaXY += xy;
        sumaX2 += x2;
        cout << setw(6)  << (i + 1)
             << setw(12) << x
             << setw(12) << y
             << setw(12) << xy
             << setw(12) << x2 << "\n";
    }

    cout << string(54, '-') << "\n";
    cout << setw(6)  << "Suma"
         << setw(12) << sumaX
         << setw(12) << sumaY
         << setw(12) << sumaXY
         << setw(12) << sumaX2 << "\n";

    // --- Medias ---
    double mediaX = sumaX / n;
    double mediaY = sumaY / n;

    cout << "\n=== MEDIAS ===\n";
    cout << "  n    = " << n << "\n";
    cout << "  X    = " << sumaX << " / " << n << " = " << mediaX << "\n";
    cout << "  Y    = " << sumaY << " / " << n << " = " << mediaY << "\n";

    // --- Pendiente b ---
    double numB   = sumaXY - n * mediaX * mediaY;
    double denB   = sumaX2 - n * mediaX * mediaX;
    double b      = numB / denB;

    cout << "\n=== PENDIENTE (b) ===\n";
    cout << "  b = (SXY - n*X*Y) / (SX2 - n*X^2)\n";
    cout << "  b = (" << sumaXY << " - " << n << "*" << mediaX << "*" << mediaY << ") / "
         << "(" << sumaX2 << " - " << n << "*" << mediaX << "^2)\n";
    cout << "  b = " << numB << " / " << denB << "\n";
    cout << "  b = " << b << "\n";

    // --- Ordenada a ---
    double a = mediaY - b * mediaX;

    cout << "\n=== ORDENADA (a) ===\n";
    cout << "  a = Y - b*X\n";
    cout << "  a = " << mediaY << " - " << b << "*" << mediaX << "\n";
    cout << "  a = " << a << "\n";

    // --- Ecuacion final ---
    cout << "\n=== ECUACION DE LA RECTA ===\n";
    cout << "  Y = " << a << " + " << b << " * X\n";

    // --- Proyeccion ---
    double x;
    cout << "\nIngresa el valor de X para proyectar Y: "; cin >> x;
    double yProyectada = a + b * x;
    cout << "\n=== PROYECCION ===\n";
    cout << "  Y = " << a << " + " << b << " * " << x << "\n";
    cout << "  Y = " << yProyectada << "\n";
}

void verRegistros(PGconn* conn) {
    Datos datos = leerRegistros(conn);

    if (datos.empty()) {
        cout << "No hay registros almacenados." << endl;
        return;
    }

    cout << fixed << setprecision(4);
    cout << "\n" << setw(12) << "X" << setw(12) << "Y" << "\n";
    cout << string(24, '-') << "\n";
    for (auto& [x, y] : datos)
        cout << setw(12) << x << setw(12) << y << "\n";
    cout << "Total: " << datos.size() << " registros\n";
}

void limpiarTerminal() {
    cout << "\033[2J\033[H";
}

void pausar() {
    cin.ignore();
    cout << "\nPresiona Enter para continuar...";
    cin.get();
}

int main() {
    cout << "Conectando a la base de datos..." << flush;

    PGconn* conn = PQconnectdb(CONN_STR.c_str());

    if (PQstatus(conn) != CONNECTION_OK) {
        string msg = PQerrorMessage(conn);
        PQfinish(conn);
        cerr << "\nError: No se pudo conectar a la base de datos: " << msg << endl;
        return 1;
    }

    inicializarDB(conn);
    cout << " OK" << endl;

    int opcion;
    do {
        limpiarTerminal();
        cout << "=== Regresion Lineal ===" << endl;
        cout << "1. Agregar registro (x, y)" << endl;
        cout << "2. Calcular proyeccion de Y dado X" << endl;
        cout << "3. Ver registros almacenados" << endl;
        cout << "0. Salir" << endl;
        cout << "Opcion: ";
        cin >> opcion;
        limpiarTerminal();

        try {
            switch (opcion) {
                case 1: agregarRegistro(conn);    pausar(); break;
                case 2: calcularProyeccion(conn); pausar(); break;
                case 3: verRegistros(conn);       pausar(); break;
                case 0: cout << "Saliendo..." << endl; break;
                default: throw invalid_argument("Opcion no valida: " + to_string(opcion));
            }
        } catch (const invalid_argument& e) {
            cerr << "Error: " << e.what() << endl;
            pausar();
        }
    } while (opcion != 0);

    PQfinish(conn);
    return 0;
}
