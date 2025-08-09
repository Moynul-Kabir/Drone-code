unsigned long counter_1, counter_2, counter_3, counter_4, current_count;
byte last_CH1_state, last_CH2_state, last_CH3_state, last_CH4_state;
int receiver_input[5];

void setup() {
  Serial.begin(9600);
  PCICR |= (1 << PCIE0);      
  PCMSK0 |= (1 << PCINT0);    
}

void loop() {
  Serial.print("Ch1: ");
  Serial.println(receiver_input[1]);
  delay(100); // Add a small delay to make the output more readable
}

ISR(PCINT0_vect) {
  current_count = micros();

  if (PINB & B00000001) {  // If pin is HIGH
    if (last_CH1_state == 0) {
      last_CH1_state = 1;
      counter_1 = current_count;
    }
  } else {                 // If pin is LOW
    if (last_CH1_state == 1) {
      last_CH1_state = 0;
      receiver_input[1] = current_count - counter_1;
    }
  }
}
