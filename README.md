# Brazo robótico con Arduino Mega 2560

Proyecto final de Arquitectura de Computadoras. Simulación de un brazo de cuatro servomotores en SimulIDE sobre Linux, con control manual, automático y posición HOME.

![Simulación del brazo en modo manual](evidencias/manual.webp)

## Problemática y objetivo

Las tareas repetitivas de traslado de piezas en una línea de producción pueden automatizarse. Este prototipo simulado permite estudiar cómo un microcontrolador recibe entradas, procesa datos y controla actuadores. No requiere componentes físicos y no constituye una validación de un brazo mecánico real.

## Estructura del repositorio

```text
brazo-robotico-arduino/
├── codigo/brazo_robotico/brazo_robotico.ino
├── binario/brazo_robotico.ino.hex
├── circuito/BRAZO_SINCRASHEO.sim1
├── diagramas/
├── evidencias/
├── documentacion/pruebas.md
├── ejecutar.sh
├── .gitignore
└── README.md
```

El `.ino` es el código fuente; el `.hex` es el firmware de entrega compilado para Arduino Mega 2560; el `.sim1` contiene el circuito. El sketch está en una carpeta con su mismo nombre, como requiere Arduino. El firmware se distribuye separado del circuito para mantener organizada la entrega.

## Requisitos e instalación en Ubuntu

Para ejecutar la simulación solo se necesita SimulIDE 1.1.0 (versión del circuito: 1.1.0, revisión 1912+dfsg-4build3) y un entorno gráfico. Arduino CLI es opcional. Git solo es necesario para clonar o actualizar el repositorio.

```bash
lsb_release -d
sudo apt update
apt-cache policy simulide
```

Si la versión candidata es 1.1.0, instalar:

```bash
sudo apt install simulide
```

Si la distribución ofrece una versión antigua (por ejemplo, 0.1.7), obtener una versión Linux 1.1.0 compatible desde [SimulIDE](https://simulide.com/p/downloads/). En Ubuntu dentro de Windows (WSL) se requiere soporte gráfico funcional. La disponibilidad de paquetes depende de la distribución y debe comprobarse antes de la exposición.

## Ejecutar la simulación

Descargar el repositorio (Code → Download ZIP) y extraerlo, o clonarlo con Git usando la URL de su botón Code. Abrir una terminal en la raíz del repositorio y ejecutar:

```bash
bash ejecutar.sh
```

El script crea una carpeta temporal con el circuito y el firmware, abre SimulIDE y elimina esa copia al salir. No modifica los archivos originales. Si se instaló SimulIDE de forma manual, debe estar disponible en PATH o se puede seguir el método manual:

```bash
mkdir -p demo
cp circuito/BRAZO_SINCRASHEO.sim1 binario/brazo_robotico.ino.hex demo/
cd demo
simulide BRAZO_SINCRASHEO.sim1
```

En SimulIDE:

1. Confirmar que se cargó el firmware. Si no se carga, hacer clic derecho sobre el Mega → mega2560 → Load firmware y seleccionar `brazo_robotico.ino.hex` de la carpeta de la demo.
2. Encender la simulación con el botón superior de encendido.
3. Mover las cuatro perillas para probar el modo manual; pulsar el botón D6 para alternar manual y automático.
4. Para enviar comandos, hacer clic derecho sobre Serial Terminal → Open Serial Monitor; escribir el comando en Send Text y enviarlo con Enter (9600 baudios).
5. Al cerrar, descartar cambios si solo se estaba probando el circuito.

## Funcionamiento

| Modo | Comando | Descripción |
| --- | --- | --- |
| Manual (`MAN`) | `M` | Control de los cuatro ángulos mediante potenciómetros. |
| Automático (`AUT`) | `A` | Secuencia repetitiva de ocho posiciones; un paso cada segundo. |
| HOME (`HOM`) | `H` | Establece los cuatro ángulos en 90°. |

El ADC de 10 bits convierte las entradas a valores de 0 a 1023; `map()` los transforma en ángulos de 0° a 180°. `Servo.h` utiliza pulsos configurados explícitamente de 1000 a 2000 µs; `LiquidCrystal.h` controla la pantalla LCD 16×2. La pantalla y el monitor serial se actualizan aproximadamente cada 300 ms. El código acepta también comandos en minúscula.

### Indicadores LED

| Color | Ángulo solicitado |
| --- | --- |
| Verde | 20°–160° |
| Amarillo | 6°–19° o 161°–174° |
| Rojo | 0°–5° o 175°–180° |

Los LEDs indican proximidad a los límites del ángulo solicitado; no son sensores de posición ni implementan un bloqueo mecánico.

## Arquitectura y conexiones

Arduino Mega 2560 (ATmega2560, 16 MHz), cuatro entradas analógicas, cuatro servos, cuatro LEDs RGB de cátodo común (canales rojo y verde), pulsador, LCD 16×2 y comunicación serial.

| Componente | Pines Arduino |
| --- | --- |
| Potenciómetros (base, hombro, codo, pinza) | A0, A1, A2, A3 |
| Servos (mismo orden) | D2, D3, D4, D5 |
| Pulsador de modo (pull-down de 10 kΩ) | D6 |
| LCD (RS, E, D4, D5, D6, D7 del LCD) | D12, D11, D10, D9, D8, D7 |
| LED base (R/G) | D22 / D23 |
| LED hombro (R/G) | D24 / D25 |
| LED codo (R/G) | D26 / D27 |
| LED pinza (R/G) | D28 / D29 |
| Comunicación serial | D0 / D1 |

Cada canal rojo y verde tiene resistencia de 220 Ω. Los potenciómetros son de 10 kΩ; las referencias de tierra son comunes.

![Diagrama de bloques](diagramas/bloques.webp)

Diagramas adicionales: [conexiones](diagramas/conexiones.webp), [flujo](diagramas/flujo.webp), [máquina de estados](diagramas/maquina-estados.webp) y [control del servo](diagramas/control-servo.webp).

## Compilar desde el código fuente (opcional)

Con Arduino CLI instalado (instrucciones oficiales: [Arduino CLI](https://arduino.github.io/arduino-cli/latest/installation/)), ejecutar desde la raíz:

```bash
arduino-cli core update-index
arduino-cli core install arduino:avr
arduino-cli lib install Servo
arduino-cli lib install LiquidCrystal
arduino-cli compile --fqbn arduino:avr:mega --output-dir build codigo/brazo_robotico
```

El nuevo `.hex` se genera en `build/`. No se reemplaza automáticamente el firmware de entrega en `binario/`. Si se decide actualizarlo, probar primero el nuevo binario con el circuito.

## Evidencias y portabilidad

- [Compilación en Ubuntu](evidencias/compilacion-ubuntu.webp).
- [Inicio de la simulación](evidencias/inicio.webp).
- [Modo manual](evidencias/manual.webp) y [avisos de límite](evidencias/limites.webp).
- [Modo automático](evidencias/automatico.webp).
- [Registro del simulador](evidencias/registro-simulador.webp).

La captura de compilación reporta 8592 bytes de programa (3 % del espacio disponible para el sketch) y 705 bytes de variables globales (8 % de SRAM). Las imágenes aportadas muestran inicio, manual y automático. La comprobación independiente en una segunda PC Linux, HOME y los comandos seriales debe completarse con la [lista de pruebas](documentacion/pruebas.md).

## Equipo

Proyecto académico realizado en equipo: programación y firmware, circuito virtual, teoría y diagramas, y documentación y empaquetado. No se han añadido nombres que no estén confirmados.
