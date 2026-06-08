/*
  
  OCEAN SENTINEL
  Boia Inteligente de Apoio à Decisão Oceânica
  Global Solution 2026 - Edge Computing
 
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_NeoPixel.h>
#include <ESP32Servo.h>
#include <NewPing.h>

/* OLED */

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
  );

/* PINOS  */

// LEDs
const int LED_VERDE = 12;
const int LED_AMARELO = 32;
const int LED_AZUL = 25;
const int LED_VERMELHO = 14;

// Sensores
const int POT = 27;      // Correntes
const int NTC = 26;      // Temperatura
const int LDR = 13;      // Turbidez

// Ultrassônico
const int TRIG = 5;
const int ECHO = 17;

// Servo
const int SERVO_PIN = 18;

// Buzzer
const int BUZZER = 33;

// NeoPixel
const int PIXEL_PIN = 16;
const int NUMPIXELS = 16;

/*  OBJETOS  */

NewPing sonar(TRIG, ECHO, 400);

Servo servo;

Adafruit_NeoPixel pixels(
  NUMPIXELS,
  PIXEL_PIN,
  NEO_GRB + NEO_KHZ800
);

/* FATORES FIXOS */

const int FH = 10;   // Histórico
const int FCO = 15;  // Região costeira

/* FUNÇÕES */

float lerTemperatura() {

  int leitura = analogRead(NTC);

  if (leitura == 0) {
    return 0;
  }

  float resistencia =
    10000.0 *
    ((4095.0 / leitura) - 1.0);

  float temperatura =
    1.0 /
    (
      log(resistencia / 10000.0) / 3950.0
      + 1.0 / 298.15
    );

  temperatura -= 273.15;

  return temperatura;
}

/* ================= */

void apagarLeds() {

  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_AMARELO, LOW);
  digitalWrite(LED_AZUL, LOW);
  digitalWrite(LED_VERMELHO, LOW);
}

/* ================= */

void apagarPixels() {

  for (int i = 0; i < NUMPIXELS; i++) {

    pixels.setPixelColor(
      i,
      pixels.Color(0, 0, 0)
    );
  }

  pixels.show();
}

/* ================= */

void mostrarPixels(
  int quantidade,
  uint32_t cor
) {

  apagarPixels();

  for (int i = 0; i < quantidade; i++) {

    pixels.setPixelColor(i, cor);
  }

  pixels.show();
}

/* ================= */

void setup() {

  Serial.begin(115200);

  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AMARELO, OUTPUT);
  pinMode(LED_AZUL, OUTPUT);
  pinMode(LED_VERMELHO, OUTPUT);

  pinMode(BUZZER, OUTPUT);

  servo.attach(SERVO_PIN);

  pixels.begin();

  Wire.begin(21, 22);

  if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        0x3C
      )) {

    Serial.println("OLED nao encontrado");

    while (true);
  }

  display.clearDisplay();

  display.setTextSize(1);

  display.setTextColor(WHITE);

  display.setCursor(0, 0);

  display.println("Ocean Sentinel");

  display.println("Inicializando...");

  display.display();

  delay(2000);
}

/*  LOOP */

void loop() {

  /*  FD */

  int distancia = sonar.ping_cm();

  int FD;
  String deteccao;

  if (distancia == 0 || distancia > 300) {

    FD = 0;
    deteccao = "Nenhuma";
  }

  else if (distancia > 200) {

    FD = 10;
    deteccao = "Fraca";
  }

  else if (distancia > 100) {

    FD = 20;
    deteccao = "Moderada";
  }

  else {

    FD = 30;
    deteccao = "Forte";
  }

  /* FC */

  int pot = analogRead(POT);

  int FC;
  String corrente;

  if (pot < 1365) {

    FC = 0;
    corrente = "Dispersiva";
  }

  else if (pot < 2730) {

    FC = 10;
    corrente = "Neutra";
  }

  else {

    FC = 30;
    corrente = "Convergente";
  }

  /*  FT  */

  int ldr = analogRead(LDR);

  int FT;
  String turbidez;

  if (ldr > 2700) {

    FT = 5;
    turbidez = "Baixa";
  }

  else if (ldr > 1400) {

    FT = 15;
    turbidez = "Media";
  }

  else {

    FT = 25;
    turbidez = "Alta";
  }

  /* Temperatura */

  float temperatura =
    lerTemperatura();

  /* IRA  */

  int soma =
    FD +
    FC +
    FT +
    FH +
    FCO;

  float IRA =
    (soma / 130.0) * 100.0;

  /* Status */

  apagarLeds();

  noTone(BUZZER);

  String status;

  if (IRA <= 25) {

    status = "BAIXO RISCO";

    digitalWrite(
      LED_VERDE,
      HIGH
    );

    mostrarPixels(
      4,
      pixels.Color(0, 255, 0)
    );

    servo.write(0);
  }

  else if (IRA <= 50) {

    status = "MONITORAR RISCO MODERADO";

    digitalWrite(
      LED_AMARELO,
      HIGH
    );

    mostrarPixels(
      8,
      pixels.Color(255, 255, 0)
    );

    servo.write(30);
  }

  else if (IRA <= 75) {

    status = "ALERTA RISCO ALTO";

    digitalWrite(
      LED_AZUL,
      HIGH
    );

    mostrarPixels(
      12,
      pixels.Color(0, 0, 255)
    );

    servo.write(60);
  }

  else {

    status = "OPERACAO RECOMENDADA";

    digitalWrite(
      LED_VERMELHO,
      HIGH
    );

    mostrarPixels(
      16,
      pixels.Color(255, 0, 0)
    );

    tone(BUZZER, 2000);

    servo.write(90);
  }

  /*  SERIAL  */

  Serial.println();

  Serial.println("===== OCEAN SENTINEL =====");

  Serial.print("Suspeita: ");
  Serial.println(deteccao);

  Serial.print("FD: ");
  Serial.println(FD);

  Serial.print("Corrente: ");
  Serial.println(corrente);

  Serial.print("FC: ");
  Serial.println(FC);

  Serial.print("Turbidez: ");
  Serial.println(turbidez);

  Serial.print("FT: ");
  Serial.println(FT);

  Serial.print("Temperatura: ");
  Serial.print(temperatura);
  Serial.println(" C");

  Serial.print("FH: ");
  Serial.println(FH);

  Serial.print("FCO: ");
  Serial.println(FCO);

  Serial.print("IRA: ");
  Serial.print(IRA);
  Serial.println("%");

  Serial.print("STATUS: ");
  Serial.println(status);

  Serial.println("==========================");

  /*  OLED  */

  display.clearDisplay();

  display.setCursor(0, 0);
  display.println("Ocean Sentinel");

  display.print("IRA: ");
  display.print((int)IRA);
  display.println("%");

  display.print("Status:");
  display.println(status);

  display.print("Temp:");
  display.print(temperatura, 1);
  display.println("C");

  display.display();

  delay(5000);
}