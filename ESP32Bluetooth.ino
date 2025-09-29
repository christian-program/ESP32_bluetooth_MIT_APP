#include "BluetoothSerial.h" 
#include <ZMPT101B.h>

#define DELAY 1000

// init Class:
BluetoothSerial ESP_BT; 

// init PINs: assign any pin on ESP32
const int led_pin_1 = 4;
const int zmptPin = 34;

bool noticationCourant = false;
bool notificationCoupure = false;

#define SENSITIVITY 500.0f
ZMPT101B voltageSensor(zmptPin, 50.0);

int incoming;                           // variable to store byte received from phone 
unsigned long now;                      // variable to store current "time" using millis() function
unsigned long time_button1;             // timestamp for button1 to 3 -> stores time when button is enabled

void setup() {
  Serial.begin(115200);
  ESP_BT.begin("LogosTV");        // Name of your Bluetooth interface -> will show up on your phone

 voltageSensor.setSensitivity(SENSITIVITY);
  pinMode (led_pin_1, OUTPUT);          // Define output ports to connect LEDs
}

 float getVoltage(){
   float voltage = voltageSensor.getRmsVoltage();
   return voltage;
  }

void loop() {
  
  float tension = getVoltage();
  if(tension >= 100 && tension <= 300){
    if(!noticationCourant){
      Serial.print("Voltage: ");
      Serial.print(tension);
      Serial.println(" V");
      ESP_BT.write(20); 
      delay(9000);
      digitalWrite(led_pin_1, HIGH);
      noticationCourant = true;
      }
    }else{ noticationCourant = false;}
    
    if(tension <= 99 && tension >= 0){
      if(!notificationCoupure) {
       ESP_BT.write(30);
      digitalWrite(led_pin_1, LOW);
      Serial.print("Voltage: ");
      Serial.print(tension);
      Serial.println(" V");
      notificationCoupure = true;
        }
      }else {notificationCoupure = false;}
      
  // -------------------- Receive Bluetooth signal ----------------------
  if (ESP_BT.available()) 
  {
    incoming = ESP_BT.read(); //Read what we receive and store in "incoming"

    // separate button ID from button value -> button ID is 10, 20, 30, etc, value is 1 or 0
    int button = floor(incoming / 10);
    int value = incoming % 10;
    
    switch (button) {
      case 1:  
        Serial.print("Button 1:"); Serial.println(value);
        digitalWrite(led_pin_1, value);
        if(value == 1)                                            // check if the button is switched on
          time_button1 = now;                                     // if button is switched on, write the current time to the timestamp
        break;
    }
  }
}
