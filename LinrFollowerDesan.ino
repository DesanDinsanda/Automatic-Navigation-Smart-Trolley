#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <I2CKeyPad.h>

//keypad and LCD address
#define KEYPAD_ADDRESS 0x20
#define LCD_ADDRESS 0x27

//ultrasonic
#define trigPin A0
#define echoPin A1

LiquidCrystal_I2C lcd(LCD_ADDRESS, 16, 2);
I2CKeyPad keyPad(KEYPAD_ADDRESS);

String inputCode = "";
String inputItem = "";
String previousInputCode = "";
bool readyToMove = false;
bool junctionFound = false;
bool goToNext = false;

long duration;
int distance;




//IR
#define IR1 8
#define IR2 9
#define IR3 10
#define IR4 11
#define IR5 12

//Left Moter
#define LMF 2
#define LMB 4
#define LMS 3

//Right Motor
#define RMF 6
#define RMB 7
#define RMS 5

int motorSpeed = 110;
int maxSpeed = 255;

int irValue[5] = {0,0,0,0,0};
int irWeight[5] = {-20,-10,0,10,20};

int lmsNew = 0;
int rmsNew = 0;
int changedSpeed;

//PID Controlls
int P;
int I;
int D;
int error = 0;
int previousError = 0;
float Kp = 2;
float Ki = 0.0;
float Kd = 4.5;


void setup() {
  pinMode(IR1, INPUT);
  pinMode(IR2, INPUT);
  pinMode(IR3, INPUT);
  pinMode(IR4, INPUT);
  pinMode(IR5, INPUT);

  pinMode(LMF, OUTPUT);
  pinMode(LMB, OUTPUT);
  pinMode(LMS, OUTPUT);

  pinMode(RMF, OUTPUT);
  pinMode(RMB, OUTPUT);
  pinMode(RMS, OUTPUT);

  //LCD and Keypad
  Wire.begin();
  lcd.begin();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Enter Item Code");
  lcd.setCursor(0, 1);

  keyPad.begin();
  keyPad.loadKeyMap("123A456B789C*0#DN");

  //ultrasonic
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  


}

