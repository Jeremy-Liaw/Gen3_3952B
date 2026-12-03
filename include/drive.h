#pragma once
#include "vex.h"

using namespace vex;
double to180(double Input);

class drive{
  public: 
    motor_group LMotor;
    motor_group RMotor;
    inertial DriveIMU;
    distance DriveFDIS;
    distance DriveBDIS;

    double StraightKp;
    double StraightKi;
    double StraightKd;
    double StraightKc;
    double TurnKp;
    double TurnKi;
    double TurnKd;
    double SwingKp;
    double SwingKi;
    double SwingKd;
    int TurnMaxvolt;
    int StrMaxvolt;

    drive(motor_group LMotorInput, motor_group RMotorInput,inertial IMUInput, distance DISFInput, distance DISBInput);//建構子
    // 原地旋轉 Goal units = deg
    void turn(double Goal,int Timeout);
    void turn(double Goal,int Maxvolt,int Timeout);
    void turn(double Goal,double Kp,double Ki,double Kd,int TimeOut,int MaxVolt);
    // 繞著 Goal 轉
    void turnAroundClockwise(double Goal,int Timeout);
    void turnAroundReClockwise(double Goal,int Timeout);
    void turnAroundShort(double Goal,int Timeout);
    // 直的走一段距離 Goal units = inches
    void goStraight(double Goal, int TimeOut);
    void goStraight(double Goal, int TimeOut, double DegTar);
    void goStraight(double Goal,int Maxvolt, int TimeOut, double DegTar);
    void goStraight(double Goal,double Kp,double Ki,double Kd,int TimeOut,int MaxVolt,double DegTar);   
    // 差速輪轉
    void Differential(int RVolt, int LVolt, int TimeOut);
    void Differential(int RVolt, int LVolt, int idx, float Goal, int TimeOut);
    // 直走一段距離 (用距離感測器) Goal units = inches 車頭 idx = 1 車尾 idx = 2
    void goStrDisSenser(double Goal, int TimeOut, int idx); 
    void goStrDisSenser(double Goal,int Maxvolt, int TimeOut, int idx);
    void goStrDisSenser(double Goal,double Kp,double Ki,double Kd,int TimeOut,int MaxVolt, int idx);   
    // 單輪轉
    void swingLift(double Goal, int TimeOut);
    void swingLift(double Goal,double Kp,double Ki,double Kd,int TimeOut,int MaxVolt);    
    void swingRight(double Goal, int TimeOut);
    void swingRight(double Goal,double Kp,double Ki,double Kd,int TimeOut,int MaxVolt);    
    // 遙控程式
    void controlMove();
    void stop();
};
