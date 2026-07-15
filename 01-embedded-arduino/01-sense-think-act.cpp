
int pirsensor = 0;
int Ledoutput = 13;
int motiondetector = 2;

void setup()
{
    pinMode(13, OUTPUT);
    pinMode(2, INPUT);
  	Serial.begin(9600);
}

void loop()
{
    pirsensor = digitalRead(motiondetector);
  	int pir = digitalRead(motiondetector);
    if (pirsensor == HIGH)
    { 
        digitalWrite(Ledoutput, HIGH);
      Serial.println("infrared motion Sensor Activated");
      Serial.println(pir); // print value of the local int pir
    }
    else
    {
        digitalWrite(Ledoutput, LOW); // make the light dim
      	Serial.println("infrared motion Sensor Deactivated");
      	Serial.println(pir); // print value of the local int pir
    }

    delay(1000);
}

