#define CPR 10000.0
#define COUNTS_PER_DEGREE (CPR / 360.0)
#define DEG_TO_RAD 0.017453292519943295

const byte interruptPinA = 2;
const byte interruptPinB = 3;
const byte encoderPinZ = 18;  // Z (index)
volatile long EncoderCount = 0;
volatile unsigned long count = 0;
volatile unsigned long counter = 0;
unsigned long counter_prev = 0;
volatile long revolutionCount = 0;
volatile long long encoderValue = 0;
long   revs;
volatile int lastDirection = 0;         // +1 CW, -1 CCW
unsigned long t_prev = 0;
float Theta_prev = 0;
float dt = 0;
 
float RPM = 0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(interruptPinA, INPUT_PULLUP);
  pinMode(interruptPinB, INPUT_PULLUP);
  pinMode(encoderPinZ, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(interruptPinA), ISR_EncoderA, CHANGE);
  attachInterrupt(digitalPinToInterrupt(interruptPinB), ISR_EncoderB, CHANGE);
  attachInterrupt(digitalPinToInterrupt(18), indexPulse, RISING);

  cli();
  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1 = 0;
//  OCR1A = 12499; //Prescaler = 64 10 Hz 
  OCR1A = 2499;           // 100 Hz 
  TCCR1B |= (1 << WGM12);
  TCCR1B |= (1 << CS11 | 1 << CS10);
  TIMSK1 |= (1 << OCIE1A);
  sei();
 


 
}

void loop() {
  if (counter > counter_prev) {
  static unsigned long lastUpdate = 0;
 
  unsigned long t = millis();
 
  noInterrupts();
  count = EncoderCount;
  revs  = revolutionCount;
  interrupts();

  float angle = count / COUNTS_PER_DEGREE;
  int degree = ((int)round(angle) % 360 + 360) % 360;   // Wrap to 0–360
  float theta = (count / CPR) * 2.0 * PI;   // continuous angle
  float dt = t - t_prev; // dt in milliseconds
  RPM = (theta - Theta_prev) * 1000.0 / dt * 60.0 / (2.0 * PI);
  float angularVelocity = RPM * (2.0 * PI) / 60.0; // rad/s



  Serial.print("Degree: ");
  Serial.print(degree);
  Serial.print(" | Revolutions: ");
  Serial.println(revolutionCount);
  Serial.print("\t");
  Serial.print("angularVelocity:");
  Serial.println(angularVelocity);

  Theta_prev = theta;
  t_prev = t;
  lastUpdate = t;
  counter_prev = counter;
  }
}

ISR(TIMER1_COMPA_vect) {
  counter++;
  // Serial.print(count * 0.05); Serial.print(" \t");
}

void ISR_EncoderA() {
  bool PinB = digitalRead(interruptPinB);
  bool PinA = digitalRead(interruptPinA);

  if (PinB == LOW) {
    if (PinA == HIGH) {
      EncoderCount++;
      lastDirection = +1;   // CW
    }
    else {
      EncoderCount--;
      lastDirection = -1;   // CCW 
    }
  }

  else {
    if (PinA == HIGH) {
      EncoderCount--;
      lastDirection = -1;   // CCW 
    }
    else {
      EncoderCount++;
      lastDirection = +1;   // CW
    }
  }
}

void ISR_EncoderB() {
  bool PinB = digitalRead(interruptPinA);
  bool PinA = digitalRead(interruptPinB);

  if (PinA == LOW) {
    if (PinB == HIGH) {
      EncoderCount--;
    }
    else {
      EncoderCount++;
    }
  }

  else {
    if (PinB == HIGH) {
      EncoderCount++;
    }
    else {
      EncoderCount--;
    }
  }
}

void indexPulse() {
   
  Serial.println("INDEX PULSE DETECTED!");  
  if (lastDirection > 0) revolutionCount++;
  else if (lastDirection < 0) revolutionCount--;
}