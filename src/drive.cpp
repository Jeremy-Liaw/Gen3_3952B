#include "vex.h"    
using namespace vex;

drive::drive(motor_group LMotorInput, motor_group RMotorInput,inertial IMUInput, distance DISFInput, distance DISBInput)://建構子 drive::drive 同名
  LMotor(LMotorInput),
  RMotor(RMotorInput),
  DriveIMU(IMUInput),
  DriveFDIS(DISFInput),
  DriveBDIS(DISBInput)
{
  TurnKp = 5;
  TurnKi = 0.15;
  TurnKd = 38.5;
  StraightKp = 8;
  StraightKi = 0.005;
  StraightKd = 30;
  StraightKc  = 0.2;
  SwingKp = 5;   
  SwingKi = 0.07; 
  SwingKd = 37;
  TurnMaxvolt = 12;
  StrMaxvolt = 10;
}

void drive::turn(double Goal,int Timeout) // 多載(可以用多種方呼叫函式(分別輸入不同參數))
{
  turn( Goal,TurnKp,TurnKi,TurnKd,Timeout,TurnMaxvolt);
}
void drive::turn(double Goal,int Maxvolt,int Timeout){ // 多載(可以用多種方呼叫函式(分別輸入不同參數))
  turn( Goal,TurnKp,TurnKi,TurnKd,Timeout,Maxvolt );
}
void drive::turn(double Goal,double Kp,double Ki,double Kd,int TimeOut,int Maxvolt){
  double LastError = 0; // 上次誤差
  double AddError = 0;  //累積誤差
  int SettleCounter = 0; // 判斷到目標時間
  int TimeCount = 0; // 計時器
  printf("--------------------------------------------------\n");
  printf("turn to Goal = %.2f Deg\n",Goal);
  while(true){
    double Error = Goal - DriveIMU.heading(); // 距離目標還有幾度
    // printf("error = %.2f, IMU = %.2f\n",Error,IMU.heading());
    Error = to180(Error); // 將角度縮減-180到180度
    if(fabs(Error) < 15){ // 計算 I 如果角度一直停留在很接近的角度，就需要增加速度 
      AddError += Error; 
    }
    else if((Error > 0 && LastError < 0) || (Error < 0 && LastError > 0)){ // 如果轉過 0 度時要將累積誤差歸零(方向不同)
      AddError = 0;
    }
    else{ // 遠離目標角 累積誤差歸零
      AddError = 0;
    }
    double Speed = (Error * Kp + (Error - LastError) * Kd + AddError * Ki) * 12 / 100; // 計算速度
    if(Speed > Maxvolt)Speed = Maxvolt; // 限速
    if(Speed <-Maxvolt)Speed =-Maxvolt;

    LastError = Error;
    LMotor.spin(forward, Speed,volt);
    RMotor.spin(forward,-Speed,volt);
    if(fabs(Error) < 1.5){ // 如果發現角度距離目標很近 透過累積 SettleCounter 判斷是否真的達到目標(在目標停留很久)
      SettleCounter+=10;
    }
    else{
      SettleCounter = 0;
    }
    TimeCount+=10; // 計時器增加
    if(SettleCounter > 100){ // 發現真的到目標就可以離開迴圈
      printf("success! error =  %.2f Deg,spend %.1f s\n",Error,TimeCount/1000.0);
      printf("Kp = %.1f, Ki = %.3f, Kd = %.1f, Heading = %.2f\n",Kp,Ki,Kd,DriveIMU.heading());
      printf("--------------------------------------------------\n");
      break;
    }
    if(TimeCount >= TimeOut){ // 超時
      printf("overtime! error = %.2f Deg,spend %.1f s\n",Error,TimeCount/1000.0);
      printf("Kp = %.1f, Ki = %.3f, Kd = %.1f, Heading = %.2f\n",Kp,Ki,Kd,DriveIMU.heading());
      printf("--------------------------------------------------\n");
      break;
    }
    wait(10,msec);
  }
}

