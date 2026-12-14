#include <stdio.h>

int main() {
	int n, q;
	char nombre[10][20];
	int llegada[10], rafaga[10], restante[10];
	int fin[10], retorno[10], espera[10], respuesta[10];
	int entro[10] = {0};
	int inicio_ok[10] = {0};

	int cola[500];
	int frente = 0, final = 0;

	printf("Numero de procesos (1-10): ");
	scanf("%d", &n);
	printf("Quantum: ");
	scanf("%d", &q);

	for (int i = 0; i < n; i++) {
		printf("Proceso %d (nombre llegada rafaga): ", i + 1);
		scanf("%s %d %d", nombre[i], &llegada[i], &rafaga[i]);
		restante[i] = rafaga[i];
	}

	int tiempo = 0, completados = 0;

	for (int i = 0; i < n; i++) {
		if (llegada[i] <= tiempo) {
			cola[final] = i; 
			final++;
			entro[i] = 1;
		}
	}

	printf("\nDiagrama de Gantt:\n");

	while (completados < n) {
		if (frente == final) {
			for (int i = 0; i < n; i++) {
				if (entro[i] == 0) {
					tiempo = llegada[i];
					break;
				}
			}
			for (int i = 0; i < n; i++) {
				if (llegada[i] <= tiempo && entro[i] == 0) {
					cola[final] = i;
					final++;
					entro[i] = 1;
				}
			}
			continue;
		}

		int p = cola[frente];
		frente++;

		if (inicio_ok[p] == 0) {
			respuesta[p] = tiempo - llegada[p];
			inicio_ok[p] = 1;
		}

		int ejecutar = q;
		if (restante[p] < q) {
			ejecutar = restante[p];
		}

		printf("%s[%d-%d] ", nombre[p], tiempo, tiempo + ejecutar);

		tiempo = tiempo + ejecutar;
		restante[p] = restante[p] - ejecutar;

		for (int i = 0; i < n; i++) {
			if (llegada[i] <= tiempo && entro[i] == 0) {
				cola[final] = i;
				final++;
				entro[i] = 1;
			}
		}

		if (restante[p] > 0) {
			cola[final] = p;
			final++;
		} else {
			fin[p] = tiempo;
			completados++;
		}
	}

	float sum_esp = 0, sum_ret = 0, sum_resp = 0;

	printf("\n\nProceso\tFin\tEspera\tRetorno\tRespuesta\n");
	for (int i = 0; i < n; i++) {
		retorno[i] = fin[i] - llegada[i];
		espera[i] = retorno[i] - rafaga[i];

		sum_esp += espera[i];
		sum_ret += retorno[i];
		sum_resp += respuesta[i];

		printf("%s\t%d\t%d\t%d\t%d\n", nombre[i], fin[i], espera[i], retorno[i], respuesta[i]);
	}

	printf("\nEspera promedio: %.2f\n", sum_esp / n);
	printf("Retorno promedio: %.2f\n", sum_ret / n);
	printf("Respuesta promedio: %.2f\n", sum_resp / n);

	return 0;
}
