# Brazo robótico con Arduino Mega 2560

Proyecto final de Arquitectura de Computadoras. Consiste en simular un brazo robótico de cuatro servomotores usando Arduino Mega 2560 y SimulIDE en Linux.

## Problemática y objetivo

En las industrias existen tareas repetitivas, como mover piezas de un lugar a otro. Nuestro objetivo es simular un brazo robótico que pueda realizar este tipo de movimientos de forma manual y automática.

## Componentes utilizados

- Arduino Mega 2560 (ATmega2560).
- 4 servomotores: base, hombro, codo y pinza.
- 4 potenciómetros de 10 kΩ.
- 4 LEDs RGB y resistencias de 220 Ω.
- 1 pulsador y una resistencia de 10 kΩ.
- 1 pantalla LCD de 16x2.
- SimulIDE y Arduino IDE o Arduino CLI.

## Funcionamiento

En modo manual, cada potenciómetro controla el ángulo de un servo entre 0° y 180°. En modo automático, el brazo repite una secuencia de ocho pasos. El pulsador permite cambiar entre estos modos.

La pantalla LCD muestra los ángulos y el modo actual. Los LEDs indican si los ángulos están cerca de sus límites.

Desde el monitor serial (9600 baudios) se pueden enviar estos comandos:

- `M`: modo manual.
- `A`: modo automático.
- `H`: posición inicial (los cuatro servos a 90°).

## Archivos del proyecto

- `codigo/`: código fuente de Arduino (.ino).
- `binario/`: programa compilado (.hex).
- `circuito/`: circuito de SimulIDE (.sim1).
- `diagramas/`: diagramas del proyecto.
- `evidencias/`: capturas de compilación y simulación.

## Instalación en Ubuntu

Para la simulación necesitamos SimulIDE 1.1.0. En Ubuntu, comprobar la versión disponible:

```bash
sudo apt update
apt-cache policy simulide
```

Si está disponible la versión 1.1.0, instalar con:

```bash
sudo apt install simulide
```

Si aparece una versión antigua, se puede descargar SimulIDE 1.1.0 desde su [página oficial](https://simulide.com/p/downloads/).

## Cómo ejecutar el proyecto

1. Descargar el repositorio desde GitHub y descomprimirlo.
2. Abrir una terminal dentro de la carpeta del proyecto.
3. Copiar el circuito y el archivo .hex a una misma carpeta y abrir el simulador:

```bash
mkdir -p demo
cp circuito/BRAZO_SINCRASHEO.sim1 binario/brazo_robotico.ino.hex demo/
cd demo
simulide BRAZO_SINCRASHEO.sim1
```

4. Si no se carga el programa, hacer clic derecho sobre el Arduino Mega, seleccionar `Load firmware` y abrir `brazo_robotico.ino.hex` de la carpeta `demo`.
5. Encender la simulación y probar las perillas y el pulsador.
6. Para probar los comandos, hacer clic derecho en la terminal serial y seleccionar `Open Serial Monitor`. Escribir A, M o H en `Send Text` y presionar Enter.

No es necesario volver a compilar el código para ejecutar la simulación.

## Diagramas

![Diagrama de bloques](diagramas/bloques.webp)

- [Esquema de conexiones](diagramas/conexiones.webp)
- [Diagrama de flujo](diagramas/flujo.webp)
- [Máquina de estados](diagramas/maquina-estados.webp)
- [Control de servomotores](diagramas/control-servo.webp)

## Evidencias

### Modo manual

![Modo manual](evidencias/manual.webp)

### Modo automático

![Modo automático](evidencias/automatico.webp)

Otras capturas: [compilación en Ubuntu](evidencias/compilacion-ubuntu.webp), [inicio](evidencias/inicio.webp), [límites de ángulos](evidencias/limites.webp) y [registro de SimulIDE](evidencias/registro-simulador.webp).

## Integrantes

- Alejandro: programación del Arduino.
- Integrante A: circuito en SimulIDE.
- Integrante B: teoría y diagramas.
- Integrante C: presentación, repositorio y documentación.

La prueba en otra computadora con Linux queda pendiente.