void drive::turnAroundClockwise(double Goal,int Timeout) {
  double omega = M_PI / 100.0;
  int TimeCount = 0;
  printf("--------------------------------------------------\n");
  printf("Clockwise to Goal = %.2f Deg\n",Goal);
  while(1) {
      double t = Brain.Timer.time(msec);
      double Error = fmod((Goal - DriveIMU.heading(deg) + 360),360);
      MyChassis.LMotor.spin(forward,8,volt);
      MyChassis.RMotor.spin(forward,2*sin(t*omega) - 2,volt); 
      TimeCount+=10;
      if(Error < 5 || Error > 350) {
        printf("success! error =  %.2f Deg,spend %.1f s\n",Error,TimeCount/1000.0);
        printf("Heading = %.2f\n",DriveIMU.heading());
        printf("--------------------------------------------------\n");
        break;
      }
      if(TimeCount >= Timeout) {
        printf("overtime! error = %.2f Deg,spend %.1f s\n",Error,TimeCount/1000.0);
        printf("Heading = %.2f\n",DriveIMU.heading());
        printf("--------------------------------------------------\n");
        break;
      }
      wait(10,msec);
  }
  MyChassis.turn(Goal,400);
}
void drive::turnAroundReClockwise(double Goal,int Timeout) {
  double omega = M_PI / 100.0;
  int TimeCount = 0;
  printf("--------------------------------------------------\n");
  printf("ReClockwise to Goal = %.2f Deg\n",Goal);
  while(1) {
      double t = Brain.Timer.time(msec);
      double Error = fmod((DriveIMU.heading(deg) - Goal + 360),360);
      MyChassis.RMotor.spin(forward,8,volt);
      MyChassis.LMotor.spin(forward,2*sin(t*omega) - 2,volt); 
      TimeCount+=10;
      if(Error < 5 || Error > 350) {
        printf("success! error =  %.2f Deg,spend %.1f s\n",Error,TimeCount/1000.0);
        printf("Heading = %.2f\n",DriveIMU.heading());
        printf("--------------------------------------------------\n");
        break;
      }
      if(TimeCount >= Timeout) {
        printf("overtime! error = %.2f Deg,spend %.1f s\n",Error,TimeCount/1000.0);
        printf("Heading = %.2f\n",DriveIMU.heading());
        printf("--------------------------------------------------\n");
        break;
      }
      wait(10,msec);
  }
  MyChassis.turn(Goal,400);
}
void drive::turnAroundShort(double Goal,int Timeout) {
  double omega = M_PI / 100.0;
  int TimeCount = 0;
  printf("--------------------------------------------------\n");
  printf("ReClockwise to Goal = %.2f Deg\n",Goal);
  while(1) {
      double t = Brain.Timer.time(msec);
      double Error = Goal - DriveIMU.heading(deg);
      Error = to180(Error);
      double LSpeed = 0;
      double RSpeed = 0;  
      if(Error > 0) { // 
        LSpeed = 8;
        RSpeed = 2*sin(t*omega) - 2;
      } else {
        RSpeed = 8;
        LSpeed = 2*sin(t*omega) - 2;
      }
      MyChassis.RMotor.spin(forward,RSpeed,volt); // 逆時針
      MyChassis.LMotor.spin(forward,LSpeed,volt); 
      TimeCount+=10;
      if(fabs(Error) < 1) {
        printf("success! error =  %.2f Deg,spend %.1f s\n",Error,TimeCount/1000.0);
        printf("Heading = %.2f\n",DriveIMU.heading());
        printf("--------------------------------------------------\n");
        break;
      }
      if(TimeCount >= Timeout) {
        printf("overtime! error = %.2f Deg,spend %.1f s\n",Error,TimeCount/1000.0);
        printf("Heading = %.2f\n",DriveIMU.heading());
        printf("--------------------------------------------------\n");
        break;
      }
      wait(10,msec);
  }
  MyChassis.turn(Goal,400);
}
// 增加的功能：角度自訂 (如果想走弧線可以自己設定角度)
// 如果 DegTaar 填入 -9999 代表不改變角度，保持原本的角度
void drive::goStraight(double Goal, int TimeOut) // 加上 drive 可以把在 class 內宣告過的方法在外面編輯 (畫面更節儉)
{
  goStraight(Goal,StraightKp,StraightKi,StraightKd,TimeOut,StrMaxvolt,-9999);
}
void drive::goStraight(double Goal, int TimeOut, double DegTar)
{
  goStraight(Goal,StraightKp,StraightKi,StraightKd,TimeOut,StrMaxvolt,DegTar);
}
void drive::goStraight(double Goal,int Maxvolt,int TimeOut,double DegTar)
{
  goStraight(Goal,StraightKp,StraightKi,StraightKd,TimeOut,Maxvolt,DegTar);
}
void drive::goStraight(double Goal,double Kp,double Ki,double Kd,int TimeOut,int Maxvolt,double DegTar)
{
  double AddError = 0; // 累積誤差
  double LastError = 0; // 上次誤差
  int SettleCounter = 0; // 判斷到目標時間
  int TimeCount = 0; // 計時器
  double KeepDeg = 0;
  if (DegTar == -9999) { 
    KeepDeg = DriveIMU.heading(); 
  } else { 
    KeepDeg = DegTar; 
  }
  double StrLMotor = LMotor.position(deg);
  double StrRMotor = RMotor.position(deg);
  printf("--------------------------------------------------\n");
  printf("go to dis = %.2f Inch\n",Goal);
  while(true){
    double AveDeg = ((LMotor.position(deg) - StrLMotor) + (RMotor.position(deg) - StrRMotor)) / 2; // 馬達平均旋轉角度
    double CurrentDistance = (AveDeg / 360) * (3.14159 * 2.75) * (36.0 / 48.0); // 單位換算 角度換英吋 
    // (AveDeg / 360)馬達圈數 (36.0 / 48.0)換成輪子的圈數 (3.14159 * 2.75)輪子轉一圈的距離
    double Error = Goal - CurrentDistance; // 到目標還有多遠
    double HeadingError = KeepDeg - DriveIMU.heading(); // 車子角度的誤差
    HeadingError = to180(HeadingError); // 將角度縮減-180到180度
    double Correction = HeadingError * StraightKc; // 乘上常數降低速度
    if(fabs(Error) < 2) { 
      AddError += Error;
    } else if((Error > 0 && LastError < 0) || (Error < 0 && LastError > 0)){ 
      AddError = 0;
    } else { 
      AddError = 0;
    }
    double Speed = (Error * Kp + AddError * Ki + (Error - LastError) * Kd) * 12 / 100;
    if(Speed > Maxvolt) Speed = Maxvolt; // 限速
    if(Speed <-Maxvolt) Speed =-Maxvolt;
    LastError = Error;
    RMotor.spin(forward,Speed - Correction,volt);
    LMotor.spin(forward,Speed + Correction,volt);

    if(fabs(Error) < 1){ // 判斷是否在目標
      SettleCounter+=10;
    }
    else{
      SettleCounter = 0;
    }
    TimeCount+=10; // 計時器增加
    if(SettleCounter > 100){ // 到目標了
      printf("success! Error =  %.2f Inch,spend %.1f s\n",Error,TimeCount/1000.0);
      printf("Kp = %.1f, Ki = %.1f, Kd = %.1f, Heading = %.2f\n",Kp,Ki,Kd,DriveIMU.heading());
      printf("--------------------------------------------------\n");
      break;
    }
    if(TimeCount >= TimeOut){ // 超時
      printf("overtime! Error = %.2f Inch,spend %.1f s\n",Error,TimeCount/1000.0);
      printf("Kp = %.1f, Ki = %.1f, Kd = %.1f, Heading = %.2f\n",Kp,Ki,Kd,DriveIMU.heading());
      printf("--------------------------------------------------\n");
      break;
    }
    wait(10,msec);
  }
}

