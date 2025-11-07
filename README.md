# 🍽️ Problema de los Filósofos Comelones

**Proyecto**: Filósofos Comelones - Implementación en C  
**Autor**: kleft0009  
**Archivo**: `filosofos.c`

---

## 📋 DESCRIPCIÓN DEL PROBLEMA

Cinco filósofos se sientan en una mesa circular. Entre cada par hay un palillo (fork).  
Para comer un filósofo necesita tomar los dos palillos adyacentes (izquierdo y derecho).  
Los palillos son recursos compartidos: sin control puede haber race conditions, deadlock o starvation.

---

## 🛠️ RESUMEN DE LA SOLUCIÓN EN ESTE CÓDIGO

- Cada filósofo es un hilo POSIX (pthread).
- Cada palillo es un mutex (`pthread_mutex_t`).
- Para evitar deadlock, se aplica una regla simple y efectiva: filósofos pares toman primero el palillo derecho y luego el izquierdo; filósofos impares hacen lo contrario. Esto rompe la simetría y previene el ciclo de espera.
- Para mitigar starvation, los tiempos de pensar y comer son aleatorios (`usleep(rand()%...)`), lo que da oportunidades para que todos obtengan turnos con el tiempo.
- Se usan mensajes por consola para observar la ejecución.

---

## ✅ CÓMO SE EVITA CADA PROBLEMA

### 1) Race Condition
- **Problema**: dos hilos intentan usar el mismo palillo al mismo tiempo.
- **Solución**: cada palillo está protegido por un mutex. Antes de usar un palillo se hace `pthread_mutex_lock()`, y al terminar `pthread_mutex_unlock()`. Esto garantiza exclusión mutua sobre ese palillo.

### 2) Deadlock
- **Problema**: todos toman uno de sus palillos y esperan el otro → bloqueo circular.
- **Solución**: cambiar el orden de adquisición según paridad del filósofo (pares primero derecho, impares primero izquierdo). Con esto se rompe el posible ciclo de espera y siempre existe al menos un hilo capaz de tomar los dos palillos y avanzar.

### 3) Starvation (inanición)
- **Problema**: un filósofo puede quedarse sin comer si otros siempre le ganan.
- **Solución**: tiempos aleatorios de pensar/comer y liberación inmediata de palillos tras comer. Esto aumenta la justencia en el acceso y evita que un hilo acapare indefinidamente los recursos.

---

## 🚀 CÓMO COMPILAR Y EJECUTAR

**Compilar:**
```bash
gcc filosofos.c -pthread -o filosofos
