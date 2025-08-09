uint32_t now, input1,input1_prev,input2,input2_prev,input3,input3_prev,input4,input4_prev;
void setup() {
Serial.begin(115200);
attachInterrupt(PA0,ch1,CHANGE);
attachInterrupt(PA1,ch2,CHANGE);
attachInterrupt(PA2,ch3,CHANGE);
attachInterrupt(PA3,ch4,CHANGE);

}

void loop() {

  Serial.print("Ch1: ");Serial.print(input1);
  Serial.print(" Ch2: ");Serial.print(input2);
  Serial.print(" Ch3: ");Serial.print(input3);
  Serial.print(" Ch4: ");Serial.println(input4);

}

void ch1(){
now = micros();
if(gpio_read_bit(GPIOA, 0)){
  input1_prev = now;
}
else{
  input1 = now-input1_prev;
}

}

void ch2(){

now = micros();
if(gpio_read_bit(GPIOA, 1)){
  input2_prev = now;
}
else{
  input2 = now-input1_prev;
}

}
void ch3(){

now = micros();
if(gpio_read_bit(GPIOA, 2)){
  input3_prev = now;
}
else{
  input3 = now-input3_prev;
}

}
void ch4(){

now = micros();
if(gpio_read_bit(GPIOA, 3)){
  input4_prev = now;
}
else{
  input4 = now-input4_prev;
}

}