void loop() {

  getIrValues();
  pidControl();
  getKeypadInput();
  ultrasonicControll();
  if(readyToMove){

    //Home to 1
    if(inputCode == "1" && previousInputCode == "" ){
    moveForward();
    setSpeed();
    if( irValue[2] == 1 && irValue[3] == 1 && irValue[4] == 1 && irValue[0] == 1 && irValue[1] == 1){

      moveLeft();
      junctionFound = true;
      delay(500);
      
      
      moveForward();
      setSpeed();
    
    }
    else if( junctionFound && irValue[0] == 1   ){
      stop();
      clearDisplay();
      junctionFound = false;
      goToNext = true;
      previousInputCode = "1";

    }
  }

  //1 to 3;
  if(inputCode == "3" && previousInputCode == "1" ){
    moveForward();
    setSpeed();
  if(goToNext == true && irValue[0] == 1){
    moveRightFromEnd();
    delay(1000);
    goToNext = false;
  }

     if( irValue[2] == 1 && irValue[3] == 1 && irValue[4] == 1 && irValue[0] == 1 && irValue[1] == 1){

      moveLeft();
      delay(500);
      junctionFound = true;
      moveForward();
      setSpeed();
    
    }
    else if( junctionFound && irValue[0] == 1 ){
      stop();
      clearDisplay();
      junctionFound = false;
      goToNext = true;
      previousInputCode = "3";
    }
  }

  //1 to home;
  if(inputCode == "0" && previousInputCode == "1" ){
    moveForward();
    setSpeed();
  if(goToNext == true && irValue[0] == 1){
    moveRightFromEnd();
    delay(1000);
    goToNext = false;
  }

     if( irValue[1] == 1 && irValue[2] == 1 && irValue[3] == 1 && irValue[0] == 1 && irValue[4] == 1){

      moveRight();
      delay(700);
      junctionFound = true;
      moveForward();
      setSpeed();
    
    }
    else if( junctionFound && irValue[0] == 1 ){
      stop();
      clearDisplay();
      junctionFound = false;
      goToNext = true;
      previousInputCode = "0";
    }
  }

  //1 to 2;
  if(inputCode == "2" && previousInputCode == "1" ){
    moveForward();
    setSpeed();
  if(goToNext == true && irValue[0] == 1){
    moveRightFromEnd();
    delay(1000);
    goToNext = false;
  }

     if( irValue[2] == 1 && irValue[3] == 1 && irValue[4] == 1 && irValue[0] == 1 && irValue[1] == 1){
      junctionFound = true;
      moveForward();
      setSpeed();
    
    }
    else if( junctionFound && irValue[0] == 1 ){
      stop();
      clearDisplay();
      junctionFound = false;
      goToNext = true;
      previousInputCode = "2";
    }
  }


    //Home to 2
    if(inputCode == "2" && previousInputCode == "" ){
    moveForward();
    setSpeed();
    if( irValue[2] == 1 && irValue[3] == 1 && irValue[4] == 1 && irValue[0] == 1 && irValue[1] == 1){
    
      moveRight();
      delay(700);
      junctionFound = true;
      
      moveForward();
      setSpeed();
    
    }
    else if( junctionFound && irValue[0] == 1 ){
      stop();
      clearDisplay();
      junctionFound = false;
      goToNext = true;
      previousInputCode = "2";

    }
  }

  //2 to 0;
  if(inputCode == "0" && previousInputCode == "2" ){
    moveForward();
    setSpeed();
  if(goToNext == true && irValue[0] == 1){
    moveRightFromEnd();
    delay(1000);
    goToNext = false;
  }

     if( irValue[2] == 1 && irValue[3] == 1 && irValue[4] == 1 && irValue[0] == 1 && irValue[1] == 1){

      moveLeft();
      delay(500);
      junctionFound = true;
      moveForward();
      setSpeed();
    
    }
    else if( junctionFound && irValue[0] == 1 ){
      stop();
      clearDisplay();
      junctionFound = false;
      goToNext = true;
      previousInputCode = "0";
    }
  }

  //2 to 3;
  if(inputCode == "3" && previousInputCode == "2" ){
    moveForward();
    setSpeed();
  if(goToNext == true && irValue[0] == 1){
    moveRightFromEnd();
    delay(1000);
    goToNext = false;
  }

     if( irValue[2] == 1 && irValue[3] == 1 && irValue[4] == 1 && irValue[0] == 1 && irValue[1] == 1){

      moveRight();
      delay(700);
      junctionFound = true;
      moveForward();
      setSpeed();
    
    }
    else if( junctionFound && irValue[0] == 1 ){
      stop();
      clearDisplay();
      junctionFound = false;
      goToNext = true;
      previousInputCode = "3";
    }
  }

  //2 to 1;
  if(inputCode == "1" && previousInputCode == "2" ){
    moveForward();
    setSpeed();
  if(goToNext == true && irValue[0] == 1){
    moveRightFromEnd();
    delay(1000);
    goToNext = false;
  }

     if( irValue[2] == 1 && irValue[3] == 1 && irValue[4] == 1 && irValue[0] == 1 && irValue[1] == 1){
      junctionFound = true;
      moveForward();
      setSpeed();
    
    }
    else if( junctionFound && irValue[0] == 1 ){
      stop();
      clearDisplay();
      junctionFound = false;
      goToNext = true;
      previousInputCode = "1";
    }
  }

  //Home to 3
    if(inputCode == "3" && previousInputCode == "" ){
    moveForward();
    setSpeed();
    if( irValue[2] == 1 && irValue[3] == 1 && irValue[4] == 1 && irValue[0] == 1 && irValue[1] == 1){

      junctionFound = true;
      
      moveForward();
      setSpeed();
    
    }
    else if( junctionFound && irValue[0] == 1 ){
      stop();
      clearDisplay();
      junctionFound = false;
      goToNext = true;
      previousInputCode = "3";

    }
  }

  //3 to 2;
  if(inputCode == "2" && previousInputCode == "3" ){
    moveForward();
    setSpeed();
  if(goToNext == true && irValue[0] == 1){
    moveRightFromEnd();
    delay(1000);
    goToNext = false;
  }

     if( irValue[2] == 1 && irValue[3] == 1 && irValue[4] == 1 && irValue[0] == 1 && irValue[1] == 1){

      moveLeft();
      delay(500);
      junctionFound = true;
      moveForward();
      setSpeed();
    
    }
    else if( junctionFound && irValue[0] == 1 ){
      stop();
      clearDisplay();
      junctionFound = false;
      goToNext = true;
      previousInputCode = "2";
    }
  }

  //3 to 1
  if(inputCode == "1" && previousInputCode == "3" ){
    moveForward();
    setSpeed();
  if(goToNext == true && irValue[0] == 1){
    moveRightFromEnd();
    delay(1000);
    goToNext = false;
  }

     if( irValue[2] == 1 && irValue[3] == 1 && irValue[4] == 1 && irValue[0] == 1 && irValue[1] == 1){

      moveRight();
      delay(700);
      junctionFound = true;
      moveForward();
      setSpeed();
    
    }
    else if( junctionFound && irValue[0] == 1 ){
      stop();
      clearDisplay();
      junctionFound = false;
      goToNext = true;
      previousInputCode = "1";
    }
  }

  //3 to 0;
  if(inputCode == "0" && previousInputCode == "3" ){
    moveForward();
    setSpeed();
  if(goToNext == true && irValue[0] == 1){
    moveRightFromEnd();
    delay(1000);
    goToNext = false;
  }

     if( irValue[2] == 1 && irValue[3] == 1 && irValue[4] == 1 && irValue[0] == 1 && irValue[1] == 1){
      junctionFound = true;
      moveForward();
      setSpeed();
    
    }
    else if( junctionFound && irValue[0] == 1 ){
      stop();
      clearDisplay();
      junctionFound = false;
      goToNext = true;
      previousInputCode = "0";
    }
  }

  //0 to 1;
  if(inputCode == "1" && previousInputCode == "0" ){
    moveForward();
    setSpeed();
  if(goToNext == true && irValue[0] == 1){
    moveRightFromEnd();
    delay(1000);
    goToNext = false;
  }

     if( irValue[2] == 1 && irValue[3] == 1 && irValue[4] == 1 && irValue[0] == 1 && irValue[1] == 1){

      moveLeft();
      delay(500);
      junctionFound = true;
      moveForward();
      setSpeed();
    
    }
    else if( junctionFound && irValue[0] == 1 ){
      stop();
      clearDisplay();
      junctionFound = false;
      goToNext = true;
      previousInputCode = "1";
    }
  }

  //0 to 2;
  if(inputCode == "2" && previousInputCode == "0" ){
    moveForward();
    setSpeed();
  if(goToNext == true && irValue[0] == 1){
    moveRightFromEnd();
    delay(1000);
    goToNext = false;
  }

     if( irValue[2] == 1 && irValue[3] == 1 && irValue[4] == 1 && irValue[0] == 1 && irValue[1] == 1){

      moveRight();
      delay(700);
      junctionFound = true;
      moveForward();
      setSpeed();
    
    }
    else if( junctionFound && irValue[0] == 1 ){
      stop();
      clearDisplay();
      junctionFound = false;
      goToNext = true;
      previousInputCode = "2";
    }
  }

  //0 to 3;
  if(inputCode == "3" && previousInputCode == "0" ){
    moveForward();
    setSpeed();
  if(goToNext == true && irValue[0] == 1){
    moveRightFromEnd();
    delay(1000);
    goToNext = false;
  }

     if( irValue[2] == 1 && irValue[3] == 1 && irValue[4] == 1 && irValue[0] == 1 && irValue[1] == 1){
      junctionFound = true;
      moveForward();
      setSpeed();
    
    }
    else if( junctionFound && irValue[0] == 1 ){
      stop();
      clearDisplay();
      junctionFound = false;
      goToNext = true;
      previousInputCode = "3";
    }
  }
  }
  
  
  

}

