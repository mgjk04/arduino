#include <Servo.h>

//Constants
Servo servo;
enum class ENV_STAGE {
  PROD,
  DEV
};
const ENV_STAGE ENV = ENV_STAGE::DEV;
const int TRIG_PIN = 13;
const int ECHO_PIN = 12;
const int MOTOR_PIN1 = 6; //left
const int MOTOR_PIN2 = 5; //right
const int SERVO_PIN = 9;
const int SECOND_MS = 1000;
const float SPEED_OF_SOUND = 0.0345;
const int INIT_LAUNCH_ANGLE_DEG = 95;
const int FINAL_LAUNCH_ANGLE_DEG = 0;
const int HOLD_TIME_MS = 0.05 * SECOND_MS;
const int TRIGGER_DIST_L_BOUND_CM = 5;
const int TRIGGER_DIST_U_BOUND_CM = 23;

class Control {
  private:
    int dist_cm = 500;
    unsigned long start_time = 0;
    unsigned long curr_time = 0;
    bool is_reverse = false;
    bool is_begin_init = false; //not used
    bool is_begin_go = false; //not used
    const int HOLD_TIME_MS;
    const int TRIGGER_DIST_L_BOUND_CM;
    const int TRIGGER_DIST_U_BOUND_CM;
  public:
    Control(int hold_time_ms, int min_trig_dist, int max_trig_dist) : HOLD_TIME_MS(hold_time_ms), TRIGGER_DIST_L_BOUND_CM(min_trig_dist), TRIGGER_DIST_U_BOUND_CM(max_trig_dist) {}

    bool is_begin() {
      //part of pitstop, not being used
      bool within_dist = (this->dist_cm > this->TRIGGER_DIST_L_BOUND_CM && this->dist_cm < this->TRIGGER_DIST_U_BOUND_CM); 
      if (within_dist) {
        this->is_begin_init = true;
        return this->is_begin_go;
      }
      if (this->is_begin_init && !within_dist) {
        this->is_begin_go = true;
      }
      return this->is_begin_go;
    }

    bool is_armed() {
      //part of pitstop, not being used
  	  return this->is_begin_init;
    }

     bool is_launch_timer() {
      bool within_dist = (this->dist_cm > this->TRIGGER_DIST_L_BOUND_CM && this->dist_cm < this->TRIGGER_DIST_U_BOUND_CM);
      if(this->HOLD_TIME_MS > 0) {
        this->curr_time = millis();
        if (within_dist) {
            // setup timer
            if (this->start_time == 0) {
                this->start_time = this->curr_time;
            }
        } else {
            // else reset
            this->start_time = 0;
        }

        // Check if we within distance for at least HOLD_TIME_S seconds
        bool held_for_hold_time = (this->start_time > 0) && (this->curr_time - this->start_time >= this->HOLD_TIME_MS);

        // Debugging
        if (this->start_time > 0) {
            Serial.print("Holding for: ");
            Serial.println(this->curr_time - this->start_time);
        }

        // Return true only if it's been held for 4s, not reversing, etc.
        return held_for_hold_time && !this->is_reverse;
      }
      return within_dist && !this->is_reverse;
      
    }
    
    void update_dist_cm(int dist_cm) {
      this->dist_cm = dist_cm;
    }

    bool get_is_reverse() {
      return this->is_reverse;
    }

    void set_reverse() {
      this->is_reverse = true;
    }
};

class Motor {
  public:
    static void reverse(int motor_left_pin, int motor_right_pin) {
      digitalWrite(motor_left_pin, HIGH);
      digitalWrite(motor_right_pin, LOW);
    }

    static void forward(int motor_left_pin, int motor_right_pin) {
      digitalWrite(motor_left_pin, LOW);
      digitalWrite(motor_right_pin, HIGH);
    }

    static void stop(int motor_left_pin, int motor_right_pin) {
      digitalWrite(motor_left_pin, LOW);
      digitalWrite(motor_right_pin, LOW);
    }
};

class Launcher {
  public: 
    static void launch_ball(Servo &servo, int init_deg, int fin_deg) {
      servo.write(init_deg);
      delay(SECOND_MS);
      servo.write(fin_deg);
      delay(SECOND_MS);
      servo.write(init_deg);
      delay(SECOND_MS);
    }
    // //made specifically for tinkerCAD sims
    static void launch_ball_tinker(int init_deg, int fin_deg) {
      servo.write(init_deg);
      delay(200);
      for (int pos = init_deg; pos < fin_deg; pos++) {
        servo.write(pos);                 
        delay(5);                        
      }
      servo.write(init_deg);
      delay(200);
 }  
};

Control* ctrl = new Control(HOLD_TIME_MS, TRIGGER_DIST_L_BOUND_CM, TRIGGER_DIST_U_BOUND_CM);

void setup() {
  servo.attach(SERVO_PIN,650, 3600); //cycles per sec: 0, 180
  pinMode(MOTOR_PIN1, OUTPUT);
  pinMode(MOTOR_PIN2, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  digitalWrite(TRIG_PIN, LOW);
  pinMode(ECHO_PIN, INPUT);
  Serial.begin(9600);
  servo.write(INIT_LAUNCH_ANGLE_DEG);
  if (ENV == ENV_STAGE::DEV) Serial.println("setup complete!"); //Debug IO statement
  delay(5 * SECOND_MS); // 5 second till cycle start
}

void loop() {
  float dist_cm = calculate_dist(TRIG_PIN, ECHO_PIN, SPEED_OF_SOUND);
  ctrl->update_dist_cm(dist_cm); 
  Serial.println(dist_cm);
  //if (ENV == ENV_STAGE::DEV) Serial.println("loop!"); // Debug IO statement
  if (ctrl->is_launch_timer()) {
    ctrl->set_reverse();
    Serial.println("LAUNCH!");
    Motor::stop(MOTOR_PIN1, MOTOR_PIN2);
    Launcher::launch_ball(servo, INIT_LAUNCH_ANGLE_DEG, FINAL_LAUNCH_ANGLE_DEG);
    delay(SECOND_MS);
    Motor::reverse(MOTOR_PIN1, MOTOR_PIN2);
    delay(SECOND_MS);
  } 
  if(ctrl->get_is_reverse()) {
    Motor::reverse(MOTOR_PIN1, MOTOR_PIN2);
  } else {
    Motor::forward(MOTOR_PIN1, MOTOR_PIN2);
  }
  delay(SECOND_MS / 100);
}

float calculate_dist(int trig_pin, int echo_pin, float speed_of_sound) {
  digitalWrite(trig_pin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig_pin, LOW);
  int microsecs = pulseIn(echo_pin, HIGH);
  float dist_cm = microsecs * speed_of_sound / 2;
  return dist_cm < 0 ? 0 : dist_cm;
}







