#include <Arduino.h>
void adc_begin(void){
  ADMUX|=(1<<REFS0);
  ADCSRA|=(1<<ADEN)|(1<<ADPS0)|(1<<ADPS1)|(1<<ADPS2);
}
uint16_t adc_read(uint8_t pin){
  ADMUX=(ADMUX&0b11110000)|(pin&0b00001111);
  ADCSRA|=(1<<ADSC);
  while(ADCSRA&(1<<ADSC));
  return ADC;
}
//we will set the timer as FASTPWM 
void set_timer(void){
  //the timer setup
  TCCR1A=(1<<WGM11)|(1<<COM1A1)|(1<<COM1B1);//we gonna use a non-inverting PWM with 8 as the prescaler why? 
  // why the OCR1 is 39999 we want the top value as 20 ms with clk speed of 16Mhz of the 328p and 50hz pwm by this formula (TOP=(clk_SPEED)/(8*50)-1) we will get 39999
  //and u may think why 39999 is bc first we used 16bit timer of the 328p and the time for the counter to count from 0 till 39999 it takes 20ms or 20000us
  //bc the servo expects this time with 50hz 
  //1ms=0 degree so the counter needs to count till 2000 this means 1ms till 3000 is 1.5 and 4000 is 2ms

  //1.5=90
  //2=180
  //and the rest is counted as low
  TCCR1B=( 1<<WGM12 )|(1<<WGM13)|(1<<CS11);
  ICR1=39999;//the top value that we want to count till this number
  //and also the pin that sends the   PWM should be a specific pin of the MCU look at the pinoutt of the arduino u see ~ symbol beside some pins means this pin can send a PWM
  //and the pin should be PB1 why when looking at the pinout of the uno or nano u see a arrow pointing to PB1 and it says TIMER OC1A
  DDRB|=(1<<PB1)|(1<<PB2);
}
//now to an important part which is the mapping like we wanna set the mapping from 0->1023 to 2000->4000 we just said why 
uint16_t servo_map(uint16_t val){
  //from 0-1023 to 2000-4000 ticks
  //we need to cast the val why ? bc without it it becomes 2mil something and thats wayy beyond 16bit so we need to cast and add an offsett of 2000
  return 2000 + ((uint32_t)val * 2000) / 1023;
}

void setup() {
 /// Serial.begin(9600);
  adc_begin();
  set_timer();
}

void loop() {
  ///////////X axis read
  uint16_t x_axis = adc_read(0);
  uint16_t servo_posX=servo_map(x_axis);
  OCR1A=servo_posX;
  /////////// Y axis read
  uint16_t y_axis=adc_read(1);
  uint16_t servo_posY=servo_map(y_axis);
  OCR1B=servo_posY;

  
  
}
