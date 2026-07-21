#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>
#include <SoftwareSerial.h>

#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 4
#define CS_PIN 10

#define PIN_BOTON 2

SoftwareSerial mySerial(7, 8);

MD_Parola matriz = MD_Parola(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);

int contador = 99;

bool juegoIniciado = false;

unsigned long tiempoAnterior = 0;

// Sprite del balón
uint8_t balon[8] = {
  0b00111100,
  0b01111110,
  0b11111111,
  0b11111111,
  0b11111111,
  0b11111111,
  0b01111110,
  0b00111100
};

void setup() {

  mySerial.begin(9600);

  pinMode(PIN_BOTON, INPUT_PULLUP);

  matriz.begin();
  matriz.setIntensity(5);
  matriz.displayClear();
  matriz.setTextAlignment(PA_CENTER);
}

void loop() {

  // SI EL JUEGO NO HA INICIADO
  if (!juegoIniciado) {

    animacionInicio();

    // BOTON PRESIONADO
    if (digitalRead(PIN_BOTON) == LOW) {

      juegoIniciado = true;
      mySerial.println("GAME_ON");

      matriz.displayClear();
      delay(300);
    }
  }

  // CONTADOR
  else {

    if (millis() - tiempoAnterior >= 1000) {

      tiempoAnterior = millis();
      contador--;

      if (contador <= 0) {
        contador = 0;
        matriz.displayClear();
        delay(50);
        matriz.print(0);
        mySerial.println("GAME_OFF");
        delay(100);
        juegoIniciado = false;
        contador = 99;
      } else {
        matriz.displayClear();
        delay(50);
        matriz.print(contador);
      }
    }
  }
}

void animacionInicio() {

  for (int posicion = -8; posicion < 32; posicion++) {

    matriz.displayClear();
    dibujarBalon(posicion);
    delay(40);

    if (digitalRead(PIN_BOTON) == LOW) {
      juegoIniciado = true;
      mySerial.println("GAME_ON");
      return;
    }
  }

  matriz.displayClear();

  matriz.displayText(
    "WELCOME TO THE ARCADE",
    PA_CENTER,
    50,
    0,
    PA_SCROLL_LEFT,
    PA_SCROLL_LEFT
  );

  while (!matriz.displayAnimate()) {

    if (digitalRead(PIN_BOTON) == LOW) {
      juegoIniciado = true;
      mySerial.println("GAME_ON");
      return;
    }
  }
}

void dibujarBalon(int x) {

  for (int fila = 0; fila < 8; fila++) {

    byte linea = balon[fila];

    for (int columna = 0; columna < 8; columna++) {

      if (bitRead(linea, 7 - columna)) {

        int ledX = x + columna;

        if (ledX >= 0 && ledX < 32) {
          matriz.getGraphicObject()->setPoint(fila, ledX, true);
        }
      }
    }
  }
}