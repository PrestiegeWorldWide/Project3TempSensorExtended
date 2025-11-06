#include <Arduino.h>
#include <DHT.h>
#include <LiquidCrystal.h>

#define DHTPIN 5
#define DHTTYPE DHT22 

bool buzzerEnable = true;

DHT dht(5, DHT22); //creates new instance of dht class on pin 5

LiquidCrystal lcd(13, 12, 8, 9, 10, 11); //rs, enable, d4, d5, d6, d7

void buzzerActivate() {
  if (buzzerEnable == true) {
    tone(6, 1000);
  }
}

void buzzerDeactivate() {
  noTone(6);
}

void buzzerControl(int seconds) {
  if (digitalRead(7) == HIGH) {
    int buzzIncrement = 0;
    do {
      buzzIncrement++;
      delay(1000);
    } while (digitalRead(7) == HIGH && buzzIncrement < seconds);

    if (buzzIncrement >= seconds) {
      if (buzzerEnable == true) {
        buzzerEnable = false;
        buzzerDeactivate();
        lcd.clear();
        lcd.print("Buzzer disabled");
        Serial.print("The buzzer is disabled\n");
        buzzerActivate();
        delay(1000);
        buzzerDeactivate();
        delay(1000);
        lcd.clear();
      } else { 
        buzzerEnable = true; 
        lcd.clear();
        lcd.print("Buzzer enabled");
        Serial.print("The buzzer is enabled\n");
        buzzerActivate();
        delay(2000);
        buzzerDeactivate();
        lcd.clear();
      }
    }
  }
}


void tempStatusSet(float pinreadout, bool overide=false) {
  if (pinreadout >= 75 || overide == true) { //75 or above red and buzzer
    digitalWrite(4, HIGH);
    digitalWrite(3, LOW);
    digitalWrite(2, LOW);
    buzzerActivate();

  } else if (pinreadout < 70) { //under 70 yellow light between
    digitalWrite(3, HIGH);
    digitalWrite(4, LOW);
    digitalWrite(2, LOW);
    buzzerDeactivate();

  } else { //between is green
    digitalWrite(2, HIGH);
    digitalWrite(4, LOW);
    digitalWrite(3, LOW);
    buzzerDeactivate();
  };
}

void setup() {
  Serial.begin(9600); //set serial buad rate
  dht.begin();        //initialize serial
  lcd.begin(16, 2); //columns, rows
  pinMode(2, OUTPUT); //green light 
  pinMode(3, OUTPUT); //yellow light
  pinMode(4, OUTPUT); //red light 
  pinMode(6, OUTPUT); //piezzo buzzer
  pinMode(7, INPUT); //push button
}

//main loop 
void loop() {
  float temperature = dht.readTemperature(true); //temp floating point variable
  float humidity = dht.readHumidity(); //humidity floating point variable
  int buttonState = digitalRead(7);
  //int buttonState = digitalRead(7); //is button high or low value
  Serial.print("The current temperature is: " + String(temperature) + " degrees ferinheight.\n");
  Serial.print(" The current humidity is: " + String(humidity) + " %.\n");
  Serial.print("Buzzer is set to " + String(buzzerEnable) + " Status.\n");
  Serial.print("Button state" + String(buttonState) + "\n");
  //this section prints to lcd
  lcd.print("Temperature: ");
  lcd.setCursor(0, 1);
  lcd.print(String(temperature) + " F");
  delay(3000);
  lcd.clear();
  lcd.print("Humidity: ");
  lcd.setCursor(0, 1);
  lcd.print(String(humidity) + " %");
  delay(3000);
  lcd.clear();

  tempStatusSet(temperature);
  buzzerControl(3);
  //buzzerDeactivate();
}