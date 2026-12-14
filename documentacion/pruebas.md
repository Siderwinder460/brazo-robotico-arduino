# Comprobación de portabilidad

Registrar los resultados en una segunda computadora Linux (o Ubuntu con WSL y entorno gráfico). No marcar una prueba como aprobada sin ejecutarla.

- Fecha:
- Equipo/entorno:
- Versión de Ubuntu (`lsb_release -d`):
- Versión de SimulIDE:
- Responsable:

| Prueba | Resultado esperado | Resultado observado |
| --- | --- | --- |
| Abrir el proyecto desde una descarga nueva | Circuito y firmware cargan sin rutas de otra PC | Pendiente |
| Encender | LCD presenta el inicio y después el modo MAN | Pendiente |
| Perillas | Los cuatro servos cambian su ángulo; LCD refleja B/H/C/P | Pendiente |
| Límites | Verde, amarillo y rojo corresponden a los intervalos del README | Pendiente |
| Botón D6 | MAN ↔ AUT; desde HOME pasa a AUT | Pendiente |
| Comando A | AUT y secuencia repetitiva de ocho pasos | Pendiente |
| Comando M | MAN y control con perillas | Pendiente |
| Comando H | HOM; los cuatro ángulos son 90° | Pendiente |
| Monitor serial | Ángulos a 9600 baudios, aproximadamente cada 300 ms | Pendiente |
| Reabrir | La simulación puede ejecutarse de nuevo sin modificar originales | Pendiente |

Adjuntar capturas propias del entorno y los resultados en `evidencias/` si se comprueba el funcionamiento. Evitar incluir información personal en capturas que se publiquen.

## Verificación estática del paquete

El circuito original referencia `brazo_robotico.ino.hex` sin ruta absoluta. El lanzador coloca ambos archivos juntos. El binario seleccionado contiene 8592 bytes de datos Intel HEX con sumas de comprobación válidas. Esta validación no sustituye la ejecución ni confirma por sí sola la correspondencia exacta con el fuente.
