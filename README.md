#Taller de Algoritmos de Planificación de CPU: ROUND ROBIN (RR)

* **Asignatura:** Sistemas Operativos
* **Estudiante:** Jeremy Danilo Quiguango Taipicaña
* **Docente:** José Naranjo

## Descripción
Se implementó en C el algoritmo de planificación ROUND ROBIN, el cual asigna la CPU por turnos de tiempo fijos. Pensado principalmente para sistemas operativos interactivos y de tiempo compartido. Los procesos se organizan en una cola rotativa FIFO y cada uno recibe el procesador durante un intervalo máximo fijo llamado QUANTUM (q).

Este funcionamiento garantiza equidad en el reparto de CPU, evita por completo la inanición y ofrece tiempos de respuesta iniciales rápidos, aunque su rendimiento dependa de elegir el tamaño adecuado del quantum. 

*Si el proceso termina antes que el quantum, libera el CPU voluntariamnete.
*Si el quantum se agota con trabajo pendiente, el sistema interrumpe este proceso y lo manda a la cola de listos.
*El cambio de contexto no consume tiempo, si un proceso nuevo llega al instante de que un quantum termine, el proceso nuevo se pone antes en la cola que el proceso anterior. 

## Compliaciones y Ejecuciones
'''bash
gcc -Wall -Wextra round_robin.c -o round_robin
./round_robin

Los ejemplos fueron ejecutados con el algoritmo implementado en round_robin.c, se añade la salida de dicha ejecución.
* **1. Ejemplo 1**

Numero de procesos (1-10): 4
Quantum: 3
Proceso 1 (nombre llegada rafaga): P1 0 7
Proceso 2 (nombre llegada rafaga): P2 2 4
Proceso 3 (nombre llegada rafaga): P3 4 1
Proceso 4 (nombre llegada rafaga): P4 5 4

Diagrama de Gantt:
P1[0-3] P2[3-6] P1[6-9] P3[9-10] P4[10-13] P2[13-14] P1[14-15] P4[15-16]

Proceso Fin     Espera  Retorno Respuesta
P1      15      8       15      0
P2      14      8       12      1
P3      10      5       6       5
P4      16      7       11      5

Espera promedio: 7.00
Retorno promedio: 11.00
Respuesta promedio: 2.75

* **2. Ejemplo Propio** 
Numero de procesos (1-10): 5
Quantum: 3
Proceso 1 (nombre llegada rafaga): P1 0 6
Proceso 2 (nombre llegada rafaga): P2 1 4
Proceso 3 (nombre llegada rafaga): P3 2 2
Proceso 4 (nombre llegada rafaga): P4 4 5
Proceso 5 (nombre llegada rafaga): P5 6 3

Diagrama de Gantt:
P1[0-3] P2[3-6] P3[6-8] P1[8-11] P4[11-14] P5[14-17] P2[17-18] P4[18-20]

Proceso Fin     Espera  Retorno Respuesta
P1      11      5       11      0
P2      18      13      17      2
P3      8       4       6       4
P4      20      11      16      7
P5      17      8       11      8

Espera promedio: 8.20
Retorno promedio: 12.20
Respuesta promedio: 4.20

* **3. Ejemplo comparativo común**
Numero de procesos (1-10): 5
Quantum: 3
Proceso 1 (nombre llegada rafaga): P1 0 6
Proceso 2 (nombre llegada rafaga): P2 2 2
Proceso 3 (nombre llegada rafaga): P3 3 8
Proceso 4 (nombre llegada rafaga): P4 5 3
Proceso 5 (nombre llegada rafaga): P5 7 4

Diagrama de Gantt:
P1[0-3] P2[3-5] P3[5-8] P1[8-11] P4[11-14] P5[14-17] P3[17-20] P5[20-21] P3[21-23]

Proceso Fin     Espera  Retorno Respuesta
P1      11      5       11      0
P2      5       1       3       1
P3      23      12      20      2
P4      14      6       9       6
P5      21      10      14      7

Espera promedio: 6.80
Retorno promedio: 11.40
Respuesta promedio: 3.20

## Conclusiones
*El algoritmo evita que procesos largos bloqueen a procesos cortos, de esta manera logra tiempos de respuesta promedio bajos, elimina por completo la inanición. 

