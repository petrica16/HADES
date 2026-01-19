#include <IRremote.h>
#include <LiquidCrystal_I2C.h>
#include <Wire.h> 

int IR_PIN = 4;
#define LED1 2
#define LED2 3

#define ENA 5
#define IN1 A0  
#define IN2 7

#define IN3 9 
#define IN4 10
#define ENB 6


//Notele pentru pampampampam
#define NOTE_G4 392
#define NOTE_F4 349
#define NOTE_DS4 311 
#define NOTE_D4 294

int leftSpeed = 170;
int rightSpeed = 170;
const int bark = 8;
const int trigPin = 13;
const int echoPin = 12;
float distance, duration;
int flagDistanta = 0;

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(9600);
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(trigPin,OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(bark, OUTPUT);
  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);
  pinMode(ENA, OUTPUT); 
  pinMode(IN1, OUTPUT); 
  pinMode(IN2, OUTPUT); 
  pinMode(IN3, OUTPUT); 
  pinMode(IN4, OUTPUT); 
  pinMode(ENB, OUTPUT);
  lcd.init();
  lcd.backlight();
  Serial.begin(9600);
  lcd.setCursor(0, 0);
  lcd.print("Distance:");
  delay(1000);
}

void loop() {
  distance = distanceD();
    if(flagDistanta == 1)
    {
      if(distance < 10)
      {
        flagDistanta = 0;
        stop();
        canta();
      }
    }
  // lcd.setCursor(0,1);
  // lcd.print(distance);
  if (IrReceiver.decode()) {
    Serial.println(IrReceiver.decodedIRData.decodedRawData, HEX);
    uint32_t code=IrReceiver.decodedIRData.decodedRawData;
    IrReceiver.printIRResultShort(&Serial);
    Serial.print("CODE: 0x");
    Serial.println(code, HEX);

    digitalWrite(LED1, LOW);
    digitalWrite(LED2, LOW);
//in functie de butonul de pe telecomanda magica
    switch (code) {
      case 0xE916FF00:  // 0
        digitalWrite(LED1, HIGH);
        digitalWrite(LED2, LOW);
        delay(500);
        digitalWrite(LED1, LOW);
        digitalWrite(LED2, HIGH);
        delay(500);
        break;
      case 0xF30CFF00: //1
        flagDistanta = 1;
        forward();
        break;
      case 0xE718FF00: // 2
        forward();
        break;
      case 0xA15EFF00: //3
        canta();
        break;
      case 0xF708FF00: //4
        left();
        break;
      case 0xA55AFF00: //6
        right();
        break;
      case 0xAD52FF00: //8
        backward();
        break;
      case 0xE31CFF00: //5
        stop();
        break;
      case 0xBD42FF00: // 7 
        
        int timpTwist = 300; 
        int timpPauza = 150; 

        right(); 
        delay(timpTwist); 
        stop();  
        delay(timpPauza);
        left();  
        delay(timpTwist); 
        stop();  
        delay(timpPauza);


        right(); 
        delay(timpTwist); 
        stop();  
        delay(timpPauza);
        left();  
        delay(timpTwist); 
        stop();  
        delay(timpPauza);

        left();  
        delay(timpTwist); 
        stop();  
        delay(timpPauza);
        right(); 
        delay(timpTwist); 
        stop();  
        delay(timpPauza);


        left();  
        delay(timpTwist);
        stop();  
        delay(timpPauza);
        right(); 
        delay(timpTwist); 
        stop();  
        delay(timpPauza);

        forward(); 
        delay(500); 
        stop(); 
        delay(200);

        backward(); 
        delay(500); 
        stop(); 
        delay(200);


        forward();
        delay(200); 
        stop(); 
        delay(100);
        forward(); 
        delay(200); 
        stop(); 
        delay(100);
        forward(); 
        delay(200); 
        stop(); 
        delay(100);
        
        break;
      default:
        Serial.println("Unknown code");
        break;
    }
    IrReceiver.resume();  
  }
}

int distanceD()
{
  digitalWrite(trigPin,LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  //numara timpul cat dureaza unda sa faca dus intors ca liliecii
  duration=pulseIn(echoPin,HIGH);
  //ne bazam pe viteza sunetului
  float dist=(duration*.0343)/2;
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Distance:");
  lcd.setCursor(0, 1);
  lcd.print(dist);
  //delay(100);
  return dist;
}


void emitTone(int pin, int frequency, int duration) {
  long period = 1000000L / frequency;
  long pulse = period / 2;
  long endTime = millis() + duration;
  
  while(millis() < endTime) {
    digitalWrite(pin, HIGH);
    delayMicroseconds(pulse);
    digitalWrite(pin, LOW);
    delayMicroseconds(pulse);
  }
}

void canta(){
  int optime = 200;     
  int intreaga = 800;


  emitTone(bark, NOTE_G4, optime); 
  delay(50);
  emitTone(bark, NOTE_G4, optime); 
  delay(50);
  emitTone(bark, NOTE_G4, optime); 
  delay(50);
  emitTone(bark, NOTE_DS4, intreaga); 
  delay(50);

  emitTone(bark, NOTE_F4, optime); 
  delay(50);
  emitTone(bark, NOTE_F4, optime); 
  delay(50);
  emitTone(bark, NOTE_F4, optime); 
  delay(50);
  emitTone(bark, NOTE_D4, intreaga); 
  delay(50);
}

void backward() {
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  analogWrite(ENB, leftSpeed);
  analogWrite(ENA, rightSpeed);
}

void forward() {
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENB, leftSpeed);
  analogWrite(ENA, rightSpeed);
}

void left() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, rightSpeed);
  analogWrite(ENB, leftSpeed);
}

void right() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, rightSpeed);
  analogWrite(ENB, leftSpeed);
}

void stop() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}
