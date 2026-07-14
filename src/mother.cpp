#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "MAX30105.h"
#include <esp_now.h>
#include <WiFi.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH,SCREEN_HEIGHT,&Wire,-1);

MAX30105 max30102;
#define IR_THRESHOLD 60000
#define IN1 25
#define IN2 26
#define BUTTON_PIN 33
#define BUZZER_PIN 27
#define PWM_CH 0
#define PWM_FREQ 200
#define PWM_RES 8

typedef struct { bool babyOnMat; char cryLabel[32]; } struct_message;
struct_message incomingMsg;

String cryBuffer[8]; int cryIndex=0; String averagedCry="None";
bool motherAwake=false; bool alertRunning=false; int alertStage=0;
unsigned long stageStart=0, fingerStartTime=0, awakeStartTime=0;
bool fingerTiming=false;

#define FINGER_CONFIRM_TIME 2000
#define AWAKE_HOLD_TIME 20000

void stopAll(){ledcWrite(PWM_CH,0);digitalWrite(BUZZER_PIN,LOW);alertRunning=false;alertStage=0;}

void updateDisplay(const char* mom,const char* alert,const char* cry){
  display.clearDisplay();display.setTextColor(WHITE);
  display.setTextSize(2);display.setCursor(0,0);display.print("Mom:");display.println(mom);
  display.setTextSize(1);display.setCursor(0,30);display.print("Cry: ");display.println(cry);
  display.setCursor(0,50);display.print("Alert: ");display.println(alert);
  display.display();
}

void OnDataRecv(const uint8_t *mac,const uint8_t *data,int len){
  memcpy(&incomingMsg,data,sizeof(incomingMsg));
  cryBuffer[cryIndex]=String(incomingMsg.cryLabel);
  cryIndex=(cryIndex+1)%8;
  int cCry=0,cHungry=0,cNoise=0;
  for(int i=0;i<8;i++){
    if(cryBuffer[i]=="Cry")cCry++;
    else if(cryBuffer[i]=="Hungry")cHungry++;
    else if(cryBuffer[i]=="Noise")cNoise++;
  }
  if(cCry>=cHungry&&cCry>=cNoise)averagedCry="Cry";
  else if(cHungry>=cCry&&cHungry>=cNoise)averagedCry="Hungry";
  else if(cNoise>0)averagedCry="Noise";
}

void setup(){
  Serial.begin(115200);
  pinMode(IN2,OUTPUT);digitalWrite(IN2,LOW);
  pinMode(BUZZER_PIN,OUTPUT);digitalWrite(BUZZER_PIN,LOW);
  pinMode(BUTTON_PIN,INPUT_PULLUP);
  ledcSetup(PWM_CH,PWM_FREQ,PWM_RES);ledcAttachPin(IN1,PWM_CH);
  Wire.begin(21,22);
  display.begin(SSD1306_SWITCHCAPVCC,0x3C);display.clearDisplay();display.display();
  max30102.begin(Wire,I2C_SPEED_FAST);max30102.setup();max30102.setPulseAmplitudeRed(0x1F);
  WiFi.mode(WIFI_STA);esp_now_init();esp_now_register_recv_cb(OnDataRecv);
}

void loop(){
  unsigned long now=millis();
  long ir=max30102.getIR();bool fingerNow=(ir>IR_THRESHOLD);
  if(fingerNow){if(!fingerTiming){fingerTiming=true;fingerStartTime=now;}
    if((now-fingerStartTime)>=FINGER_CONFIRM_TIME){motherAwake=true;awakeStartTime=now;}}
  else fingerTiming=false;
  if(motherAwake&&(now-awakeStartTime)>=AWAKE_HOLD_TIME)motherAwake=false;

  if(alertRunning&&motherAwake){stopAll();updateDisplay("AWAKE","STOPPED",averagedCry.c_str());return;}
  if(!alertRunning)updateDisplay(motherAwake?"AWAKE":"SLEEP","IDLE",averagedCry.c_str());

  if(!alertRunning){
    if(digitalRead(BUTTON_PIN)==LOW||((averagedCry=="Cry"||averagedCry=="Hungry")&&incomingMsg.babyOnMat)){
      alertRunning=true;alertStage=1;stageStart=now;ledcWrite(PWM_CH,80);
      updateDisplay("SLEEP","LEVEL 1",averagedCry.c_str());
    }
  }
  if(!alertRunning)return;
  unsigned long elapsed=now-stageStart;
  if(alertStage==1&&elapsed>=10000){ledcWrite(PWM_CH,0);alertStage=2;stageStart=now;}
  else if(alertStage==2&&elapsed>=2000){ledcWrite(PWM_CH,150);alertStage=3;stageStart=now;updateDisplay("SLEEP","LEVEL 2",averagedCry.c_str());}
  else if(alertStage==3&&elapsed>=10000){ledcWrite(PWM_CH,0);alertStage=4;stageStart=now;}
  else if(alertStage==4&&elapsed>=2000){ledcWrite(PWM_CH,255);alertStage=5;stageStart=now;updateDisplay("SLEEP","LEVEL 3",averagedCry.c_str());}
  else if(alertStage==5&&elapsed>=10000){ledcWrite(PWM_CH,0);digitalWrite(BUZZER_PIN,HIGH);alertStage=6;stageStart=now;updateDisplay("SLEEP","BUZZER",averagedCry.c_str());}
  else if(alertStage==6&&elapsed>=10000){digitalWrite(BUZZER_PIN,LOW);stopAll();}
}
