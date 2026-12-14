
# Algoritmo SRTF (Shortest Remaining Time First)

## Datos del estudiante

- Nombre: Ian Alexander Aguas Collaguazo
- Asignatura: Sistemas Operativos
- Institucion: Escuela Politecnica Nacional
- Docente: Jose Naranjo

## Descripcion

SRTF es un algoritmo de planificacion de CPU apropiativo
que selecciona el proceso con menor tiempo de ejecucion
restante.

Si llega un proceso con menor tiempo restante, el proceso
actual puede ser interrumpido.

## Archivos del repositorio

- srtf.c: Codigo fuente en lenguaje C.
- .gitignore: Exclusion de archivos binarios.
- README.md: Documentacion y pruebas del programa.

## Compilacion

gcc -Wall -Wextra srtf.c -o srtf

## Ejecucion

./srtf

## Convenciones

- Se admiten entre 1 y 10 procesos.
- Se selecciona el menor tiempo restante.
- En caso de empate, se prioriza el orden de llegada.
- Si persiste el empate, se utiliza el orden de entrada.
- El cambio de contexto tiene una duracion de cero.
- Si no existen procesos disponibles, la CPU permanece ociosa.

## Prueba 1: Ejemplo modelo

### Entrada

| Proceso | Llegada | Rafaga |
|---|---:|---:|
| P1 | 0 | 7 |
| P2 | 2 | 4 |
| P3 | 4 | 1 |
| P4 | 5 | 4 |

### Diagrama de Gantt

P1[0-2] P2[2-4] P3[4-5] P2[5-7] P4[7-11] P1[11-16]

### Resultados

| Proceso | TF | TR | TE | TResp |
|---|---:|---:|---:|---:|
| P1 | 16 | 16 | 9 | 0 |
| P2 | 7 | 5 | 1 | 0 |
| P3 | 5 | 1 | 0 | 0 |
| P4 | 11 | 6 | 2 | 2 |
| Promedio | - | 7.00 | 3.00 | 0.50 |

Nota: El tiempo de respuesta de P2 es 0, debido a que
comienza su ejecucion en el instante de llegada.

## Prueba 2: Ejemplo propio

### Entrada

| Proceso | Llegada | Rafaga |
|---|---:|---:|
| P1 | 0 | 8 |
| P2 | 1 | 4 |
| P3 | 2 | 2 |
| P4 | 4 | 1 |
| P5 | 6 | 3 |

### Diagrama de Gantt

P1[0-1] P2[1-2] P3[2-4] P4[4-5] P2[5-8] P5[8-11] P1[11-18]

### Resultados

| Proceso | TF | TR | TE | TResp |
|---|---:|---:|---:|---:|
| P1 | 18 | 18 | 10 | 0 |
| P2 | 8 | 7 | 3 | 0 |
| P3 | 4 | 2 | 0 | 0 |
| P4 | 5 | 1 | 0 | 0 |
| P5 | 11 | 5 | 2 | 2 |
| Promedio | - | 6.60 | 3.00 | 0.40 |

## Prueba 3: Ejemplo comparativo comun

### Entrada

| Proceso | Llegada | Rafaga |
|---|---:|---:|
| P1 | 0 | 6 |
| P2 | 2 | 2 |
| P3 | 3 | 8 |
| P4 | 5 | 3 |
| P5 | 7 | 4 |

### Diagrama de Gantt

P1[0-2] P2[2-4] P1[4-8] P4[8-11] P5[11-15] P3[15-23]

### Resultados

| Proceso | TF | TR | TE | TResp |
|---|---:|---:|---:|---:|
| P1 | 8 | 8 | 2 | 0 |
| P2 | 4 | 2 | 0 | 0 |
| P3 | 23 | 20 | 12 | 12 |
| P4 | 11 | 6 | 3 | 3 |
| P5 | 15 | 8 | 4 | 4 |
| Promedio | - | 8.80 | 4.20 | 3.80 |

## Conclusiones

El algoritmo SRTF favorece los procesos con menor tiempo
restante y permite reducir el tiempo promedio de espera.

Los procesos largos pueden presentar tiempos de espera
prolongados debido a la prioridad de los procesos cortos.
