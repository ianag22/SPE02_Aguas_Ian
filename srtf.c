
#include <stdio.h>
#define MAX 10

int main(void) {

    int n, llegada[MAX], rafaga[MAX], restante[MAX];
    long long fin[MAX], respuesta[MAX];
    char nombre[MAX][20];

    long long t = 0, inicio = 0;
    int completos = 0, anterior = -2;

    double sumaTR = 0, sumaTE = 0, sumaResp = 0;

    printf("Numero de procesos (1-10): ");

    if (scanf("%d", &n) != 1 || n < 1 || n > MAX)
        return 1;

    // Ingresar los procesos
    for (int i = 0; i < n; i++) {

        printf("Proceso, llegada y rafaga: ");

        if (scanf("%19s %d %d", nombre[i],
            &llegada[i], &rafaga[i]) != 3 ||
            llegada[i] < 0 || rafaga[i] < 0 ||
            (i > 0 && llegada[i] < llegada[i-1])) {

            printf("Datos invalidos.\n");
            return 1;
        }

        restante[i] = rafaga[i];
        fin[i] = -1;
        respuesta[i] = -1;
    }

    printf("\nGANTT:\n");

    // Algoritmo SRTF
    while (completos < n) {

        int p = -1;

        // Buscar el proceso con menor tiempo restante
        for (int i = 0; i < n; i++) {

            if (llegada[i] <= t && rafaga[i] == 0 &&
                fin[i] == -1) {

                fin[i] = llegada[i];
                respuesta[i] = 0;
                completos++;
            }

            if (llegada[i] <= t && restante[i] > 0 &&
                (p == -1 || restante[i] < restante[p] ||
                (restante[i] == restante[p] &&
                llegada[i] < llegada[p]))) {

                p = i;
            }
        }

        if (completos == n)
            break;

        // Registrar los intervalos del Gantt
        if (p != anterior) {

            if (anterior != -2) {
                printf("%s[%lld-%lld] ",
                    anterior == -1 ?
                    "OCIOSA" : nombre[anterior],
                    inicio, t);
            }

            inicio = t;
            anterior = p;
        }

        // CPU ociosa
        if (p == -1) {
            t++;
            continue;
        }

        // Registrar el tiempo de respuesta
        if (respuesta[p] == -1)
            respuesta[p] = t - llegada[p];

        // Ejecutar una unidad de tiempo
        restante[p]--;
        t++;

        // Verificar si termino el proceso
        if (restante[p] == 0) {
            fin[p] = t;
            completos++;
        }
    }

    // Ultimo intervalo del Gantt
    if (anterior != -2) {
        printf("%s[%lld-%lld]",
            anterior == -1 ?
            "OCIOSA" : nombre[anterior],
            inicio, t);
    }

    // Calcular las metricas
    printf("\n\nProceso\tTL\tR\tTF\tTR\tTE\tTResp\n");

    for (int i = 0; i < n; i++) {

        long long tr = fin[i] - llegada[i];
        long long te = tr - rafaga[i];

        printf("%s\t%d\t%d\t%lld\t%lld\t%lld\t%lld\n",
            nombre[i], llegada[i], rafaga[i],
            fin[i], tr, te, respuesta[i]);

        sumaTR += tr;
        sumaTE += te;
        sumaResp += respuesta[i];
    }

    // Mostrar los promedios
    printf("\nRetorno promedio: %.2f\n", sumaTR/n);
    printf("Espera promedio: %.2f\n", sumaTE/n);
    printf("Respuesta promedio: %.2f\n", sumaResp/n);

    return 0;
}
