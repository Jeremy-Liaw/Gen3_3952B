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

void runCase(bool isLeft) { 
    int rev = (isLeft) ? 1:-1;
    autoInit();
    MyLift.SetLift(true,500);       
    toggle.spinFor(forward,360,deg); // 轉 Toggle 同時升起升降機
    if(rev == 1) { // 轉到 Goal 的角度
        MyChassis.swingLift(38,800);   
    } else {
        MyChassis.swingRight(-38,800);
    }
    MyChassis.goStraight(16,35,1000,-9999);// 走到 Goal
    MyLift.SetLift(false,700);
    wait(0.7,sec);
    Claw.spin(forward,-12,volt);
    wait(0.7,sec);                  
    MyChassis.goStraight(-5.5,1000); // 後退一點再合爪
    Claw.stop(coast);
    MyChassis.turn(rev * -25,800);      // 準備轉到牆邊swing 到 Pin + Cup
    MyChassis.goStraight(3,1000); // 走一點
    if(rev == 1) {
        MyChassis.swingRight(-73,1000); // 頂到牆
        Claw.spin(forward,12,volt);
        MyChassis.goStraight(2,800);
        wait(0.5,sec);
        MyLift.SetLift(true,700);
        MyChassis.swingRight(28,1000);
        // 如果會撞到 Goal 可以先 swing 一小段再後退轉彎直走 或 後退 轉另一個方向 swing 直接先去線旁邊再轉再疊
    } else {
        MyChassis.swingLift(73,1000); // 頂到牆
        // Claw.spin(forward,-12,volt);
        // wait(0.3,sec);
        Claw.spin(forward,12,volt);
        MyChassis.goStraight(2,800);
        wait(0.5,sec);
        MyLift.SetLift(true,700);
        MyChassis.swingLift(-28,1000);   
    }
    
    
    MyChassis.goStraight(20,1500);// 走到 Goal
    Claw.stop(coast);
    wait(0.7,sec);
    MyLift.SetLift(false,00);
    wait(0.7,sec);
    Claw.spin(forward,-12,volt);
    wait(0.5,sec);
    MyChassis.goStraight(-8,1000);
    Claw.stop(coast);
    // MyChassis.turn(0,1000);
    // MyChassis.goStraight(25,1000);
    // MyChassis.swingLift(45,1000);
    // MyChassis.goStraight(5,1000); // 走到線上
    // wait(1,sec); // 吸線上 Pin + Cup
    // MyChassis.turn(165,1000); // 轉到 Goal
    // MyChassis.goStraight(13,1000); // 走到 Goal






    //   之後再寫
    // wait(1,sec); // 放 Pin + Cup
    // MyChassis.goStraight(-12,1000);
    // MyChassis.turn(120,1000); // 轉到線上第二顆 Pin + Cup
    // MyChassis.goStraight(25,1000); // 走到線上第二顆 Pin + Cup
    // wait(1,sec); // 吸線上 Pin + Cup
    // MyChassis.turn(-100,1000); // 轉到 Goal
    
    autoStop();
}
void runCase1() { // 聯隊 Goal 在左邊
    MyChassis.turnAroundClockwise(90,5000);
}
void runCase2() { // 聯隊 Goal 在右邊
    runCase(false);
}
void runCase3() {

}
void runCase4() {

}

void skills() {
    autoInit();
    // 走到 Goal 放起始 Pin 0
    wait(5,sec);
    MyLift.SetLift(true,300);  // 升降機 抬高     
    toggle.spinFor(forward,360,deg); // 轉 Toggle
    MyChassis.swingRight(-37,700);
    MyChassis.goStraight(16,6,900,-9999);   // 走到 Goal
    MyLift.SetLift(false,300); // 升降機 下降
    wait(0.3,sec);
    MyChassis.turnAroundClockwise(0,2000);
    Claw.spin(forward,-12,volt); // 開爪
    wait(0.5,sec);
    // 後退夾線上 Pin + Cup 1
    MyChassis.goStraight(-7,700);   
    Claw.stop(coast);
    MyLift.SetLift(false,300); // 升降機 到底
    MyChassis.turn(-56,500);
    Claw.spin(forward,12,volt);
    MyChassis.goStraight(19,7,800,-9999); // 吸到 Pin + Cup
    // 放到 Goal
    MyLift.SetLift(true,400); // 升降機 抬高 
    MyChassis.turn(80,1000);
    Claw.stop(coast);
    MyChassis.goStraight(14.3,6,700,-9999); // 走到 Goal
    wait(0.5,sec);
    MyLift.SetLift(false,400); // 升降機 下降
    MyChassis.turnAroundClockwise(135,2000);
    Claw.spin(forward,-12,volt);    
    MyChassis.goStraight(-9,1000);
    Claw.stop(coast);    
    /*           
    
   

    



    // 夾線上第二顆 Pin + Cup 2
    
    MyChassis.turn(45,1000);
    MyChassis.goStraight(15,6,1000,-9999);
    // 放到 Goal 
    MyChassis.turn(180,1000);
    MyChassis.goStraight(15.5,1000);
    MyChassis.turnAroundClockwise(180,1000);*/
/*
    // 夾牆邊
    MyChassis.DriveIMU.setHeading(180,deg);
    wait(0.5,sec);
    MyChassis.goStraight(-5,1000);
    MyChassis.swingLift(135,1000);
    MyChassis.goStraight(14.5,5,1000,-9999);
    MyChassis.swingRight(125,1000);
*/
    autoStop();
}