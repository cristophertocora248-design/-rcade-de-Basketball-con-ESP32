// ======================================================
//        MARCADOR ARCADE FINAL - ESP32
// ======================================================

// ---------------- SEGMENTOS ----------------
int A = 23;
int B = 22;
int C = 21;
int D = 19;
int E = 18;
int F = 5;
int G = 4;

// ---------------- DISPLAYS ----------------
#define D1 13   // Decena puntos
#define D2 14   // Unidad puntos
#define D3 27   // Decena record
#define D4 25   // Unidad record

// ---------------- SENSOR ----------------
#define SENSOR_PIN 35

// ---------------- UART ----------------
#define RXD2 16

// ---------------- VARIABLES ----------------
int puntos = 0;
int record = 0;

bool juegoActivo = false;

// anti rebote sensor
bool estadoAnterior = false;
unsigned long tiempoSensor = 0;
const int debounce = 50;

// multiplex
int muxState = 0;

// mostrar puntaje final
bool mostrarFinal = false;
unsigned long tiempoFinal = 0;

// parpadeo record
bool nuevoRecord = false;

// ---------------- TABLA SEGMENTOS ----------------
byte seg[10][7] = {

  {1,1,1,1,1,1,0}, // 0
  {0,1,1,0,0,0,0}, // 1
  {1,1,0,1,1,0,1}, // 2
  {1,1,1,1,0,0,1}, // 3
  {0,1,1,0,0,1,1}, // 4
  {1,0,1,1,0,1,1}, // 5
  {1,0,1,1,1,1,1}, // 6
  {1,1,1,0,0,0,0}, // 7
  {1,1,1,1,1,1,1}, // 8
  {1,1,1,1,0,1,1}  // 9
};

// ======================================================
//                    FUNCIONES
// ======================================================

void setSeg(int n)
{
  digitalWrite(A, seg[n][0]);
  digitalWrite(B, seg[n][1]);
  digitalWrite(C, seg[n][2]);
  digitalWrite(D, seg[n][3]);
  digitalWrite(E, seg[n][4]);
  digitalWrite(F, seg[n][5]);
  digitalWrite(G, seg[n][6]);
}

void apagarDisplays()
{
  digitalWrite(D1, LOW);
  digitalWrite(D2, LOW);
  digitalWrite(D3, LOW);
  digitalWrite(D4, LOW);
}

// ======================================================
//                  MULTIPLEXACION
// ======================================================

void multiplexar()
{
  int pd = puntos / 10;
  int pu = puntos % 10;

  int rd = record / 10;
  int ru = record % 10;

  apagarDisplays();

  switch(muxState)
  {
    case 0:
      setSeg(pd);
      digitalWrite(D1, HIGH);
      break;

    case 1:
      setSeg(pu);
      digitalWrite(D2, HIGH);
      break;

    case 2:
      setSeg(rd);
      digitalWrite(D3, HIGH);
      break;

    case 3:
      setSeg(ru);
      digitalWrite(D4, HIGH);
      break;
  }

  muxState++;

  if(muxState > 3)
  {
    muxState = 0;
  }

  delay(3);
}

// ======================================================
//                PARPADEO RECORD
// ======================================================

void animacionRecord()
{
  for(int i = 0; i < 3; i++)
  {
    apagarDisplays();
    delay(250);

    unsigned long t = millis();

    while(millis() - t < 250)
    {
      multiplexar();
    }
  }
}

// ======================================================
//                       SETUP
// ======================================================

void setup()
{
  // segmentos
  pinMode(A, OUTPUT);
  pinMode(B, OUTPUT);
  pinMode(C, OUTPUT);
  pinMode(D, OUTPUT);
  pinMode(E, OUTPUT);
  pinMode(F, OUTPUT);
  pinMode(G, OUTPUT);

  // displays
  pinMode(D1, OUTPUT);
  pinMode(D2, OUTPUT);
  pinMode(D3, OUTPUT);
  pinMode(D4, OUTPUT);

  // sensor
  pinMode(SENSOR_PIN, INPUT);

  // serial monitor
  Serial.begin(115200);

  // UART Arduino -> ESP32
  Serial2.begin(9600, SERIAL_8N1, RXD2, -1);

  Serial.println("SISTEMA INICIADO");
}

// ======================================================
//                        LOOP
// ======================================================

void loop()
{
  // multiplex SIEMPRE activo
  multiplexar();

  // ===================================================
  //              MENSAJES DESDE ARDUINO
  // ===================================================

  if(Serial2.available())
  {
    String cmd = Serial2.readStringUntil('\n');
    cmd.trim();

    Serial.print("RECIBIDO: ");
    Serial.println(cmd);

    // ---------------- GAME ON ----------------
    if(cmd == "GAME_ON")
    {
      puntos = 0;
      juegoActivo = true;
      mostrarFinal = false;

      Serial.println("JUEGO INICIADO");
    }

    // ---------------- GAME OFF ----------------
    if(cmd == "GAME_OFF")
    {
      juegoActivo = false;

      Serial.println("JUEGO TERMINADO");

      // nuevo record
      if(puntos > record)
      {
        record = puntos;

        Serial.println("NUEVO RECORD");

        animacionRecord();
      }

      // mostrar resultado 3 segundos
      mostrarFinal = true;
      tiempoFinal = millis();
    }
  }

  // ===================================================
  //                     SENSOR
  // ===================================================

  if(juegoActivo)
  {
    // LOGICA NEGATIVA
    bool sensor = (digitalRead(SENSOR_PIN) == LOW);

    // cambio estado
    if(sensor != estadoAnterior)
    {
      tiempoSensor = millis();
      estadoAnterior = sensor;
    }

    // debounce
    if((millis() - tiempoSensor) > debounce)
    {
      // detectar SOLO flanco
      if(sensor)
      {
        puntos += 2;

        if(puntos > 98)
        {
          puntos = 98;
        }

        Serial.print("PUNTOS: ");
        Serial.println(puntos);

        // esperar a que salga objeto
        while(digitalRead(SENSOR_PIN) == LOW)
        {
          multiplexar();
        }
      }
    }
  }

  // ===================================================
  //            REINICIAR PUNTOS A LOS 3s
  // ===================================================

  if(mostrarFinal)
  {
    if(millis() - tiempoFinal >= 3000)
    {
      puntos = 0;
      mostrarFinal = false;

      Serial.println("REINICIO PUNTOS");
    }
  }
}