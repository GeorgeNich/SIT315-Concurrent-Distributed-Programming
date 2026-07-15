
int pirsensor = 0;

int alarmpin = 12;
int LEDoutput2 = 11;
int LEDoutput1 = 13;
int LEDoutput3 = 10;

int motiondetectorOne = 1;
int motiondetectorTwo = 2;
int motiondetectorThree = 3;

int motiononeState;
int motiontwoState;
int motionthreeState;



void setup()
{
    //OUTPUT PINS
    pinMode(alarmpin, OUTPUT);
    pinMode(LEDoutput1, OUTPUT);
    pinMode(LEDoutput2, OUTPUT);
  	pinMode(LEDoutput3, OUTPUT);

    // INPUT PINS
    pinMode(motiondetectorOne, INPUT_PULLUP);
    pinMode(motiondetectorTwo, INPUT_PULLUP);
    pinMode(motiondetectorThree, INPUT_PULLUP);

    //INITIAL STATE OF INPUT PINS
    motiononeState = digitalRead(motiondetectorOne);
    motiontwoState = digitalRead(motiondetectorTwo);
    motionthreeState = digitalRead(motiondetectorThree);


    noInterrupts();
  // configure PCIR for port D (Pin Change Interupt Register)
  PCICR |= B00000100; 
  //enable pin 1,2 and 3 for interupts on port D as follows
  PCMSK2 |= B0001110;



  /////////----TIMER SETUP AND INITIALISATION/////////////////////////////////
  ///////// TIMER REGISTERS TO 0\

  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1 = 0; 
  OCR1A = 15624;   
  TCCR1B |= (1 << WGM12);   
  TCCR1B |= (1 << CS12);     
  TIMSK1 |= (1 << OCIE1A);  

  interrupts();

  Serial.begin(9600);
}

void loop()
{
  digitalWrite(LEDoutput1, motiondetectorThree);   
  digitalWrite(LEDoutput2, motiondetectorOne);
  digitalWrite(alarmpin, motiondetectorTwo); 
}


ISR(TIMER1_COMPA_vect)
{
  digitalWrite(LEDoutput3, digitalRead(LEDoutput3)); 
  Serial.println("Timer triggered!");
}

ISR (PCINT2_vect) 
{
  motiononeState = PIND & B00000010;  // pin 1
  motiontwoState = PIND & B00000100;
  motionthreeState = PIND & B00001000;
  Serial.println("Port of D has been triggered!");
}


