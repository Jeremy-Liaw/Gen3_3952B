#include "vex.h"  

void autoInit()
{
    printf("Auto Start\n");
    Claw.setPosition(0,deg);
    toggle.setPosition(0,deg);
    Claw.setVelocity(100,pct);
    toggle.setVelocity(75,pct);
    MyLift.DRLift.setVelocity(100,pct);
    MyLift.DRLift.setPosition(0,deg);
    task UpDownLiftTask(UpDownLift);
}

void autoStop()
{
    Claw.stop(coast);
    toggle.stop(coast);
    MyLift.stop();
    MyChassis.stop();
    printf("Auto Stop\n");
}

void runCase() { 
    autoInit();
    MyLift.SetLift(true,300);  // 升降機 抬高     
    toggle.spinFor(forward,360,deg); // 轉 Toggle
    Claw.spin(forward,12,volt);
    MyChassis.swingRight(-37,700);
    Claw.stop(coast);
    MyChassis.goStraight(16,6,1000,-9999);   // 走到 Goal 1
    MyLift.SetLift(false,300); // 升降機 下降
    MyChassis.turnAroundClockwise(0,900); // 對齊 1
    Claw.spin(forward,-12,volt);
    // 後退夾線上 Pin + Cup 1
    MyChassis.goStraight(-7,700);   
    Claw.stop(coast);
    MyLift.SetLift(false,300); // 升降機 到底
    task rachetTask(rachet);
    task toggleTask(toggleSide);
}
void runCase1() { // 聯隊 Goal 在左邊
    autoInit();
    // 走到 Goal 放起始 Pin 
    int time0 = Brain.Timer.time();
    //! Goal 1-1
    MyLift.SetLift(true,300);  // 升降機 抬高     
    toggle.spinFor(forward,360,deg); // 轉 Toggle
    Claw.spin(forward,12,volt);
    //? MyChassis.swingRight(-37,700);
    MyChassis.swingLift(-37,700);
    Claw.stop(coast);
    MyChassis.goStraight(16,6,1000,-9999);   // 走到 Goal 1
    MyLift.SetLift(false,300); // 升降機 下降
    MyChassis.turnAroundClockwise(0,900); // 對齊 1
    Claw.spin(forward,-12,volt);
    //? 後退夾線上 Pin + Cup 1
    MyChassis.goStraight(-7,700);   
    Claw.stop(coast);
    MyLift.SetLift(false,300); // 升降機 到底
    //? MyChassis.turn(-58.5,600);
    MyChassis.turn(58.5,600);
    Claw.spin(forward,12,volt);
    MyChassis.goStraight(19,6,900,-9999); // 吸到 Pin + Cup 1
    //! Goal 1-2
    MyLift.SetLift(true,500); // 升降機 抬高 
    //? MyChassis.turn(75,1000);
    MyChassis.turn(75,1000);
    Claw.stop(coast);
    MyChassis.goStraight(14.3,6,1000,-9999); // 走到 Goal 2
    wait(0.2,sec);
    MyLift.SetLift(false,500); // 升降機 下降
    MyChassis.turnAroundClockwise(135,1100); // 對齊 2
    Claw.spin(forward,-12,volt);    
    MyChassis.goStraight(-9,700);
    MyLift.SetLift(false,500); // 升降機 到底
    Claw.stop(coast);    
    // 夾線上第二顆 Pin + Cup 2
    //? MyChassis.turn(45,700);
    MyChassis.turn(-45,700);
    Claw.spin(forward,12,volt);
    MyChassis.goStraight(16.5,6,900,-9999); // 吸到 Pin + Cup 2
    //! Goal 1-3
    MyLift.SetLift(true,700); // 升降機 抬高
    //? MyChassis.turn(180,1000);
    MyChassis.turn(-180,1000);
    MyChassis.goStraight(19,5,1000,-9999); // 走到 Goal 3
    MyLift.SetLift(false,600); // 升降機 下降
    MyChassis.turnAroundClockwise(180,600); // 對齊 3
    wait(0.4,sec);
    // 夾牆邊
    Claw.spin(forward,-12,volt);
    MyChassis.goStraight(-5,600);
    MyLift.SetLift(false,1000); // 升降機 到底
    Claw.stop(coast); 
    //? MyChassis.swingLift(135,1000); 
    MyChassis.swingRight(135,1000); 
    MyChassis.goStraight(14.5,5,900,-9999);
    // MyChassis.swingRight(125,500); 
    MyChassis.swingLift(125,500); 
    Claw.spin(forward,12,volt);
    MyChassis.goStraight(3.5,7,800,-9999); // 吸到 Pin + Cup 4
    //! Goal 1-4
    //? MyChassis.turn(145,700);
    MyChassis.turn(-145,700);
    MyLift.SetLift(true,900); // 升降機 抬高
    Claw.stop(coast);
    MyChassis.goStraight(-8.5,600);
    //? MyChassis.turn(210,600);
    MyChassis.turn(-210,600);
    MyChassis.goStraight(10,5,1000,-9999);// 走到 Goal 4
    MyLift.SetLift(false,450); // 升降機 下降
    MyChassis.turnAroundReClockwise(180,1100); // 對齊 4
    // 夾 Loader Pin + Cup
    Claw.spin(forward,-12,volt);
    MyLift.SetLift(false,1500); // 升降機 到底
    wait(0.5,sec); 
    // 吸 Loader Pin + Cup
    MyChassis.goStrDisSenser(9.5,6,2000,2); // 後 對齊
    float AutoTime = (Brain.Timer.time() - time0) / 1000.0;
    printf("AutoTime = %.2f\n",AutoTime);
    autoStop();
}
void runCase2() { // 聯隊 Goal 在右邊
    autoInit();
    // 走到 Goal 放起始 Pin 
    int time0 = Brain.Timer.time();
    //! Goal 1-1
    MyLift.SetLift(true,300);  // 升降機 抬高     
    toggle.spinFor(forward,360,deg); // 轉 Toggle
    Claw.spin(forward,12,volt);
    MyChassis.swingRight(-37,700);
    Claw.stop(coast);
    MyChassis.goStraight(16,6,1000,-9999);   // 走到 Goal 1
    MyLift.SetLift(false,300); // 升降機 下降
    MyChassis.turnAroundClockwise(0,900); // 對齊 1
    Claw.spin(forward,-12,volt);
    // 後退夾線上 Pin + Cup 1
    MyChassis.goStraight(-7,700);   
    Claw.stop(coast);
    MyLift.SetLift(false,300); // 升降機 到底
    MyChassis.turn(-58.5,600);
    Claw.spin(forward,12,volt);
    MyChassis.goStraight(19,6,900,-9999); // 吸到 Pin + Cup 1
    //! Goal 1-2
    MyLift.SetLift(true,500); // 升降機 抬高 
    MyChassis.turn(75,1000);
    Claw.stop(coast);
    MyChassis.goStraight(14.3,6,1000,-9999); // 走到 Goal 2
    wait(0.2,sec);
    MyLift.SetLift(false,500); // 升降機 下降
    MyChassis.turnAroundClockwise(135,1100); // 對齊 2
    Claw.spin(forward,-12,volt);    
    MyChassis.goStraight(-9,700);
    MyLift.SetLift(false,500); // 升降機 到底
    Claw.stop(coast);    
    // 夾線上第二顆 Pin + Cup 2
    MyChassis.turn(45,700);
    Claw.spin(forward,12,volt);
    MyChassis.goStraight(16.5,6,900,-9999); // 吸到 Pin + Cup 2
    //! Goal 1-3
    MyLift.SetLift(true,700); // 升降機 抬高
    MyChassis.turn(180,1000);
    MyChassis.goStraight(19,5,1000,-9999); // 走到 Goal 3
    MyLift.SetLift(false,600); // 升降機 下降
    MyChassis.turnAroundClockwise(180,600); // 對齊 3
    wait(0.4,sec);
    // 夾牆邊
    Claw.spin(forward,-12,volt);
    MyChassis.goStraight(-5,600);
    MyLift.SetLift(false,1000); // 升降機 到底
    Claw.stop(coast); 
    MyChassis.swingLift(135,1000); 
    MyChassis.goStraight(14.5,5,900,-9999);
    MyChassis.swingRight(125,500); 
    Claw.spin(forward,12,volt);
    MyChassis.goStraight(3.5,7,800,-9999); // 吸到 Pin + Cup 4
    //! Goal 1-4
    MyChassis.turn(145,700);
    MyLift.SetLift(true,900); // 升降機 抬高
    Claw.stop(coast);
    MyChassis.goStraight(-8.5,600);
    MyChassis.turn(210,600);
    MyChassis.goStraight(10,5,1000,-9999);// 走到 Goal 4
    MyLift.SetLift(false,450); // 升降機 下降
    MyChassis.turnAroundReClockwise(180,1100); // 對齊 4
    // 夾 Loader Pin + Cup
    Claw.spin(forward,-12,volt);
    MyLift.SetLift(false,1500); // 升降機 到底
    wait(0.5,sec); 
    // 吸 Loader Pin + Cup
    MyChassis.goStrDisSenser(9.5,6,2000,2); // 後 對齊
    float AutoTime = (Brain.Timer.time() - time0) / 1000.0;
    printf("AutoTime = %.2f\n",AutoTime);
    autoStop();
}
void runCase3() {

}
void runCase4() {


}

