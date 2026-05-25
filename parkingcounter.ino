// ---------- 7 Segment Pins ----------

// Ones display (right)
int onesPins[] = {2, 3, 4, 5, 6, 7, 8};  
// a,b,c,d,e,f,g

// Tens display (left)
int tensPins[] = {9, 10, 11, 12, 13, A0, A1};
// a,b,c,d,e,f,g


// ---------- Ultrasonic Sensors ----------

// Entry sensor
int entryTrig = A2;
int entryEcho = A3;

// Exit sensor
int exitTrig = A4;
int exitEcho = A5;


// ---------- Counter ----------
int counter = 0;


// ---------- Distance Variables ----------
long duration;
int distance;


// ---------- Digits for Common Cathode ----------
byte digits[10][7] = {

  {1,1,1,1,1,1,0}, // 0
  {0,1,1,0,0,0,0}, // 1
  {1,1,0,1,1,0,1}, // 2
  {1,1,1,1,0,0,1}, // 3
  {0,1,1,0,0,1,1}, // 4
  {1,0,1,1,0,1,1}, // 5
  {1,0,1,1,1,1,1}, // 6
  {1,1,1,0,0,0,0}, // 7
  {1,1,1,1,1,1,1}, // 8
  {1,1,1,1,0,1,1}  // 9
};


void setup() {

  // 7-segment pins
  for (int i = 0; i < 7; i++) {
    pinMode(onesPins[i], OUTPUT);
    pinMode(tensPins[i], OUTPUT);
  }

  // Entry ultrasonic
  pinMode(entryTrig, OUTPUT);
  pinMode(entryEcho, INPUT);

  // Exit ultrasonic
  pinMode(exitTrig, OUTPUT);
  pinMode(exitEcho, INPUT);

  Serial.begin(9600);

  displayNumber(counter);
}


void loop() {

  // ---------- ENTRY ----------
  int entryDistance = getDistance(entryTrig, entryEcho);

  if (entryDistance > 0 && entryDistance < 10) {

    counter++;

    if (counter > 99) {
      counter = 99;
    }

    displayNumber(counter);

    Serial.print("Car Entered  Count = ");
    Serial.println(counter);

    delay(1000);
  }


  // ---------- EXIT ----------
  int exitDistance = getDistance(exitTrig, exitEcho);

  if (exitDistance > 0 && exitDistance < 10) {

    counter--;

    if (counter < 0) {
      counter = 0;
    }

    displayNumber(counter);

    Serial.print("Car Exited  Count = ");
    Serial.println(counter);

    delay(1000);
  }
}


// ---------- Function To Measure Distance ----------
int getDistance(int trigPin, int echoPin) {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);

  distance = duration * 0.034 / 2;

  return distance;
}


// ---------- Display One Digit ----------
void displayDigit(int digit, int pins[]) {

  for (int i = 0; i < 7; i++) {

    digitalWrite(pins[i], digits[digit][i]);
  }
}


// ---------- Display Full Number ----------
void displayNumber(int number) {

  int tens = number / 10;
  int ones = number % 10;

  displayDigit(tens, tensPins);
  displayDigit(ones, onesPins);
}