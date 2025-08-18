#include <Arduino.h>

#define LED1 8   // onboard LED (GPIO8 on ESP32-C3)
TaskHandle_t thread1;
TaskHandle_t thread2;
TaskHandle_t thread3;
TaskHandle_t thread4;

void printHello(void *pvParameters){
  for (;;)
  {
  Serial.println("Hello");
  vTaskDelay(4000 / portTICK_PERIOD_MS);
  }
  
}
void printBye(void *pvParameters){
  for (;;){
   
  Serial.println("Bye");
  vTaskDelay(5000 / portTICK_PERIOD_MS);
  }
  
}

void blinkLed(void *pvParameters){
  for (;;){
    

  digitalWrite(4,HIGH);
  vTaskDelay(2000/portTICK_PERIOD_MS);
  digitalWrite(4,LOW);
  vTaskDelay(2000/portTICK_PERIOD_MS);
  Serial.println("LED");
  }
  
}

void blinkLed_2(void *pvParameters){
  for (;;){
    

  digitalWrite(LED1,HIGH);
  vTaskDelay(2000/portTICK_PERIOD_MS);
  digitalWrite(LED1,LOW);
  vTaskDelay(2000/portTICK_PERIOD_MS);
  Serial.println("LED2");
  }
  
}

void setup() {
   Serial.begin(9600);
   pinMode(4,OUTPUT);
   pinMode(8, OUTPUT);
  xTaskCreate(printHello,"HELLO Task1",   // Task name
    1024,           // Stack size
    NULL,           // Parameters
    2,              // Priority (1 = low, higher number = higher priority)
    &thread1          // Task handle
    );

    xTaskCreate(printBye,"BYE Task 2",   // Task name
    1024,           // Stack size
    NULL,           // Parameters
    1,              // Priority (1 = low, higher number = higher priority)
    &thread2          // Task handle
    );

    xTaskCreate(blinkLed,"Blink LED",   // Task name
    1024,           // Stack size
    NULL,           // Parameters
    3,              // Priority (1 = low, higher number = higher priority)
    &thread3          // Task handle
    );
     xTaskCreate(blinkLed_2,"Blink LED 2",   // Task name
    1024,           // Stack size
    NULL,           // Parameters
    4,              // Priority (1 = low, higher number = higher priority)
    &thread4          // Task handle
    );

}

void loop() {
  // Nothing here – tasks are running in parallel
}