#include "vex.h"  

int TeamGoalPinCup = 400; 
int BlackGoalPinCup = 800; 
int DonwTime = 5;
const int PinCupHeight = 450;
const char* Score = "BlackGoal";
bool SCORE = false;
/*

Lift 最高 Position : 2580
Claw 最大 Position : 不需要 

Team Goal 第一顆需要升到的 Position : 380
BlackGoal 第一顆需要升到的 Position : 770
一顆 Pin + Cup 的Postiton : 400
Buff 要多少 : 200

*/

void autoInit()
{
    printf("Auto Start\n");
    Claw.setPosition(0,deg);
    toggle.setPosition(0,deg);
    Claw.setVelocity(100,pct);
    toggle.setVelocity(75,pct);
    MyLift.DRLift.setVelocity(100,pct);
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
 
// int FunScore() {
//     int Buff = 200; // 額外增高
//     while(1) {
//         if(SCORE){
//             SCORE = false;
//             if(strcmp(Score,"TeamGoal") == 0) {
//                 Lift.spinTo(TeamGoalPinCup + Buff,deg); // 略高
//             } else if(strcmp(Score,"BlackGoal") == 0) {
//                 Lift.spinTo(BlackGoalPinCup + Buff,deg);
//             }
//             wait(DonwTime,sec); 
//             if(strcmp(Score,"TeamGoal") == 0) {
//                 Lift.spinTo(TeamGoalPinCup,deg);
//                 TeamGoalPinCup += PinCupHeight; // 疊了一顆
//             } else if(strcmp(Score,"BlackGoal") == 0) {
//                 Lift.spinTo(BlackGoalPinCup,deg);
//                 BlackGoalPinCup += PinCupHeight;
//             }
//             wait(2,sec);
//             Claw.spin(forward,-100,pct); // 開爪
//             wait(2,sec);
//             Claw.stop(hold);            
//         }
//         wait(20,msec);
//     }
// }
void runCase(bool isLeft) { 
    int rev = (isLeft) ? 1:-1;
    autoInit();
    MyLift.SetLift(true,400);       // 同時升起升降機
    toggle.spinFor(forward,360,deg); // 轉 Toggle
    if(rev == 1) { // 轉到 Goal 的角度
        MyChassis.swingLift(38,800);   
    } else {
        MyChassis.swingRight(-38,800);
    }
    MyChassis.goStraight(16,35,1000,-9999);// 走到 Goal
    MyLift.SetLift(false,700);
    wait(0.7,sec);
    Claw.spin(forward,-12,volt);
    wait(0.5,sec);
    MyChassis.goStraight(-5.5,1000); // 後退一點
    Claw.stop(coast);
    MyChassis.turn(rev * -25,800);      // 轉到牆邊 Pin + Cup
    
    MyChassis.goStraight(3,1000); // 走到牆邊
    if(rev == 1) {
        MyChassis.swingRight(-73,1000); // 頂到牆
        Claw.spin(forward,-12,volt);
        // wait(0.3,sec);

        MyChassis.goStraight(2,1000);
        Claw.spin(forward,12,volt);
        wait(1,sec);
        MyLift.SetLift(true,500);
        MyChassis.swingRight(28,1000);         
    } else {
        MyChassis.swingLift(73,1000); // 頂到牆
        MyChassis.swingLift(-28,1000);   
    }
    
    
    MyChassis.goStraight(8,1000);// 走到 Goal
    Claw.stop(coast);
    MyLift.SetLift(false,500);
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
    runCase(true);
}
void runCase2() { // 聯隊 Goal 在右邊
    runCase(false);
}
void runCase3() {

}
void runCase4() {

}

void skills() {
    
}