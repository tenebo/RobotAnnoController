#include <AccelStepper.h>

class Joint {
  private:
    float _ratio;
    int _steps_per_rev;
    float _max_speed;
    float _accel;
    AccelStepper _stepper;
    float _lower_bound;
    float _upper_bound;

  public:
    Joint(int dirPin, int stepPin, int steps_per_rev, float ratio, float max_speed, float accel, float lower_bound, float upper_bound)
    {
      _stepper = AccelStepper(AccelStepper::DRIVER, dirPin, stepPin);
      _ratio = ratio;
      _steps_per_rev = steps_per_rev;

      _max_speed = max_speed * _ratio * _steps_per_rev / (2*PI);
      _stepper.setMaxSpeed(_max_speed);

      _accel = accel * _ratio * _steps_per_rev / (2*PI);
      _stepper.setAcceleration(_accel);

      _stepper.setCurrentPosition(0);

      _lower_bound = lower_bound * _ratio * _steps_per_rev / (2*PI);
      _upper_bound = upper_bound * _ratio * _steps_per_rev / (2*PI);
    }


    void setMaxSpeed(float max_speed)
    {
      _max_speed = max_speed * _ratio * _steps_per_rev / (2*PI);
      _stepper.setMaxSpeed(_max_speed);
    }
    void setAcceleration(float accel)
    {
      _accel = accel * _ratio * _steps_per_rev / (2*PI);
      _stepper.setAcceleration(_accel);
    }
    void reset()
    {
      _stepper.setCurrentPosition(0);
    }
    float getPosition()
    {
      return _stepper.currentPosition() * (2*PI) / (_ratio * _steps_per_rev);
    }
    void moveTo(float pos)
    {
      long target_pos = static_cast<long>(pos * _ratio * _steps_per_rev / (2*PI));
      // if(target_pos > _upper_bound) {target_pos = _upper_bound;}
      // if(target_pos < _lower_bound) {target_pos = _lower_bound;}
      _stepper.moveTo(target_pos);
    }
    void move(float rel_pos)
    {
      long target_pos = static_cast<long>((rel_pos + getPosition()) * _ratio * _steps_per_rev / (2*PI));
      // if(target_pos > _upper_bound) {target_pos = _upper_bound;}
      // if(target_pos < _lower_bound) {target_pos = _lower_bound;}
      _stepper.moveTo(target_pos);
      // Serial.println("Moved");
    }
    void run()
    {
      // Serial.println("Pre_run");
      if(_stepper.distanceToGo() == 0)
      {
        moveTo(-getPosition());
      }
      _stepper.run();
      // Serial.println("Post_run");
    }
  
};


Joint joints[6] = {
  Joint(2, 3, 1600, 14.0, PI, PI/4, -PI/2, PI/2),     //Wrist Pitch
  Joint(4, 5, 1600, 16.0, PI, PI/4, -PI/2, PI/2),     //Wrist Roll
  Joint(6, 7, 1600, 12.0, PI/2, PI/8, -PI/2, PI/2),     //Elbow
  Joint(8, 9, 3200, 15, PI/2, PI/8, -PI/2, PI/2),     //Shoulder
  Joint(10, 11, 3200, 6.75, PI/2, PI/8, -PI/2, PI/2),   //Base 108
  Joint(14, 15, 1600, 5.0, 4*PI, PI/4, -PI/2, PI/2)    //End Effector
};

const int keyPin = A15;


// AccelStepper stepper1(AccelStepper::DRIVER, 14, 15);

void setup() {
  // Serial.begin(115200);
  // Serial.println("Hey");
  // joints[0].stepper.moveTo(400);

  pinMode(keyPin, INPUT);

  while(digitalRead(keyPin) == 0) {};
  // Serial.println("Bingus");

  for(int i = 0; i < 6; i++)
  {
    joints[i].reset();
  }
  joints[0].moveTo(PI/4);
  joints[1].moveTo(PI);
  joints[2].moveTo(PI/4);
  joints[3].moveTo(PI/4);
  joints[4].moveTo(PI);
  joints[5].moveTo(2*PI);


}

void loop() {

  

  for(int i = 0; i < 6; i++)
  {
    joints[i].run();
  }

}