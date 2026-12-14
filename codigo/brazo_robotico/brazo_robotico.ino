#include <Servo.h>
#include <LiquidCrystal.h>

const int pinPerilla[4] = {A0, A1, A2, A3};
const int pinServo[4]   = {2, 3, 4, 5};
const int pinR[4]       = {22, 24, 26, 28};
const int pinG[4]       = {23, 25, 27, 29};
const int pinBoton      = 6;

Servo servos[4];
LiquidCrystal lcd(12, 11, 10, 9, 8, 7);

const int MANUAL = 0;
const int AUTOMATICO = 1;
const int HOME = 2;

int modo = MANUAL;

int angulos[4] = {90, 90, 90, 90};

const int secuencia[8][4] = {
  {  90,  90,  90,  30 },
  {  40,  90,  90,  30 },
  {  40, 140, 120,  30 },
  {  40, 140, 120, 150 },
  {  40,  90,  90, 150 },
  { 140,  90,  90, 150 },
  { 140, 140, 120, 150 },
  { 140, 140, 120,  30 }
};
int paso = 0;

unsigned long ultimoPaso = 0;
unsigned long ultimoMostrar = 0;

int botonAnterior = LOW;


int nivelLimite(int angulo) {
  if (angulo <= 5 || angulo >= 175) {
    return 2;
  } else if (angulo <= 19 || angulo >= 161) {
    return 1;
  } else {
    return 0;
  }
}

void cambiarModo(int nuevoModo) {
  modo = nuevoModo;

  if (modo == MANUAL) {
    Serial.println("Modo manual");
  } else if (modo == AUTOMATICO) {
    Serial.println("Modo automatico");
    paso = 0;
    ultimoPaso = 0;
  } else {
    Serial.println("Modo home");
  }
}

void revisarBoton() {
  int actual = digitalRead(pinBoton);

  if (actual == HIGH && botonAnterior == LOW) {
    if (modo == AUTOMATICO) {
      cambiarModo(MANUAL);
    } else {
      cambiarModo(AUTOMATICO);
    }
  }
  botonAnterior = actual;
}

void revisarSerial() {
  if (Serial.available() > 0) {
    char letra = Serial.read();

    if (letra == 'A' || letra == 'a') cambiarModo(AUTOMATICO);
    if (letra == 'M' || letra == 'm') cambiarModo(MANUAL);
    if (letra == 'H' || letra == 'h') cambiarModo(HOME);
  }
}

void leerPerillas() {
  for (int i = 0; i < 4; i++) {
    int lectura = analogRead(pinPerilla[i]);
    angulos[i] = map(lectura, 0, 1023, 0, 180);
  }
}

void pasoAutomatico() {
  if (millis() - ultimoPaso >= 1000) {
    ultimoPaso = millis();

    for (int i = 0; i < 4; i++) {
      angulos[i] = secuencia[paso][i];
    }

    paso++;
    if (paso == 8) {
      paso = 0;
    }
  }
}

void moverServos() {
  for (int i = 0; i < 4; i++) {
    servos[i].write(angulos[i]);
  }
}

void actualizarLeds() {
  for (int i = 0; i < 4; i++) {
    int nivel = nivelLimite(angulos[i]);

    if (nivel == 0) {
      digitalWrite(pinR[i], LOW);
      digitalWrite(pinG[i], HIGH);
    } else if (nivel == 1) {
      digitalWrite(pinR[i], HIGH);
      digitalWrite(pinG[i], HIGH);
    } else {
      digitalWrite(pinR[i], HIGH);
      digitalWrite(pinG[i], LOW);
    }
  }
}

void mostrarDatos() {
  if (millis() - ultimoMostrar >= 300) {
    ultimoMostrar = millis();

    char linea[17];

    sprintf(linea, "B:%03d H:%03d ", angulos[0], angulos[1]);
    lcd.setCursor(0, 0);
    lcd.print(linea);
    if (modo == MANUAL) lcd.print("MAN");
    else if (modo == AUTOMATICO) lcd.print("AUT");
    else lcd.print("HOM");

    sprintf(linea, "C:%03d P:%03d", angulos[2], angulos[3]);
    lcd.setCursor(0, 1);
    lcd.print(linea);

    Serial.print("Base: ");
    Serial.print(angulos[0]);
    Serial.print("  Hombro: ");
    Serial.print(angulos[1]);
    Serial.print("  Codo: ");
    Serial.print(angulos[2]);
    Serial.print("  Pinza: ");
    Serial.println(angulos[3]);
  }
}


void setup() {
  Serial.begin(9600);

  for (int i = 0; i < 4; i++) {
    servos[i].attach(pinServo[i], 1000, 2000);
    pinMode(pinR[i], OUTPUT);
    pinMode(pinG[i], OUTPUT);
  }
  pinMode(pinBoton, INPUT);

  lcd.begin(16, 2);
  lcd.print("Brazo robotico");
  lcd.setCursor(0, 1);
  lcd.print("Iniciando...");
  delay(1500);
  lcd.clear();

  Serial.println("Brazo listo");
  Serial.println("Comandos: A = automatico, M = manual, H = home");
}

void loop() {
  revisarBoton();
  revisarSerial();

  if (modo == MANUAL) {
    leerPerillas();
  } else if (modo == AUTOMATICO) {
    pasoAutomatico();
  } else {
    for (int i = 0; i < 4; i++) {
      angulos[i] = 90;
    }
  }

  moverServos();
  actualizarLeds();
  mostrarDatos();

  delay(15);
}