void drive::Differential(int RVolt, int LVolt, int TimeOut) {
  Differential( RVolt,  LVolt,  0,  0,  TimeOut);
}
void drive::Differential(int RVolt, int LVolt, int idx, float Goal, int TimeOut) {
  int TimeCount = 0;
  float DisVal = 0;
  while(TimeCount < TimeOut) {
    if(idx == 1) {
      DisVal = DriveFDIS.objectDistance(inches);
      float Error = Goal - DisVal;
      if(fabs(Error) < 1) {
        break;
      }
    }
    else if (idx == 2) {
      DisVal = DriveBDIS.objectDistance(inches);
      float Error = Goal - DisVal;
      if(fabs(Error) < 1) {
        break;
      }
    }
    MyChassis.RMotor.spin(forward, RVolt, volt);
    MyChassis.LMotor.spin(forward, LVolt, volt);
    wait(10, msec);
    TimeCount += 10;
  }
}
/*

  MyChassis.RMotor.spin(forward,-10,volt);
  MyChassis.LMotor.spin(forward,-7,volt);
  waitUntil(MyChassis.DriveBDIS.objectDistance(inches) < 3.5);


*/

void drive::goStrDisSenser(double Goal, int TimeOut, int idx) // 加上 drive 可以把在 class 內宣告過的方法在外面編輯 (畫面更節儉)
{
  goStrDisSenser(Goal,StraightKp,StraightKi,StraightKd,TimeOut,StrMaxvolt,idx);
}
void drive::goStrDisSenser(double Goal,int Maxvolt,int TimeOut, int idx)
{
  goStrDisSenser(Goal,StraightKp,StraightKi,StraightKd,TimeOut,Maxvolt,idx);
}
void drive::goStrDisSenser(double Goal,double Kp,double Ki,double Kd,int TimeOut,int Maxvolt, int idx)
{
  double AddError = 0; // 累積誤差
  double LastError = 0; // 上次誤差
  int SettleCounter = 0; // 判斷到目標時間
  int TimeCount = 0; // 計時器
  double KeepDeg = DriveIMU.heading(); 
  printf("--------------------------------------------------\n");
  printf("go to dis(senser) = %.2f Inch\n",Goal);
  double DisVal = 0;
  while(true){  
    if(idx == 0) {
      return;
    } else if(idx == 1) {
      DisVal = DriveFDIS.objectDistance(inches);
    } else if(idx == 2) {
      DisVal = DriveBDIS.objectDistance(inches);
    }
    double Error = DisVal - Goal;
    double HeadingError = KeepDeg - DriveIMU.heading();
    HeadingError = to180(HeadingError); 
    double Correction = HeadingError * StraightKc; 
    if(fabs(Error) < 1) { 
      AddError += Error;
    } else if((Error > 0 && LastError < 0) || (Error < 0 && LastError > 0)){ 
      AddError = 0;
    } else { 
      AddError = 0;
    }
    double Speed = (Error * Kp + AddError * Ki + (Error - LastError) * Kd) * 12 / 100;
    if(idx == 2) Speed *= -1;
    if(Speed > Maxvolt) Speed = Maxvolt; // 限速
    if(Speed <-Maxvolt) Speed =-Maxvolt;
    LastError = Error;
    RMotor.spin(forward,Speed - Correction,volt);
    LMotor.spin(forward,Speed + Correction,volt);

    if(fabs(Error) < 1){ // 判斷是否在目標
      SettleCounter+=10;
    }
    else{
      SettleCounter = 0;
    }
    TimeCount+=10; // 計時器增加
    if(SettleCounter > 100){ // 到目標了
      printf("success! Error =  %.2f Inch,spend %.1f s\n",Error,TimeCount/1000.0);
      printf("Kp = %.1f, Ki = %.1f, Kd = %.1f, Heading = %.2f, Dis = %.2f\n",Kp,Ki,Kd,DriveIMU.heading(),DisVal);
      printf("--------------------------------------------------\n");
      break;
    }
    if(TimeCount >= TimeOut){ // 超時
      printf("overtime! Error = %.2f Inch,spend %.1f s\n",Error,TimeCount/1000.0);
      printf("Kp = %.1f, Ki = %.1f, Kd = %.1f, Heading = %.2f, Dis = %.2f\n",Kp,Ki,Kd,DriveIMU.heading(),DisVal);
      printf("--------------------------------------------------\n");
      break;
    }
    wait(10,msec);
  }
}

