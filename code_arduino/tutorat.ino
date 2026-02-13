#include <Arduino.h>
#include <WiFi.h>
#include <Firebase_ESP_Client.h>
#include "addons/RTDBHelper.h"
#include <SPI.h>
#include <MFRC522.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

Servo servo, servo2;

#ifndef STASSID
#define STASSID "OUIK"
#define STAPSK "@Djegui2023"
#endif

#define SS_PIN 5
#define RST_PIN 4
MFRC522 mfrc522(SS_PIN, RST_PIN);
int lcdColumns = 16;
int lcdRows = 2;
LiquidCrystal_I2C lcd(0x27, lcdColumns, lcdRows); 

const char* ssid = STASSID;
const char* password = STAPSK;

#define API_KEY "AIzaSyA240XxLIWD9Ga_a48FhxIFQ8cA3cXd2FE"
#define DATABASE_URL "tutorat-71168-default-rtdb.firebaseio.com" 

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

unsigned long sendDataPrevMillis = 0;
const long intervalMillis = 3000;
int amount;
int readsuccess;
byte readcard[4];
char str[32] = "";
String cardNumber ;
String staticText = "EPAC / GE5";
String insert = "VEUILLEZ INSERER VOTRE CARTE !!!";
String successful = "CARTE INSEREE AVEC SUCCES !!!";
String transaction = "TRANSACTION EN COURS. VEUILLEZ PATIENTER !!!";
String thanks = "MERCI D'AVOIR UTILISE NOS SERVICES !!!";
int number = 0;

void connect()
{
  WiFi.begin(STASSID, STAPSK);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED)
  {
    Serial.print(".");
    delay(300);
  }
  if (WiFi.status() == WL_CONNECTED)
  {
    Serial.println();
    Serial.print("Connected with IP : ");
    Serial.println(WiFi.localIP());
    Serial.println();
    Serial.printf("Firebase Client v%s\n\n", FIREBASE_CLIENT_VERSION);
    config.database_url = DATABASE_URL;
    config.api_key = API_KEY;
    config.signer.test_mode = true;
    Firebase.reconnectWiFi(true);
    Firebase.begin(&config, &auth);
  }
  else
  {
    Serial.println();
    Serial.print("Unable to connect to network");
  }
}

void scrollText(int lcdColumns, int row, String message, int delayTime) 
{
  for (int i=0; i < lcdColumns; i++) 
  {
    message = " " + message;  
  } 
  message = message + " "; 
  for (int pos = 0; pos < message.length(); pos++) 
  {
    lcd.setCursor(0, row);
    lcd.print(message.substring(pos, pos + lcdColumns));
    delay(delayTime);
  }
}

int getid()
{  
  if(!mfrc522.PICC_IsNewCardPresent())
  {
    return 0;
  }
  if(!mfrc522.PICC_ReadCardSerial())
  {
    return 0;
  }
  
  for(int i=0;i<4;i++)
  {
    readcard[i]=mfrc522.uid.uidByte[i]; //storing the UID of the tag in readcard
    array_to_string(readcard, 4, str);
    cardNumber = str;
  }
  mfrc522.PICC_HaltA();
  return 1;
}

void array_to_string(byte array[], unsigned int len, char buffer[])
{
    for (unsigned int i = 0; i < len; i++)
    {
        byte nib1 = (array[i] >> 4) & 0x0F;
        byte nib2 = (array[i] >> 0) & 0x0F;
        buffer[i*2+0] = nib1  < 0xA ? '0' + nib1  : 'A' + nib1  - 0xA;
        buffer[i*2+1] = nib2  < 0xA ? '0' + nib2  : 'A' + nib2  - 0xA;
    }
    buffer[len*2] = '\0';
}

void Propulsion(int angleServo, int angleServo2)
{
  servo.write(angleServo);
  servo2.write(angleServo2);
}

void outCash ()
{
   for (int j = 0; j<3; j++)
 {
      Propulsion(0, 175);
      delay(500);
      for(int i = 0; i<95; i+=5)
      {
        Propulsion(i, 175-(1.944*i));
        delay(200);
      }
      delay(200);
 }
}


void setup()
{
  Serial.begin(9600);
  connect();
  SPI.begin(); // Init SPI bus
  mfrc522.PCD_Init(); // Init MFRC522 
  lcd.init();
  lcd.backlight();
  servo.attach(25);
  servo2.attach(26);
}


void loop()
{
  lcd.setCursor(2, 0);
  lcd.print(staticText);
  scrollText(16, 1, insert, 300);
  
  readsuccess = getid();
  if(readsuccess)
  {
      Serial.println(cardNumber);
      Serial.println("");   
      lcd.clear();
      lcd.setCursor(2, 0);
      lcd.print(staticText);
      scrollText(16, 1, successful, 300); 
  }
  
  if (Firebase.ready() && (millis() - sendDataPrevMillis > intervalMillis || sendDataPrevMillis == 0)) 
  {
    sendDataPrevMillis = millis();
    Serial.println();
    Serial.println("---------------Get Data");
    if (Firebase.RTDB.getInt(&fbdo, "/transaction/" + cardNumber));
    {
      lcd.clear();
      lcd.setCursor(2, 0);
      lcd.print(staticText);
      scrollText(16, 1, transaction, 300);
      if (fbdo.dataType() == "int") 
      {
        amount = fbdo.intData();
        number = amount / 10000;
        Serial.println(amount);
        for (int k = 0; k<number; k++)
        {
          outCash ();
          delay(200);
        }
        Propulsion (0, 0);
        lcd.clear();
        lcd.setCursor(2, 0);
        lcd.print(staticText);
        scrollText(16, 1, thanks, 300); 
      }
      else 
      {
        Serial.println(fbdo.errorReason());
      }
    }
    Serial.println("---------------");
  }
}
