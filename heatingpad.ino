//#include <SPI.h>
//#include <Wire.h>

int sensorPin = 0;
//int FADESPEED = 8;
const int btnPin = 2;
boolean btnPressed = false;
int fetPin = 3;
int led1 = 5; //R
int led2 = 7; //G
int led3 = 6; //B
int mode;

//auto adjust temperature
int y0 = 254;
int y1 = 150;
int x0 = -10;
int x1 = 26;
int y = 0;

void setup()   {
  Serial.begin(9600);
  pinMode(btnPin, INPUT);
  pinMode(fetPin, OUTPUT);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  setColor(0, 128, 0); // blue
}

void loop()
{
  int reading = analogRead(sensorPin);
  // converting that reading to voltage, for 3.3v arduino use 3.3
  double voltage = reading * 3.3;
  voltage /= 1024.0;
  // print out the voltage
  //Serial.print(voltage); Serial.println(" volts");
  // now print out the temperature
  double temperatureC = (voltage - 0.5) * 100 ;

  //Increment mode on depress, unless mode = 3, then reset to 0
  if (btnPressed && digitalRead(btnPin) == LOW)
    mode = mode == 4 ? 0 : mode + 1;
  //Assign button state
  btnPressed = digitalRead(btnPin);
  switch (mode)
  {
    case 0:
      analogWrite(fetPin, 0); //off
      setColor(0, 128, 0); // blue
      break;
    case 1:
      analogWrite(fetPin, 150); //33% duty cycle
      setColor(127, 255, 212); // aqua marine
      break;
    case 2:
      analogWrite(fetPin, 200); //66% duty cycle
      setColor(255, 128, 114); // salmon
      break;
    case 3:
      analogWrite(fetPin, 255); //100% duty cycle
      setColor(255, 0, 0); // red
      break;
    case 4: //This is auto mode. The pad temperature changes according to the surrounding temperature.
      setColor(0, 0, 255); // lawn green
      y = y0 + (y1 - y0) * (temperatureC - x0) / (x1 - x0);
      analogWrite(fetPin, y); //100% duty cycle
      break;
  }
}

void setColor(int red, int green, int blue)
{
  analogWrite(led1, green);
  analogWrite(led2, blue);
  analogWrite(led3, red);
}

//void setColor(int red, int blue, int green)
//{
//  analogWrite(led1, red);
//  analogWrite(led2, green);
//  analogWrite(led3, blue);
//}

