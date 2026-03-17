#include <Servo.h>

class Control {
  private:
    int dist = 500;
    unsigned long start_time;
    unsigned long curr_time;
    bool is_reverse = false;
  public:
    bool is_launch() {
      this->curr_time = millis();
      bool within_dist = (this->dist > 2 && this->dist < 30);

      if (within_dist) {
          // If the timer isn't running yet, start it now
          if (this->start_time == 0) {
              this->start_time = this->curr_time;
          }
      } else {
          // If we lose sight of the wall, reset the timer to 'not running'
          this->start_time = 0;
      }

      // Check if we have been within distance for at least 4 seconds
      bool held_for_4s = (this->start_time > 0) && (this->curr_time - this->start_time > 4000);

      // Debugging
      if (this->start_time > 0) {
          Serial.print("Holding for: ");
          Serial.println(this->curr_time - this->start_time);
      }

      // Return true only if it's been held for 4s, not reversing, etc.
      return held_for_4s && !this->is_reverse;
    }

    void update_dist(int dist) {
      this->dist = dist;
    }

    bool get_is_reverse() {
      return this->is_reverse;
    }

    void set_reverse() {
      this->is_reverse = true;
    }
};

Servo servo;
const int TRIG_PIN = 13;
const int ECHO_PIN = 12;
const int MOTOR_PIN1 = 6; //left
const int MOTOR_PIN2 = 5; //right
const int SERVO_PIN = 9;
const int SECOND_MS = 1000;
const float SPEED_OF_SOUND = 0.0345;
const int FINAL_LAUNCH_ANGLE_DEG = 80;
Control* ctrl = new Control();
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
  Serial.println("loop!"); // Debug IO statement
  int dist_cm = calculate_dist(TRIG_PIN, ECHO_PIN, SPEED_OF_SOUND);
  Serial.println(dist_cm);
  ctrl->update_dist(dist_cm);

  if (ctrl->is_launch()) {
    ctrl->set_reverse();
    motor_stop(MOTOR_PIN1, MOTOR_PIN2);
    launch_ball(servo, FINAL_LAUNCH_ANGLE_DEG);
    delay(SECOND_MS);
    motor_reverse(MOTOR_PIN1, MOTOR_PIN2);
    delay(SECOND_MS / 10);
  } 
  if(ctrl->get_is_reverse()) {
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

