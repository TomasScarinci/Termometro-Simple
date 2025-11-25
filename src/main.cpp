#include <Arduino.h>
#include <DHT.h>
#include <TM1637Display.h>

//Configuracion de los Pines
#define DHTPIN 10
#define DHTTYPE DHT22

#define CLK 11
#define DIO 12

DHT dht(DHTPIN, DHTTYPE);
TM1637Display display(CLK, DIO);

//Booleano para Modo de Prueba de Display
bool modoPrueba = true;

//Funcion para Mostrar la Tempratura Leida por el Sensor
void mostrarTemperatura(float t) {
  int parteEntera = (int)t;
  int parteDecimal = abs((int)(t * 10) % 10);

  uint8_t digitos[4];

  if (t < 0) {
    digitos[0] = 0b01000000;  //Signo Menos (-)
    parteEntera = abs(parteEntera);
  } else {
    digitos[0] = display.encodeDigit(parteEntera / 10);
  }

  digitos[1] = display.encodeDigit(parteEntera % 10) | 0b10000000; //Punto Decimal
  digitos[2] = display.encodeDigit(parteDecimal);
  digitos[3] = 0x00;

  display.setSegments(digitos);
}

void setup() {
  Serial.begin(9600);
  display.setBrightness(7);
  dht.begin();
}

void loop() {

  //Modo de Prueba
  if (modoPrueba) {
    if (Serial.available()) {
      String entrada = Serial.readStringUntil('\n');
      float valor = entrada.toFloat();

      Serial.print("Mostrando temperatura: ");
      Serial.println(valor);

      mostrarTemperatura(valor);
      delay(500);
    }
    return;
  }

  //Modo con el Sensor
  float t = dht.readTemperature();
  
  if (isnan(t)) {
    uint8_t error[4] = {0x40, 0x40, 0x40, 0x40}; // ----
    display.setSegments(error);
    delay(1000);
    return;
  }

  mostrarTemperatura(t);
  delay(500);
}
