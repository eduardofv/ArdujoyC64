/*
Analog Joystick to C64 digital (Atari-like)

eduardofv
*/



#ifdef __AVR_ATtiny84__
  #define A_RX    PA1
  #define A_RY    PA2
  #define A_FIRE  PA3  
  //This 5 pins should align in the lower side of the chip
  #define JOY_UP    PB0
  #define JOY_DOWN  PB1
  #define JOY_LEFT  PB3
  #define JOY_RIGHT PB2
  #define JOY_FIRE  PA7
#elif defined(__AVR_ATmega328P__)
  #define A_RX    A0
  #define A_RY    A1
  #define A_FIRE  A2
  //This 5 pins should align in the upper part of the board
  #define JOY_UP    13
  #define JOY_DOWN  12
  #define JOY_LEFT  11
  #define JOY_RIGHT 10
  #define JOY_FIRE  9
#else
  #error "Unsupported board."
#endif

#define JOY_DIR_HIGH true
#define JOY_DIR_LOW false
#define HIGH_THRESHOLD 900
#define LOW_THRESHOLD 200


void setup() {
#ifdef __AVR_ATmega328P__
  Serial.begin(9600);
  Serial.println("x,y,f");
#endif  
  pinMode(JOY_UP, INPUT);
  pinMode(JOY_DOWN, INPUT);
  pinMode(JOY_LEFT, INPUT);
  pinMode(JOY_RIGHT, INPUT);
  pinMode(JOY_FIRE, INPUT);
}

void set_joystick(int joy, int a_val, bool dir) {
  bool trigger = (dir == JOY_DIR_HIGH ? a_val < HIGH_THRESHOLD : a_val > LOW_THRESHOLD);
  if(!trigger) {
    pinMode(joy, OUTPUT);
    digitalWrite(joy, 0);
#ifdef __AVR_ATmega328P__
    Serial.print(joy);
    Serial.print(",");
    Serial.print(a_val);
    Serial.print("  ");
#endif
  } else {
    pinMode(joy, INPUT); //set to high impedance
  }
}

void loop() {
  int rx = analogRead(A_RX);
  int ry = analogRead(A_RY);
  int rf = analogRead(A_FIRE);

/*
  Serial.print(rx);
  Serial.print(",");
  Serial.print(ry);
  Serial.print(",");
  Serial.println(rf);
*/

  set_joystick(JOY_UP, ry, JOY_DIR_HIGH);
  set_joystick(JOY_DOWN, ry, JOY_DIR_LOW);
  set_joystick(JOY_LEFT, rx, JOY_DIR_LOW);
  set_joystick(JOY_RIGHT, rx, JOY_DIR_HIGH);
#ifdef __AVR_ATmega328P__
  Serial.println();
 #endif
//  set_joystick(JOY_FIRE, rf, JOY_DIR_HIGH);  

/*
  bool up = ry < 900;
  bool down = ry > 200;
  bool left = rx > 200;
  bool right = rx < 900;
  bool fire = rf > 10;

  if(up){
  digitalWrite(JOY_UP, up);
  digitalWrite(JOY_DOWN, down);
  digitalWrite(JOY_LEFT, left);
  digitalWrite(JOY_RIGHT, right);
  digitalWrite(JOY_FIRE, fire);
*/  
  
/*
  digitalWrite(JOYUP, HIGH);   // turn the LED on (HIGH is the voltage level)
  delay(1000);                       // wait for a second
  digitalWrite(JOYUP, LOW);    // turn the LED off by making the voltage LOW
  delay(1000);                       // wait for a second
*/
}