void drive::swingLift(double Goal, int TimeOut) 
{
  swingLift(Goal,SwingKp,SwingKi,SwingKd,TimeOut,TurnMaxvolt);
}
void drive::swingLift(double Goal,double Kp,double Ki,double Kd,int TimeOut,int Maxvolt) 
{
  double LastError = 0; 
  double AddError = 0;  
  int SettleCounter = 0; 
  int TimeCount = 0; 
  printf("--------------------------------------------------\n");
  printf("swingLift Goal = %.2f Deg\n",Goal);
  while(true){
    double Error = Goal - DriveIMU.heading(); 
    Error = to180(Error); 
    if(fabs(Error) < 15){
      AddError += Error;
    }
    else if((Error > 0 && LastError < 0) || (Error < 0 && LastError > 0)){
      AddError = 0;
    }
    else{ 
      AddError = 0;
    }
    double Speed = (Error * Kp + (Error - LastError) * Kd + AddError * Ki) * 12 / 100; 
    if(Speed > Maxvolt)Speed = Maxvolt; 
    if(Speed <-Maxvolt)Speed =-Maxvolt;

    LastError = Error;
    LMotor.spin(forward,Speed,volt);
    RMotor.stop(hold);
    if(fabs(Error) < 1){ 
      SettleCounter+=10;
    }
    else{
      SettleCounter = 0;
    }
    TimeCount+=10; 
    if(SettleCounter > 100){

      printf("success! error =  %.2f Deg,spend %.1f s\n",Error,TimeCount/1000.0);
      printf("Kp = %.1f, Ki = %.3f, Kd = %.1f, Heading = %.2f\n",Kp,Ki,Kd,DriveIMU.heading());
      printf("--------------------------------------------------\n");
      break;
    }
    if(TimeCount >= TimeOut){ 
      printf("overtime! error = %.2f Deg,spend %.1f s\n",Error,TimeCount/1000.0);
      printf("Kp = %.1f, Ki = %.3f, Kd = %.1f, Heading = %.2f\n",Kp,Ki,Kd,DriveIMU.heading());
      printf("--------------------------------------------------\n");
      break;
    }
    wait(10,msec);
  }
}
void drive::swingRight(double Goal, int TimeOut) 
{
  swingRight(Goal,SwingKp,SwingKi,SwingKd,TimeOut,TurnMaxvolt);
}
void drive::swingRight(double Goal,double Kp,double Ki,double Kd,int TimeOut,int Maxvolt) 
{
  double LastError = 0; 
  double AddError = 0;  
  int SettleCounter = 0; 
  int TimeCount = 0; 
  printf("--------------------------------------------------\n");
  printf("swingRight Goal = %.2f Deg\n",Goal);
  while(true){
    double Error = Goal - DriveIMU.heading(); 
    Error = to180(Error); 
    if(fabs(Error) < 15){
      AddError += Error;
    }
    else if((Error > 0 && LastError < 0) || (Error < 0 && LastError > 0)){
      AddError = 0;
    }
    else{ 
      AddError = 0;
    }
    double Speed = (Error * Kp + (Error - LastError) * Kd + AddError * Ki) * 12 / 100; 
    if(Speed > Maxvolt)Speed = Maxvolt; 
    if(Speed <-Maxvolt)Speed =-Maxvolt;

    LastError = Error;
    LMotor.stop(hold);
    RMotor.spin(forward,-Speed,volt);
    if(fabs(Error) < 1){ 
      SettleCounter+=10;
    }
    else{
      SettleCounter = 0;
    }
    TimeCount+=10; 
    if(SettleCounter > 100){
      printf("success! error =  %.2f Deg,spend %.1f s\n",Error,TimeCount/1000.0);
      printf("Kp = %.1f, Ki = %.3f, Kd = %.1f, Heading = %.2f\n",Kp,Ki,Kd,DriveIMU.heading());
      printf("---------------------------------------------------------------------------------\n");
      break;
    }
    if(TimeCount >= TimeOut){ 
      printf("overtime! error = %.2f Deg,spend %.1f s\n",Error,TimeCount/1000.0);
      printf("Kp = %.1f, Ki = %.3f, Kd = %.1f, Heading = %.2f\n",Kp,Ki,Kd,DriveIMU.heading());
      printf("---------------------------------------------------------------------------------\n");
      break;
    }
    wait(10,msec);
  } 
}

void drive::controlMove() {
  double P3 = controlCurve(deadband(Controller.Axis3.value(),5), 0.3); // -100 ~ +100
  double P1 = controlCurve(deadband(Controller.Axis1.value(),5), 0.3);
  double LSpeed = toVolt(P3+P1);
  double RSpeed = toVolt(P3-P1);
  // printf("Lift pos = %.2f\n",MyLift.DRLift.position(deg));
  if(MyLift.DRLift.position(deg) > 1500) {// 最高 2400
    double val = 7.5;
    LSpeed = clamp(LSpeed,-val,val);
    RSpeed = clamp(RSpeed,-val,val);
  }
  // if(Controller.ButtonR1.pressing()) {
  //   double val = 5.5;
  //   LSpeed = clamp(LSpeed,-val,val);
  //   RSpeed = clamp(RSpeed,-val,val);
  // }
  LMotor.spin(fwd, LSpeed, volt);
  RMotor.spin(fwd, RSpeed, volt);
}


void drive::stop() {
  LMotor.stop(coast);
  RMotor.stop(coast);
}