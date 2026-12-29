#include <math.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver PWM_left(0x40); //vedere din fata(cum te uiti la hexapod)
Adafruit_PWMServoDriver PWM_right(0x41); //vedere din fata(cum te uiti la hexapod)

//pentru PCA_right
int chRightLeg1_Hip=0;
int chRightLeg1_Knee=1;
int chRightLeg1_Foot=2;
int chRightLeg2_Hip=4;
int chRightLeg2_Knee=5;
int chRightLeg2_Foot=6;
int chRightLeg3_Hip=8;
int chRightLeg3_Knee=9;
int chRightLeg3_Foot=10;

//pentru PCA_left
int chLeftLeg1_Hip=0;
int chLeftLeg1_Knee=1;
int chLeftLeg1_Foot=2;
int chLeftLeg2_Hip=4;
int chLeftLeg2_Knee=5;
int chLeftLeg2_Foot=6;
int chLeftLeg3_Hip=8;
int chLeftLeg3_Knee=9;
int chLeftLeg3_Foot=10;

float Thigh_length=47;
float Foot_length=43;

const float rad_to_degree=180.0/PI;

struct HipState
{
  float angle;
  int direction;
  unsigned long LastUpdate;
};

HipState hip[6]= // from 0 to 5
{
  {90,1,0}, //foot 1-left  0
  {90,-1,0}, //foot 2-left  1
  {90,1,0}, //foot 3-left  2
  {90,-1,0}, //foot 1-right  3
  {90,1,0}, //foot 2-right  4
  {90,-1,0} //foot 3-right  5
};

void SetAngle(Adafruit_PWMServoDriver &pwm, int channel, float angle) //for hip and knee
{
  angle=constrain(angle, 0, 180);
  int pulse=1000+(angle/180)*1500; //modificam in functie de motor: 1500 intervalul pulsului in microsecunde
  pwm.writeMicroseconds(channel, pulse);
}

struct FootCal
{
  int horizontal; //puls cu piciorul drept
  int vertical;  //puls cu piciorul indoit la 90 grade
};

FootCal calRight[3]={{700,1750},  {500,1500},  {700,1750}};
FootCal calLeft[3]= {{2300,1400}, {2500,1400}, {2500,1600}};

void SetFoot(Adafruit_PWMServoDriver &pwm, int channel, float indoire)
{
  int i=channel/4; //canal 2->0, 6->1, 10->2
  FootCal c=calLeft[i];
  if(&pwm==&PWM_right)
  {
    c=calRight[i];
  }
  indoire=constrain(indoire, 0, 90);
  int pulse=c.horizontal+(indoire/90)*(c.vertical-c.horizontal);
  pwm.writeMicroseconds(channel, pulse);
}

void MoveHip(Adafruit_PWMServoDriver &pwm, int channel, HipState &hip)
{
  if(millis()-hip.LastUpdate>=15)
  {
    hip.LastUpdate=millis();
    hip.angle=hip.angle+hip.direction;
    if(hip.angle>=135)
    {
      hip.angle=135;
      hip.direction=-1;
    }
    else if(hip.angle<=45)
    {
      hip.angle=45;
      hip.direction=1;
    }
    SetAngle(pwm, channel, hip.angle);
  }
}

void Position1(Adafruit_PWMServoDriver &pwm, int chKnee, int chFoot) //position 1 for left legs, touching ground
{
  float Va_angle;
  float Vb_angle;
  float Knee_angle;
  float Foot_angle;
  float l;
  float y=45;
  float z=55;
  l=sqrt(pow(y,2)+pow(z,2));
  Foot_angle=acos((pow(Thigh_length,2)+pow(Foot_length,2)-pow(l,2))/(2*Thigh_length*Foot_length))*rad_to_degree;
  Vb_angle=acos((pow(l,2)+pow(Thigh_length,2)-pow(Foot_length,2))/(2*l*Thigh_length))*rad_to_degree;
  Va_angle=atan(z/y)*rad_to_degree;
  Knee_angle=180-(Va_angle-Vb_angle);
  SetAngle(pwm, chKnee, Knee_angle);
  SetFoot(pwm, chFoot, 180-Foot_angle);
} 

void Position2(Adafruit_PWMServoDriver &pwm, int chKnee, int chFoot) //position 2 for left legs, HORIZONTAL position
{
  float Va_angle;
  float Vb_angle;
  float Knee_angle;
  float Foot_angle;
  float l;
  float y=Thigh_length+Foot_length;
  float z=0;
  l=sqrt(pow(y,2)+pow(z,2));
  Foot_angle=acos((pow(Thigh_length,2)+pow(Foot_length,2)-pow(l,2))/(2*Thigh_length*Foot_length))*rad_to_degree;
  Vb_angle=acos((pow(l,2)+pow(Thigh_length,2)-pow(Foot_length,2))/(2*l*Thigh_length))*rad_to_degree;
  Va_angle=atan(z/y)*rad_to_degree;
  Knee_angle=180-(Va_angle-Vb_angle);
  SetAngle(pwm, chKnee, 180);
  SetFoot(pwm, chFoot, 0);
} 

