// void setup() {
// Serial.begin(9600);
// delay(1000);
// }
// void loop() {

// Serial.println("This is stm 32");
// delay(1000);

// }
float f_a;
void setup(){
Serial.begin(9600);
pinMode(PA0,OUTPUT);
pinMode(PA1,OUTPUT);
pinMode(PA2,OUTPUT);
pinMode(PA3,OUTPUT);
pinMode(PA4,OUTPUT);
pinMode(PA5,OUTPUT);

pinMode(PA6,OUTPUT);
pinMode(PA7,OUTPUT);

pinMode(PB6,OUTPUT);
pinMode(PB7,OUTPUT);

pinMode(PB8,OUTPUT);
pinMode(PB9,OUTPUT);



}

void loop(){



digitalWrite(PA0,HIGH);
digitalWrite(PA1,HIGH);
digitalWrite(PA2,HIGH);
digitalWrite(PA3,HIGH);
digitalWrite(PA4,HIGH);
digitalWrite(PA5,HIGH);
digitalWrite(PA6,HIGH);
digitalWrite(PA7,HIGH);

digitalWrite(PB6,HIGH);
digitalWrite(PB7,HIGH);
digitalWrite(PB8,HIGH);
digitalWrite(PB9,HIGH);


}