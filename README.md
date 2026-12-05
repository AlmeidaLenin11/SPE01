# SPE01 - Señales, Temporizadores y Estados de Procesos en C

**Estudiante:** Lenin Fernando Almeida Morales  
**Asignatura:** Sistemas Operativos  
**Institución:** Escuela Politécnica Nacional

## Descripción
Implementación de un temporizador de cuenta regresiva en C utilizando llamadas al sistema (`alarm`, `pause`) y manejo asíncrono de señales (`SIGALRM`) mediante `signal()`.

### Compilación y Ejecución
```bash
gcc -Wall SPE01_Almeida_Lenin.c -o temporizador
./temporizador 5
