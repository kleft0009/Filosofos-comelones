# 🍽️ Problema de los Filósofos Comelones
**Proyecto**: Filósofos Comelones - Implementación en C  
**Autor**: kleft0009  
**Archivo**: `filosofos.c`

---

## 📋 DESCRIPCIÓN DEL PROBLEMA
Cinco filósofos se sientan en una mesa circular. Entre cada par hay un tenedor.  
Para comer, un filósofo necesita tener acceso a ambos tenedores adyacentes (izquierdo y derecho).  
Los tenedores son recursos compartidos: sin control puede haber race conditions, deadlock o starvation.

---

## 🛠️ RESUMEN DE LA SOLUCIÓN EN ESTE CÓDIGO

Esta implementación usa la **solución con estados y variables de condición**:

- Cada filósofo es un hilo POSIX (`pthread`).
- Cada filósofo tiene un **estado**: `PENSANDO`, `HAMBRIENTO` o `COMIENDO`.
- Hay un **único mutex global** que protege el array de estados compartido.
- Cada filósofo tiene una **variable de condición** para esperar cuando no puede comer.
- **Regla clave**: Un filósofo hambriento solo puede pasar a `COMIENDO` si **ambos vecinos NO están comiendo**.

### Flujo de Ejecución:
1. Filósofo piensa → se pone `HAMBRIENTO` → intenta tomar tenedores
2. Si los vecinos no están comiendo → pasa a `COMIENDO`
3. Si no puede comer → espera en su variable de condición
4. Al terminar de comer → pasa a `PENSANDO` y notifica a sus vecinos

---

## ✅ CÓMO SE EVITA CADA PROBLEMA

### 1) Race Condition
- **Problema**: Múltiples hilos acceden simultáneamente al array de estados.
- **Solución**: Un mutex global (`pthread_mutex_lock/unlock`) protege todas las operaciones sobre `estado[]`. Solo un hilo puede modificar estados a la vez.

### 2) Deadlock
- **Problema**: Todos los filósofos toman un recurso y esperan el otro → bloqueo circular.
- **Solución**: Un filósofo solo intenta "tomar" ambos tenedores atómicamente (dentro del mutex). No hay toma parcial de recursos. La función `probar()` verifica que **ambos vecinos** no estén comiendo antes de permitir comer. Esto garantiza que siempre hay al menos un filósofo que puede avanzar.

### 3) Starvation (inanición)
- **Problema**: Un filósofo podría quedarse esperando indefinidamente.
- **Solución**: 
  - Cuando un filósofo termina de comer, llama a `probar()` para **ambos vecinos**, dándoles oportunidad inmediata.
  - Tiempos aleatorios de pensar/comer aumentan la equidad en el acceso.
  - Las variables de condición garantizan notificación justa (FIFO en la mayoría de implementaciones).

---

## 🚀 CÓMO COMPILAR Y EJECUTAR

**Compilar:**
```bash
gcc filosofos.c -pthread -o filosofos
```

**Ejecutar:**
```bash
./filosofos
```

**Salida esperada:**
```
Filosofo 0 está pensando.
Filosofo 1 está pensando.
...
Filosofo 2 tiene hambre.
Filosofo 2 está COMIENDO.
Filosofo 2 terminó de comer.
...
```

---

## 🔍 DETALLES DE IMPLEMENTACIÓN

### Estructuras de Datos:
- `int estado[N]`: Array con el estado actual de cada filósofo
- `pthread_mutex_t mutex`: Mutex global para proteger `estado[]`
- `pthread_cond_t condicion[N]`: Una variable de condición por filósofo

### Funciones Clave:
- `probar(i)`: Verifica si el filósofo `i` puede comer (vecinos no comiendo)
- `tomar_tenedores(i)`: Intenta comer, espera si no es posible
- `soltar_tenedores(i)`: Libera recursos y notifica a vecinos
- `filosofo(void*)`: Ciclo infinito pensar → comer de cada hilo

### Ventajas de esta Solución:
✅ Simple y elegante  
✅ Evita deadlock por diseño  
✅ Baja probabilidad de starvation  
✅ Fácil de extender a N filósofos

---

