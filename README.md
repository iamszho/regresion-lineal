# Regresión Lineal Simple

Aplicación de consola en C++ que calcula regresión lineal simple con persistencia en PostgreSQL (Neon.tech).

Permite agregar pares `(x, y)`, calcular la recta de mínimos cuadrados paso a paso y proyectar valores de `Y` dado un `X`.

---

## Requisitos

- g++ con soporte C++17
- libpq (cliente PostgreSQL)

```bash
sudo dnf install libpq-devel   # Fedora / RHEL
sudo apt install libpq-dev     # Ubuntu / Debian
```

---

## Compilar

```bash
g++ regresion_lineal.cpp -o regresion_lineal -lpq
```

---

## Ejecutar

```bash
./regresion_lineal
```

Al iniciar muestra `Conectando a la base de datos... OK` y luego el menú:

```
=== Regresion Lineal ===
1. Agregar registro (x, y)
2. Calcular proyeccion de Y dado X
3. Ver registros almacenados
0. Salir
```

---

## Opciones

| Opción | Descripción                                                                                                             |
| ------ | ----------------------------------------------------------------------------------------------------------------------- |
| 1      | Pide un par `(x, y)` e inserta en la base de datos                                                                      |
| 2      | Muestra el cálculo completo paso a paso (tabla, sumas, medias, `b`, `a`, ecuación) y proyecta `Y` para un `X` ingresado |
| 3      | Lista todos los registros almacenados                                                                                   |
| 0      | Sale del programa                                                                                                       |

Después de cada operación se muestra `Presiona Enter para continuar...` antes de volver al menú.

---

## Docker (Windows / Mac / Linux)

La opción más simple: no requiere instalar g++ ni libpq, solo Docker.

**Construir la imagen:**
```bash
docker build -t regresion-lineal .
```

**Ejecutar:**
```bash
docker run -it regresion-lineal
```

> `-it` es obligatorio: `-i` mantiene stdin abierto, `-t` asigna un terminal. Sin estas flags el programa no recibe input.

---

## Probar rápido (sin interacción)

Insertar un registro y salir:
```bash
printf "1\n5\n15\n0\n" | ./regresion_lineal
```

Ver registros y salir:
```bash
printf "3\n0\n" | ./regresion_lineal
```

Calcular proyección con X=25 y salir:
```bash
printf "2\n25\n0\n" | ./regresion_lineal
```

---

## Base de datos

Usa PostgreSQL en [Neon.tech](https://neon.tech). La cadena de conexión está en `regresion_lineal.cpp`:

```cpp
const string CONN_STR = "postgresql://...";
```

La tabla se crea automáticamente al primer inicio:

```sql
CREATE TABLE IF NOT EXISTS registros (x DOUBLE PRECISION, y DOUBLE PRECISION);
```
