#include <Arduino.h>

#define LED1 8   // onboard LED (GPIO8 on ESP32-C3)
TaskHandle_t thread1;
TaskHandle_t thread2;

void printHello(void *pvParameters){
  while (1)
  {
    Serial.begin(9600);
  Serial.println("Hello");
  vTaskDelay(4000 / portTICK_PERIOD_MS);
  }
  
}
void printBye(void *pvParameters){
  while(1){
    Serial.begin(9600);
  Serial.println("Bye");
  vTaskDelay(5000 / portTICK_PERIOD_MS);
  }
  
}

void setup() {
  xTaskCreate(printHello,"Blink Task",   // Task name
    1024,           // Stack size
    NULL,           // Parameters
    2,              // Priority (1 = low, higher number = higher priority)
    &thread1          // Task handle
    );
    xTaskCreate(printBye,"Blink Task",   // Task name
    1024,           // Stack size
    NULL,           // Parameters
    1,              // Priority (1 = low, higher number = higher priority)
    &thread2          // Task handle
    );

}

void loop() {
  // Nothing here – tasks are running in parallel
}