void getIrValues(){
  irValue[0] = digitalRead(IR1);
  irValue[1] = digitalRead(IR2);
  irValue[2] = digitalRead(IR3);
  irValue[3] = digitalRead(IR4);
  irValue[4] = digitalRead(IR5);
}

void pidControl(){
  error = 0;
  for(int i=0; i<=4; i++){
    error = error + (irWeight[i] * irValue[i]);
  }
  P = error;
  I = I + error;
  D = error - previousError;
  previousError = error;

  changedSpeed = (Kp*P + Ki*I + Kd*D);
  lmsNew = motorSpeed - changedSpeed;
  rmsNew = motorSpeed + changedSpeed;

  if(lmsNew<0){
    lmsNew = 0;
  }
  if(rmsNew<0){
    rmsNew = 0;
  }
  if(lmsNew>maxSpeed){
    lmsNew = maxSpeed;
  }
  if(rmsNew>maxSpeed){
    rmsNew = maxSpeed;
  }
}

void setSpeed(){
  analogWrite(LMS, lmsNew);
  analogWrite(RMS, rmsNew);

}

void moveForward(){
  digitalWrite(LMF, 1);
  digitalWrite(LMB, 0);
  digitalWrite(RMF, 1);
  digitalWrite(RMB, 0);
  
}

