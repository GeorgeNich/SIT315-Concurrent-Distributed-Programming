
int pirsensor = 0;
int LedD2output = 13;
int motiondetector = 2;
int alarmpin = 12;
int motiondetector2 = 3;

void setup()
{
    pinMode(alarmpin, OUTPUT);
    pinMode(LedD2output, OUTPUT);
    pinMode(motiondetector, INPUT);
    pinMode(motiondetector2, INPUT);

    attachInterrupt(digitalPinToInterrupt(motiondetector), pirinternalinterput, CHANGE);
    attachInterrupt(digitalPinToInterrupt(motiondetector2), piralarmcombo, CHANGE);

    Serial.begin(9600);
}

void loop()
{
  
}

void pirinternalinterput(){

  pirsensor = digitalRead(motiondetector);
    int pir = digitalRead(motiondetector);
    if (pirsensor == HIGH)
    { 
        digitalWrite(LedD2output, HIGH);
      Serial.println("Motion Sensor Activated");
      Serial.println(pir);
    }
    else
    {
        digitalWrite(LedD2output, LOW);
        Serial.println("Motion Sensor Deactivated");
        Serial.println(pir);
    }

    delay(5000);
    
}

void piralarmcombo(){
    pirsensor = digitalRead(motiondetector2);
    int pir = digitalRead(motiondetector2);
    if (pirsensor == HIGH)
    { 
        digitalWrite(alarmpin, HIGH);
        tone(alarmpin, 1000, 500);
      Serial.println("Motion Sensor and alarm Activated");
      Serial.println(pir);
    }
    else
    {
        digitalWrite(alarmpin, LOW);
        Serial.println("Motion Sensor and Alarm Deactivated");
        Serial.println(pir);
    }

    delay(5000);
}