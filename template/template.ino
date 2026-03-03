#include <Servo.h>
Servo servo;
const int TRIG_PIN = 13;
const int ECHO_PIN = 12;
const int MOTOR_PIN1 = 6; //left
const int MOTOR_PIN2 = 5; //right
const int SERVO_PIN = 9;
const int SECOND_MS = 1000;
const float SPEED_OF_SOUND = 0.0345;
const int FINAL_LAUNCH_ANGLE_DEG = 80;
int wall_cnt = 0; //global var to keep track of wall count



void setup() {
  servo.attach(SERVO_PIN, 300, 2700); //cycles per sec: 0, 180
  pinMode(MOTOR_PIN1, OUTPUT);
  pinMode(MOTOR_PIN2, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  digitalWrite(TRIG_PIN, LOW);
  pinMode(ECHO_PIN, INPUT);
  Serial.begin(9600);
  Serial.println("setup complete!"); //Debug IO statement
}

void loop() {
  bool IS_REVERSE = wall_cnt > 3; //reverse is defined as seeing wall more than 3 times
  bool IS_LAUNCH = wall_cnt == 3;
  Serial.println("loop!"); // Debug IO statement
  int dist_cm = calculate_dist(TRIG_PIN, ECHO_PIN, SPEED_OF_SOUND);
  Serial.println(dist_cm);

  if ( 2 < dist_cm && dist_cm < 30 && !IS_REVERSE ) {
   ++wall_cnt; // TODO: incr abstsraction lvl later
    Serial.print("WALL CNT: ");
    Serial.println(wall_cnt);
  }
  if (IS_LAUNCH) {
    motor_stop(MOTOR_PIN1, MOTOR_PIN2);
    //do something
    launch_ball(servo, FINAL_LAUNCH_ANGLE_DEG);
    delay(SECOND_MS);
    // toggle_reverse_state();
    motor_reverse(MOTOR_PIN1, MOTOR_PIN2);
    delay(SECOND_MS / 10);
    ++wall_cnt;
  } 
  if(IS_REVERSE) {
    motor_reverse(MOTOR_PIN1, MOTOR_PIN2);
  } else {
    motor_forward(MOTOR_PIN1, MOTOR_PIN2);
  }
  delay(SECOND_MS / 100);
}

float calculate_dist(int trig_pin, int echo_pin, float speed_of_sound) {
  digitalWrite(trig_pin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig_pin, LOW);
  int microsecs = pulseIn(echo_pin, HIGH);
  float dist_cm = microsecs * speed_of_sound / 2;
  return dist_cm;
}

//reverse
// void toggle_reverse_state(){
//   IS_REVERSE = true;
// }

void motor_reverse(int motor_left_pin, int motor_right_pin) {
  digitalWrite(motor_left_pin, HIGH);
  digitalWrite(motor_right_pin, LOW);
}

void motor_forward(int motor_left_pin, int motor_right_pin) {
  digitalWrite(motor_left_pin, LOW);
  digitalWrite(motor_right_pin, HIGH);
}

void motor_stop(int motor_left_pin, int motor_right_pin) {
  digitalWrite(motor_left_pin, LOW);
  digitalWrite(motor_right_pin, LOW);
}

//made specifically for tinkerCAD sims
void launch_ball_tinker(int deg) {
  servo.write(deg);
}

void launch_ball(Servo &servo, int deg) {
  servo.write(deg);
}