void moveLeft(){
  digitalWrite(LMF, 0);
  digitalWrite(LMB, 0);
  digitalWrite(RMF, 1);
  digitalWrite(RMB, 0);
  analogWrite(RMS, 180);
}

void moveRight(){
  digitalWrite(LMF, 1);
  digitalWrite(LMB, 0);
  digitalWrite(RMF, 0);
  digitalWrite(RMB, 0);
  analogWrite(LMS, 180);
}

void stop(){
  digitalWrite(LMF,0);
  digitalWrite(LMB,0);
  digitalWrite(RMF,0);
  digitalWrite(RMB,0);
}

//function for keypad and lcd

void getKeypadInput(){
  if(keyPad.isPressed()){
    char key = keyPad.getChar();

    //if # is pressed, finish input
    if(key == '#'){
      if(inputCode.length() > 0){
        lcd.clear();
        lcd.setCursor(0, 0);
        if(inputCode == "0"){
          inputItem = "Entrance";
        } else if(inputCode == "1"){
          inputItem = "Milk";
        }
        else if(inputCode == "2"){
          inputItem = "Cake";
        }
         else if(inputCode == "3"){
          inputItem = "Apple";
        }
        lcd.print("Going to: " + inputItem);
        readyToMove = true;

        //Reset for nect input
        // delay(2000);
        // inputCode = "";
        // lcd.clear();
        // lcd.setCursor(0, 0);
        // lcd.print("Enter Item Code");
        // lcd.setCursor(0, 1);

      }
    } else if(key >= '0' && key <= '9'){
      if(inputCode.length() < 16){
        inputCode += key;
        lcd.print(key);
      }
    }

    //Clear input
    else if(key == '*'){
      inputCode = "";
      lcd.setCursor(0, 1);
      lcd.print("                ");
      lcd.setCursor(0, 1);

    }

    //wait until key is released
    while(keyPad.isPressed()){
      delay(10);
    }

  }
}

void clearDisplay(){
  readyToMove = false;
  inputCode = "";
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Enter Item Code");
  lcd.setCursor(0, 1);
}

// void turnLeftWhileMiddle(){
//   while(irValue[2] == 1 ){
//   digitalWrite(LMF, 0);
//   digitalWrite(LMB, 0);
//   digitalWrite(RMF, 1);
//   digitalWrite(RMB, 0);
//   analogWrite(RMS, 180);
//   }
  
// }
void turnLeftWhileMiddle(){
  unsigned long startTime = millis();
  do {
  getIrValues();
  digitalWrite(LMF, 0);
  digitalWrite(LMB, 0);
  digitalWrite(RMF, 1);
  digitalWrite(RMB, 0);
  analogWrite(RMS, 180);

  if(millis()-startTime >2000){
    break;
  }
  }while(irValue[2] == 1  );
  
}

void turnLeftWhile5(){
  while(irValue[4] == 1 ){
  digitalWrite(LMF, 0);
  digitalWrite(LMB, 0);
  digitalWrite(RMF, 1);
  digitalWrite(RMB, 0);
  analogWrite(RMS, 180);
}
}

void turnRightWhileMiddle(){
  while(irValue[2] == 1 && irValue[0] == 0 && irValue[1] == 0 && irValue[3] == 0 && irValue[4] == 0 ){
  digitalWrite(LMF, 1);
  digitalWrite(LMB, 0);
  digitalWrite(RMF, 0);
  digitalWrite(RMB, 0);
  analogWrite(LMS, 180);
  }
}

void moveLeftFromEnd(){
  digitalWrite(LMF, 0);
  digitalWrite(LMB, 1);
  digitalWrite(RMF, 1);
  digitalWrite(RMB, 0);
  analogWrite(RMS, 180);
  analogWrite(LMS, 180);
}
void moveRightFromEnd(){
  digitalWrite(LMF, 0);
  digitalWrite(LMB, 1);
  digitalWrite(RMF, 1);
  digitalWrite(RMB, 0);
  analogWrite(RMS, 160);
  analogWrite(LMS, 160);
}

void ultrasonicControll(){
  while(true){
    digitalWrite(trigPin, 0);
    delayMicroseconds(2);

    digitalWrite(trigPin, 1);
    delayMicroseconds(10);
    digitalWrite(trigPin, 0);

    duration = pulseIn(echoPin, 1);
    distance = duration * 0.034/2;
    if(distance >=15){
      break;
    }
    stop();
  }
}


