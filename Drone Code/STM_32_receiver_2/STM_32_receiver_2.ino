int32_t ch1_start, ch1_stop,ch1;
void setup() {
Serial.begin(57600);
Timer2.attachCompare1Interrupt(ch_1_int);
TIMER2_BASE->CR1 = TIMER_CR1_CEN;//CR1-- control register 1 --main kaj timer on/off control kora---LSB 0 hole off ---LSB  1 hole on---TIMER_CR1_CEN->macro ---value = 0x0001
TIMER2_BASE->CR2 = 0;//CR2-- cobntrol register 2 --extra kaj ja lagbe na tai off kore
TIMER2_BASE->SMCR = 0;//SMCR-slave master control register-- external timer ke master hisebe use korte use kora hoi ---ekhane TIMER2 nijei master tai off kora
TIMER2_BASE->DIER = TIMER_DIER_CC1IE;// DIER--DMA/Interrupt Enable register--interrupt control korte use kora hoi--TIMER_DIER_CC1IE--macro--0x0002--interrupt enable kore
TIMER2_BASE->EGR = 0;//EGR--Event generating register --event generate kore--ekhane lagbe na tai off
TIMER2_BASE->CCMR1 = TIMER_CCMR1_CC1S_INPUT_TI1;//CCMR1-capture compare mude register--TIMER capture korbe naki compare korbe eta detect korbe--ekhane capture mode lage--TIMER_CCMR1_CC1S_INPUT_TI1--eta diye TI1-timer input 1 diye input neoya hoi

TIMER2_BASE->CCMR2 =0;//CCMR1- ch1 and ch2 er jonno lage ar CCMR2 ch3 ar ch4 er jonno ekhane ch3-4 lagche na tai eta off kora
TIMER2_BASE->CCER = TIMER_CCER_CC1E;//CCER-Capcture compare enable register--eta diye capture compare enable kora hoi--TIMER_CCER_CC1E--eta ekta macro--value--0x0001-eta channel 1 er capture/compare k enable kore
TIMER2_BASE->PSC = 71;//PSC-prescaler register--onek somoi timer druto clock pai setake dhire korte use kora hoi---PSC=71 ortho input clock ke 71+1=72 diye vag korbe--etar ortho age jodi 72Mhz count korto tahole ekhon 1Mhz count korbe
TIMER2_BASE->ARR  = 0xFFFF;//ARR-auto reload register--eta max count value set kore---ekhane eta 0xFFF set kora jeta decimal a 65535--tarmane eta 0 theke 65536 porjonto count korbe--orthat 65.535 milisecond a counter rollover korbe
TIMER2_BASE->DCR = 0;// DCR-DMA control register--DMA-Direct Memory Access--DCR --etar kaj timer er data transfer kora --ekhane seta off kora.



}

void loop() {
  Serial.println(ch1);

}

void ch_1_int(){
  if(0b1 & GPIOA_BASE->IDR){
    ch1_start = TIMER2_BASE->CCR1;
    TIMER2_BASE->CCER |= TIMER_CCER_CC1P;
  }
  else{

    ch1 = TIMER2_BASE->CCR1 - ch1_start;
    TIMER2_BASE->CCER &= ~TIMER_CCER_CC1P;;
  }
}
