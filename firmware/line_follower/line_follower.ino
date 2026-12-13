// 5 IR sensor line follower, Arduino UNO + L298N (ENA/ENB jumpers ON)
// Speed is set by PWM on the motor input pins.
// Black line on white floor. Stops if the line is lost for too long.
// Smoother steering: the inside wheel slows down instead of stopping.

// ---------- Sensor pins (left to right) ----------
const int S0 = 10; // far left
const int S1 = 11; // left
const int S2 = 12; // center
const int S3 = 13; // right
const int S4 = 8; // far right

// ---------- Motor pins (all PWM) ----------
// Left motor is on L298N OUT3/OUT4, right motor is on OUT1/OUT2.
// The names below are the code's own, not the L298N labels.
const int IN1 = 6; // left motor, first pin
const int IN2 = 9; // left motor, second pin (forward)
const int IN3 = 3; // right motor, first pin
const int IN4 = 5; // right motor, second pin (forward)

// Value the sensor gives when it sees the black line.
// Your sensors give LOW on black. If the car runs away from the line,
// change this to HIGH.
const int LINE = LOW;

const int SPEED = 100; // straight driving (0-255)
const int SLIGHT_SLOW = 85; // inside wheel speed for a small offset
const int GENTLE_SLOW = 77; // inside wheel speed for a bigger offset
const int TURN_SPEED = 90; // spins on the spot (0-255)
const int LOST_TIME = 800; // ms to search for a lost line before stopping

int lastDir = 0; // -1 = line last seen on left, 1 = on right
unsigned long lostStart = 0; // when the line was lost (0 = not lost)

// ---------- Left motor ----------
void leftForward(int s) { 
  analogWrite(IN1, 0); 
  analogWrite(IN2, s); 
  }
void leftBackward(int s) { 
  analogWrite(IN1, s); 
  analogWrite(IN2, 0); 
  }
void leftStop() { 
  analogWrite(IN1, 0); 
  analogWrite(IN2, 0); 
  }

// ---------- Right motor ----------
void rightForward(int s) {
   analogWrite(IN3, 0); 
   analogWrite(IN4, s); 
   }
void rightBackward(int s) { 
  analogWrite(IN3, s);
  analogWrite(IN4, 0);
  }
void rightStop() { 
  analogWrite(IN3, 0);
   analogWrite(IN4, 0);
    }

// ---------- Car movements ----------
void goForward() {
   leftForward(SPEED);        
   rightForward(SPEED);        
   }
void slightLeft() { 
  leftForward(SLIGHT_SLOW);  
  rightForward(SPEED);        
  }
void slightRight() { 
  leftForward(SPEED);        
  rightForward(SLIGHT_SLOW);  
  }
void gentleLeft() { 
  leftForward(GENTLE_SLOW);  
  rightForward(SPEED);        
  }
void gentleRight() { 
  leftForward(SPEED);        
  rightForward(GENTLE_SLOW);  
  }
void sharpLeft() { 
  leftBackward(TURN_SPEED);  
  rightForward(TURN_SPEED);   
  }
void sharpRight() { 
  leftForward(TURN_SPEED);   
  rightBackward(TURN_SPEED);  
  }
void stopAll() { 
  leftStop();                
  rightStop();                
  }

void setup() {
  pinMode(S0, INPUT); 
  pinMode(S1, INPUT); 
  pinMode(S2, INPUT);
  pinMode(S3, INPUT); 
  pinMode(S4, INPUT);
  pinMode(IN1, OUTPUT); 
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); 
  pinMode(IN4, OUTPUT);
  stopAll();
  delay(1000);
}

void loop() {
  // 1 = sensor is on the line
  int a = (digitalRead(S0) == LINE);
  int b = (digitalRead(S1) == LINE);
  int c = (digitalRead(S2) == LINE);
  int d = (digitalRead(S3) == LINE);
  int e = (digitalRead(S4) == LINE);

  // Pack the 5 sensors into one number, e.g. 01100 -> 0b01100
  int pattern = (a << 4) | (b << 3) | (c << 2) | (d << 1) | e;

  if (pattern != 0b00000) lostStart = 0; // line seen again, reset the timer

  switch (pattern) {

    // ----- Straight -----
    case 0b00100:
      goForward();
      break;

    // ----- Small offset to the left -----
    case 0b01100:
      slightLeft();
      lastDir = -1;
      break;

    // ----- Bigger offset to the left -----
    case 0b01000:
      gentleLeft();
      lastDir = -1;
      break;

    // ----- Small offset to the right -----
    case 0b00110:
      slightRight();
      lastDir = 1;
      break;

    // ----- Bigger offset to the right -----
    case 0b00010:
      gentleRight();
      lastDir = 1;
      break;

    // ----- Sharp left: 90 degree turns and steep angles -----
    case 0b11000:
    case 0b11100:
    case 0b11110:
    case 0b10000:
    case 0b10100:
      sharpLeft();
      lastDir = -1;
      break;

    // ----- Sharp right: 90 degree turns and steep angles -----
    case 0b00011:
    case 0b00111:
    case 0b01111:
    case 0b00001:
    case 0b00101:
      sharpRight();
      lastDir = 1;
      break;

    // ----- All black: keep going (no finish box on your track) -----
    case 0b11111:
      goForward();
      break;

    // ----- All white: search toward the last seen side, then stop -----
    case 0b00000:
      if (lostStart == 0) lostStart = millis();
      if (millis() - lostStart > LOST_TIME) stopAll(); // lost too long: stop
      else if (lastDir == -1) sharpLeft(); // otherwise search
      else if (lastDir == 1) sharpRight();
      else stopAll(); // no history yet
      break;

    // ----- Any other odd pattern: keep going -----
    default:
      goForward();
      break;
  }

  delay(5);
}
