int mt1 = 5;
int mt2 = 6;
int mt3 = 7;
int mt4 = 8;
int IRR = 11;
int IRL = 2;
int obstL = LOW;
int obstR = LOW;
int ENA = 9;
int ENB = 10;
int trig = 3;
int echo = 4;
int distance;
long time;

int motorspeed = 65; //(0-255)
void setup() {
  
  pinMode(mt1,OUTPUT);
  pinMode(mt2,OUTPUT);
  pinMode(mt3,OUTPUT);
  pinMode(mt4,OUTPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(IRL,INPUT);
  pinMode(IRR,INPUT);

  pinMode(trig,OUTPUT);
  pinMode(echo,INPUT);
  Serial.begin(9600);
}

void loop() {
  
  obstR = digitalRead(IRR);
  obstL = digitalRead(IRL);
  digitalWrite(trig,LOW);
  delay(2);
  digitalWrite(trig,HIGH);
  delay(500);
  digitalWrite(trig,LOW);
  
  time=pulseIn(echo,HIGH);
  distance= time* 0.034 /2;
  
  if(distance <=15){
    stop();
    Serial.println("stopped ULTRA SONIC");
  }
  else{
    if(obstR == 0 && obstL ==1){
      Serial.println("turning right");
      
      turnright();
    }
    else if(obstR == 1 && obstL == 0){
      Serial.println("turning left");
      turnleft();
    }
    else if(obstR == 0 && obstL == 0){
      Serial.println("moving forward");
      forward();
    }
    else{
      stop();
          Serial.println("stopped IR");

    }
  }
}

void turnleft(){
  digitalWrite(mt1,0);
  digitalWrite(mt2,1);
  
  digitalWrite(mt3,1);
  digitalWrite(mt4,0);
  
  analogWrite(ENA,motorspeed);
  analogWrite(ENB,motorspeed);
  }

void turnright(){
  digitalWrite(mt1,1);
  digitalWrite(mt2,0);
  
  digitalWrite(mt3,0);
  digitalWrite(mt4,1);
  
  analogWrite(ENA,motorspeed);
  analogWrite(ENB,motorspeed);
}

void stop(){
  digitalWrite(mt1,0);
  digitalWrite(mt2,0);
  
  digitalWrite(mt3,0);
  digitalWrite(mt4,0);
  
}

void forward(){
  digitalWrite(mt1,1);
  digitalWrite(mt2,0);
  
  digitalWrite(mt3,1);
  digitalWrite(mt4,0);

  analogWrite(ENA,motorspeed);
  analogWrite(ENB,motorspeed);
}