void Position3(Adafruit_PWMServoDriver &pwm, int chKnee, int chFoot) //position 3 for right legs, touching ground
{
  float Va_angle;
  float Vb_angle;
  float Knee_angle;
  float Foot_angle;
  float l;
  float y=45;
  float z=55;
  l=sqrt(pow(y,2)+pow(z,2));
  Foot_angle=180-acos((pow(Thigh_length,2)+pow(Foot_length,2)-pow(l,2))/(2*Thigh_length*Foot_length))*rad_to_degree;
  Vb_angle=acos((pow(l,2)+pow(Thigh_length,2)-pow(Foot_length,2))/(2*l*Thigh_length))*rad_to_degree;
  Va_angle = atan2(z, y) * rad_to_degree;
  Knee_angle=(Va_angle-Vb_angle);
  SetAngle(pwm, chKnee, Knee_angle);
  SetFoot(pwm, chFoot, Foot_angle);
} 

void Position4(Adafruit_PWMServoDriver &pwm, int chKnee, int chFoot) //position 4 for right legs, HORIZONTAL position
{
  float Va_angle;
  float Vb_angle;
  float Knee_angle;
  float Foot_angle;
  float l;
  float y=Thigh_length+Foot_length;
  float z=0;
  l=sqrt(pow(y,2)+pow(z,2));
  Foot_angle=180-acos((pow(Thigh_length,2)+pow(Foot_length,2)-pow(l,2))/(2*Thigh_length*Foot_length))*rad_to_degree;
  Vb_angle=acos((pow(l,2)+pow(Thigh_length,2)-pow(Foot_length,2))/(2*l*Thigh_length))*rad_to_degree;
  Va_angle = atan2(z, y) * rad_to_degree;
  Knee_angle=(Va_angle-Vb_angle);
  SetAngle(pwm, chKnee, 0);
  SetFoot(pwm, chFoot, 0);
} 

void setup() 
{
  Wire.begin();
  PWM_left.begin();
  PWM_right.begin();
  PWM_left.setPWMFreq(50);
  PWM_right.setPWMFreq(50);
  Serial.begin(9600);
}

void loop() 
{

  MoveHip(PWM_left, chLeftLeg1_Hip, hip[0]);
  if(hip[0].direction==1)
  {
    Position1(PWM_left, chLeftLeg1_Knee, chLeftLeg1_Foot);
  }
  if(hip[0].direction==-1)
  {
    Position2(PWM_left, chLeftLeg1_Knee, chLeftLeg1_Foot);
  }
  MoveHip(PWM_left, chLeftLeg2_Hip, hip[1]);
  if(hip[1].direction==-1)
  {
    Position2(PWM_left, chLeftLeg2_Knee, chLeftLeg2_Foot);
  }
  if(hip[1].direction==1)
  {
    Position1(PWM_left, chLeftLeg2_Knee, chLeftLeg2_Foot);
  }
  MoveHip(PWM_left, chLeftLeg3_Hip, hip[2]);
  if(hip[2].direction==1)
  {
    Position1(PWM_left, chLeftLeg3_Knee, chLeftLeg3_Foot);
  }
  if(hip[2].direction==-1)
  {
    Position2(PWM_left, chLeftLeg3_Knee, chLeftLeg3_Foot);
  }
  /*
  
  MoveHip(PWM_right, chRightLeg1_Hip, hip[3]);
  if(hip[3].direction==1)
  {
    Position4(PWM_right, chRightLeg1_Knee, chRightLeg1_Foot);
  }
  if(hip[3].direction==-1)
  {
    Position3(PWM_right, chRightLeg1_Knee, chRightLeg1_Foot);
  }
  MoveHip(PWM_right, chRightLeg2_Hip, hip[4]);
  if(hip[4].direction==-1)
  {
    Position3(PWM_right, chRightLeg2_Knee, chRightLeg2_Foot);
  }
  if(hip[4].direction==1)
  {
    Position4(PWM_right, chRightLeg2_Knee, chRightLeg2_Foot);
  }
  MoveHip(PWM_right, chRightLeg3_Hip, hip[5]);
  if(hip[5].direction==1)
  {
    Position4(PWM_right, chRightLeg3_Knee, chRightLeg3_Foot);
  }
  if(hip[5].direction==-1)
  {
    Position3(PWM_right, chRightLeg3_Knee, chRightLeg3_Foot);
  }
  */
}
