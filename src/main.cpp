/*#include <Arduino.h>
#include <Bounce2.h>

#define led 26

Bounce botao = Bounce();

bool piscaLed;
bool estatual;
bool estant;
bool estled;
bool estadoB;
unsigned long tempoAntes;
void setup() {
 Serial.begin(9600);
 pinMode(led, OUTPUT);
  botao.attach(25, INPUT_PULLUP);
}

void loop() {
  botao.update();
  estadoB = botao.read();
  Serial.println(estadoB);
  if (botao.fell())
  {
    estled = !estled;
    piscaLed = false;
  }
  if(estadoB == 0 && botao.currentDuration() >= 2000)
  {
    piscaLed = true;
  }
  if (piscaLed)
  {
    if (millis() - tempoAntes >= 500)
    {
      estled = !estled;
      tempoAntes = millis();
    }
  }
  digitalWrite(led, estled);
  delay(50);
}*/
#include <Arduino.h> 
#include <LiquidCrystal_I2C.h>
#include <Wire.h> 
#include <Bounce2.h> 

LiquidCrystal_I2C lcd(0x27,20,4);

#define led 26
#define botaoPin 25
#define botao 0
int contador = 0;

Bounce botaopi = Bounce();
Bounce Botao = Bounce();
void setup() {
Serial.begin(9600);
lcd.init();
lcd.backlight();

 pinMode(led, OUTPUT);
 botaopi.attach(botao, INPUT_PULLUP);
 Botao.attach(botaoPin, INPUT_PULLUP);

}

void loop() {
  botaopi.update();
  Botao.update();
  if (botaopi.fell() && contador < 100)
  {
    contador +=10;
  }
  if (Botao.fell() && contador > 0)
  {
    contador -= 10;
  }
  int valorRemap = map(contador, 0, 100, 0, 255);
  analogWrite(led, valorRemap);
  lcd.setCursor(0,0);
  lcd.print("Nivel: ");
  lcd.print(contador);
  lcd.print("% ");

  if(contador < 10){
    lcd.setCursor(9, 0);
    lcd.print(" ");
  }
  delay(50);
}
