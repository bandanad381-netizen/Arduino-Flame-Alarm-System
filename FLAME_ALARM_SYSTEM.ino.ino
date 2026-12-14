#include<Wire.h>
#include<hd44780.h>
#include<hd44780ioclass/hd44780_I2Cexp.h>

#define FLAME_PIN 8
#define BUZZER_PIN 2
#define LED_PIN 13
#define RESET_BUTTON 6

hd44780_I2Cexp lcd;
bool alarmlatched = false;

void setup()
 {
   pinMode(FLAME_PIN,INPUT);
   pinMode(BUZZER_PIN,OUTPUT);
   pinMode(LED_PIN,OUTPUT);
   pinMode(RESET_BUTTON,INPUT);

   lcd.begin(16,2);
   lcd.backlight();

   lcd.setCursor(0,0);
   lcd.print("Flame");
   lcd.setCursor(0,1);
   lcd.print("System Ready");
   delay(2000);
   lcd.clear();

}

void loop() 
{
   int flameState = digitalRead(FLAME_PIN);
   int resetState = digitalRead(RESET_BUTTON);

   if(flameState == LOW)
   {
    alarmlatched = true;
   }

   if(resetState == LOW)
   {
    alarmlatched = false;
   }

   lcd.clear();

   if(alarmlatched)
   {
    lcd.setCursor(0,0);
    lcd.print("Flame Detected");
    lcd.setCursor(0,1);
    lcd.print("Reset Required");

    digitalWrite(BUZZER_PIN,HIGH);
    digitalWrite(LED_PIN,HIGH);
   }
    else 
    {
      lcd.setCursor(0,0);
      lcd.print("Status: ");
      lcd.setCursor(0,1);
      lcd.print("No Flame");

      digitalWrite(BUZZER_PIN,LOW);
      digitalWrite(LED_PIN,LOW);
    }

    delay(300);
}
