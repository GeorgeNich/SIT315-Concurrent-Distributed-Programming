
int pirsensor = 0;
int LedD2output = 13;
int motiondetector = 2;

void setup()
{
    pinMode(LedD2output, OUTPUT);
    pinMode(motiondetector, INPUT);
    attachInterrupt(digitalPinToInterrupt(motiondetector), pirinternalinterput, CHANGE);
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

    delay(1000);
    
}