void skills() {
    autoInit();
    // 走到 Goal 放起始 Pin 
    int time0 = Brain.Timer.time();
    //! Goal 1-1
    MyLift.SetLift(true,300);  // 升降機 抬高     
    toggle.spinFor(forward,360,deg); // 轉 Toggle
    Claw.spin(forward,12,volt);
    MyChassis.swingRight(-37,700);
    Claw.stop(coast);
    MyChassis.goStraight(16,6,1000,-9999);   // 走到 Goal 1
    MyLift.SetLift(false,300); // 升降機 下降
    MyChassis.turnAroundClockwise(0,900); // 對齊 1
    Claw.spin(forward,-12,volt);
    // 後退夾線上 Pin + Cup 1
    MyChassis.goStraight(-7,700);   
    Claw.stop(coast);
    MyLift.SetLift(false,500); // 升降機 到底
    MyChassis.turn(-58.5,600);
    Claw.spin(forward,12,volt);
    MyChassis.goStraight(19,6,900,-9999); // 吸到 Pin + Cup 1
    //! Goal 1-2
    MyLift.SetLift(true,600); // 升降機 抬高 
    MyChassis.turn(75,1000);
    Claw.stop(coast);
    MyChassis.goStraight(14.3,6,1000,-9999); // 走到 Goal 2
    wait(0.2,sec);
    MyLift.SetLift(false,500); // 升降機 下降
    MyChassis.turnAroundClockwise(135,1100); // 對齊 2
    Claw.spin(forward,-12,volt);    
    MyChassis.goStraight(-9,700);
    MyLift.SetLift(false,500); // 升降機 到底
    Claw.stop(coast);    
    // 夾線上第二顆 Pin + Cup 2
    MyChassis.turn(45,700);
    Claw.spin(forward,9,volt);
    MyChassis.goStraight(16.5,6,900,-9999); // 吸到 Pin + Cup 2
    //! Goal 1-3
    MyLift.SetLift(true,800); // 升降機 抬高
    MyChassis.turn(180,1000);
    MyChassis.goStraight(19,5,1000,-9999); // 走到 Goal 3
    MyLift.SetLift(false,600); // 升降機 下降
    MyChassis.turnAroundClockwise(180,600); // 對齊 3
    Claw.stop(coast); 
    wait(0.2,sec);
    // 夾牆邊
    Claw.spin(forward,-12,volt);
    MyChassis.goStraight(-5,600);
    MyLift.SetLift(false,1000); // 升降機 到底
    Claw.stop(coast); 
    MyChassis.swingLift(135,900); 
    MyChassis.goStraight(14.5,5,900,-9999);
    MyChassis.swingRight(125,500); 
    Claw.spin(forward,12,volt);
    MyChassis.goStrDisSenser(10,700,1);
    // MyChassis.goStraight(3.5,7,800,-9999); // 吸到 Pin + Cup 4
    //! Goal 1-4
    // MyChassis.turn(145,700);
    MyLift.SetLift(true,1100); // 升降機 抬高
    MyChassis.goStraight(-16,1000);    // MyChassis.goStraight(-8.5,600);
    MyChassis.turn(180,600);
    MyChassis.goStraight(10,5,1000,-9999);// 走到 Goal 4
    MyLift.SetLift(false,3000); // 升降機 下降
    MyChassis.turnAroundReClockwise(180,1100); // 對齊 4
    Claw.stop(coast);
    // 夾 Loader Pin + Cup
    wait(0.3,sec); 
    Claw.spin(forward,-12,volt);
    // 吸 Loader Pin + Cup
    MyChassis.goStrDisSenser(9.5,6,2000,2); // 後 對齊
    //! Goal 1-5
    Claw.stop(coast);
    MyLift.SetLift(false,1000); // 升降機 到底
    MyChassis.turn(90,1000);
    Claw.spin(forward,12,volt);
    MyChassis.goStrDisSenser(8,6,1000,1);   // 吸到 Loader Pin + Cup
    wait(0.5,sec);
    MyLift.SetLift(true,500);
    MyChassis.goStrDisSenser(17.5,6,1000,1);
    MyChassis.turn(180,1000);
    MyLift.SetLift(true,1100); // 升降機 抬高
    MyChassis.goStraight(27,5,1500,-9999);  // 放到 Goal
    wait(0.5,sec);
    MyLift.SetLift(false,800); // 升降機 下降
    MyChassis.turnAroundShort(180,1000);
    Claw.stop(coast);
    wait(0.6,sec);
    Claw.spin(forward,-12,volt);
    MyLift.SetLift(false,2200); // 升降機 到底
    // wait(10000,sec);
    //! Goal 2-1
    // 吸 Loader Pin + Cup
    MyChassis.goStrDisSenser(9.7,6,2000,2); 
    Claw.stop(coast);
    MyChassis.turn(90,1000);
    MyLift.SetLift(false,500); // 升降機 到底 
    Claw.spin(forward,12,volt);
    MyChassis.goStrDisSenser(8,6,1000,1); // 吸到 Loader Pin 
    wait(0.5,sec);
    MyLift.SetLift(true,350); // 升降機 抬高
    MyChassis.goStrDisSenser(17.5,6,1000,1);
    MyChassis.turn(-105,1000);
    Claw.stop(coast);
    MyChassis.goStraight(20,6,1000,-9999); // 走到 Goal 
    MyChassis.turnAroundShort(270,1000);
    MyLift.SetLift(false,500); // 升降機 下降
    wait(0.2,sec);
    Claw.spin(forward,-12,volt); 
    wait(0.1,sec);
    //! Goal 2-2
    MyChassis.goStrDisSenser(18,7,1000,2);
    MyLift.SetLift(false,500); // 升降機 到底 
    Claw.stop(coast);
    MyChassis.turn(57.5,1000);
    Claw.spin(forward,12,volt);
    MyChassis.goStrDisSenser(6.5,6,1000,1); // 吸到 Loader Pin 
    wait(0.5,sec);
    MyChassis.goStraight(-11,6,1000,-9999);
    MyLift.SetLift(true,600); // 升降機 抬高    
    MyChassis.turn(-90,1000);
    Claw.stop(coast);
    MyChassis.goStraight(20.5,6,1000,-9999); // 到 Goal
    MyLift.SetLift(false,600); // 升降機 下降
    wait(0.5,sec);
    MyChassis.turnAroundShort(270,1000);
    wait(0.2,sec);
    Claw.spin(forward,-12,volt); 
    wait(0.2,sec);
    //! Goal 2-3
    MyChassis.goStrDisSenser(18,6,1000,2);
    MyLift.SetLift(false,600); // 升降機 到底 
    Claw.stop(coast);
    MyChassis.turn(57.5,1000);
    Claw.spin(forward,12,volt);
    MyChassis.goStrDisSenser(7,6,1000,1); // 吸到 Loader Pin 
    wait(0.5,sec);
    MyChassis.goStraight(-11.5,6,1000,-9999);
    MyLift.SetLift(true,700); // 升降機 抬高    
    MyChassis.turn(-90,1000);
    Claw.stop(coast);
    MyChassis.goStraight(20.5,5,1000,-9999); // 到 Goal
    MyLift.SetLift(false,700); // 升降機 下降
    wait(0.5,sec);
    MyChassis.turnAroundShort(270,1000);
    wait(0.2,sec);
    Claw.spin(forward,-12,volt); 
    wait(0.2,sec);
    //! Goal 2-4
    // MyLift.SetLift(false,1200); // 升降機 到底 
    // MyChassis.goStrDisSenser(18,7,1000,2);
    // Claw.stop(coast);
    // MyChassis.turn(57.5,1000);
    // Claw.spin(forward,12,volt);
    // MyChassis.goStrDisSenser(6.5,6,1000,1); // 吸到 Loader Pin 
    // wait(0.5,sec);
    // MyChassis.goStraight(-11.5,6,1000,-9999);
    // MyLift.SetLift(true,1200); // 升降機 抬高    
    // MyChassis.turn(-90,1000);
    // Claw.stop(coast);
    // MyChassis.goStraight(20.5,5,1000,-9999); // 到 Goal
    // MyLift.SetLift(false,2000); // 升降機 下降
    // wait(0.5,sec);
    // MyChassis.turnAroundShort(270,1000);
    // wait(0.2,sec);
    // Claw.spin(forward,-12,volt); 
    // wait(0.2,sec);
    //! Goal 2-5
    MyLift.SetLift(false,2000); // 升降機 到底      
    MyChassis.goStrDisSenser(18,7,1000,2);
    Claw.stop(coast);
    MyChassis.turn(57.5,1000);
    Claw.spin(forward,12,volt);
    MyChassis.goStrDisSenser(6.5,6,1000,1); // 吸到 Loader Pin 
    wait(0.5,sec);
    MyChassis.goStrDisSenser(8,6,1000,1); 
    // MyChassis.stop();
    MyChassis.turn(110,1000);
    MyLift.SetLift(true,1100); // 升降機 抬高    
    Claw.stop(coast);
    MyChassis.goStraight(-45,6,13000,97.5); // 到 Goal
    MyChassis.turn(130,1000);
    MyChassis.goStraight(15,5,700,-9999);
    MyLift.SetLift(false,600); // 升降機 下降    
    wait(1,sec);   
    MyLift.SetLift(true,100); // 升降機 抬高
    //! 轉 Toggle 到中間
    Claw.spin(forward,-12,volt); 
    MyChassis.Differential(-10,-7,2,3.5,1000);
    MyChassis.turn(180,1000);
    // MyLift.SetLift(false,1000);
    MyLift.stop();
    wait(0.5,sec);
    MyChassis.goStraight(50,10,2000,180);
    float AutoTime = (Brain.Timer.time() - time0) / 1000.0;
    printf("AutoTime = %.2f\n",AutoTime);
    autoStop();
}