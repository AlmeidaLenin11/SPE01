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
```
---
**Evidencia de Ejecución:**
<img width="977" height="311" alt="image" src="https://github.com/user-attachments/assets/b721592f-1d79-45cf-be50-51671d97833b" />

## Respuestas a las Preguntas de Reflexión

### 1. ¿En qué momento exacto del reto su proceso pasó del estado *Running* a *Asleep*?
El proceso pasa del estado *Running* a *Asleep* (espera interrumpible) exactamente cuando invoca la llamada al sistema `pause()` dentro del bucle `while (1)` en la función `main()`. En ese instante, el planificador del sistema operativo retira el proceso de la CPU y lo suspende sin consumir ciclos de procesador hasta que el kernel le entregue una señal (en este caso, `SIGALRM`).

### 2. ¿Qué ocurre si elimina la línea `alarm(1)` de dentro de la función manejadora? ¿Por qué sucede esto?
Si se elimina `alarm(1)` del manejador, el programa imprimirá únicamente el primer mensaje de la cuenta regresiva y se quedará bloqueado indefinidamente en el `pause()` del `main()`. Esto ocurre porque la llamada `alarm()` programa una única interrupción de temporizador (no es periódica); al no volver a armarla dentro del manejador, el kernel nunca envía una segunda señal `SIGALRM` que despierte al proceso.

### 3. ¿Por qué cree que es necesario declarar la variable global como `volatile`?
La palabra clave `volatile` le indica al compilador que el valor de la variable puede cambiar en cualquier momento de forma externa al flujo secuencial del código principal (en este caso, por la ejecución asíncrona del manejador de señales). Sin `volatile`, las optimizaciones del compilador podrían guardar una copia de la variable en un registro de la CPU en lugar de leerla desde la memoria RAM en cada iteración, provocando que el programa lea valores desactualizados.

### 4. ¿Qué diferencia fundamental existe entre usar `sleep()` y usar `alarm()` + `pause()`?
La función `sleep(n)` es una llamada bloqueante de alto nivel que detiene la ejecución secuencial del hilo durante `n` segundos completos antes de continuar con la siguiente instrucción. En cambio, `alarm()` + `pause()` separa la programación del tiempo de la suspensión del proceso: `alarm()` inicia un contador asíncrono en el kernel mientras el programa puede seguir ejecutando otras instrucciones, y `pause()` suspende el proceso hasta recibir *cualquier* señal (no solo la alarma), delegando la acción a una función manejadora independiente.

---

## Conclusión Personal
A través de esta práctica comprendí cómo el sistema operativo gestiona las transiciones de estado de un proceso (*Running*, *Asleep* y *Ready*) sin necesidad de recurrir a esperas activas que desperdicien recursos de CPU. Implementar el manejo de `SIGALRM` permitió evidenciar de forma práctica cómo las interrupciones de software alteran el flujo normal de ejecución de un programa en C, así como la importancia de utilizar tipos seguros como `volatile sig_atomic_t` para evitar condiciones de carrera o problemas de caché del compilador al compartir datos entre el flujo principal y un manejador asíncrono.
