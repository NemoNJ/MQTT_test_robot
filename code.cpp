#include <WiFi.h>
#include <MQTT.h>
#define motor_R1  22
#define motor_R2  23
#define motor_L1  18
#define motor_L2  19
#define led_on    2     
bool turn = true;
const char ssid[] = "";
const char pass[] = "";
String status;//initial state
const char mqtt_broker[]="test.mosquitto.org";
const char mqtt_topic[]="group1/practice/command";
const char mqtt_client_id[]="arduino_group_1"; // must change this string to a unique value
int MQTT_PORT=1883;
WiFiClient net;
MQTTClient client;
void connect() {
  Serial.print("checking wifi...");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(1000);
  }
  Serial.print("\nconnecting...");
  while (!client.connect(mqtt_client_id)) {  
    Serial.print(".");
    delay(1000);
  }
  Serial.println("\nconnected!");
  client.subscribe(mqtt_topic);
  // client.unsubscribe("/hello");
}
void messageReceived(String &topic, String &payload) {
  Serial.println("incoming: " + topic + " - " + payload);
    status = payload;  
}
void CheckWIFI() {
  if (WiFi.status() == WL_CONNECTED) {
    digitalWrite(led_on, HIGH);
  } else {
    digitalWrite(led_on, LOW);
  }
}
void setup(){
  Serial.begin(9600);
  WiFi.begin(ssid, pass);
  // Note: Local domain names (e.g. "Computer.local" on OSX) are not supported
  // by Arduino. You need to set the IP address directly.
  client.begin(mqtt_broker, MQTT_PORT, net);
  client.onMessage(messageReceived);
  connect();
   pinMode(motor_R1,OUTPUT);
   pinMode(motor_R2,OUTPUT);
   pinMode(motor_L1,OUTPUT);
   pinMode(motor_L2,OUTPUT);
   pinMode(led_on,OUTPUT);
}
void Press_Button(){
  client.loop();
  delay(10);  // <- fixes some issues with WiFi stability
  if (!client.connected()) {
    connect();
  }
  Serial.println("THIS STATUS NOW");
  Serial.println(status);
  if(status == "forward" ){
    digitalWrite(motor_R1,HIGH);
    digitalWrite(motor_R2,LOW);
    digitalWrite(motor_L1,HIGH);
    digitalWrite(motor_L2,LOW);
  }else if(status == "right"){
    digitalWrite(motor_R1,LOW);
    digitalWrite(motor_R2,HIGH);
    digitalWrite(motor_L1,HIGH);
    digitalWrite(motor_L2,LOW);
  }else if(status == "left"){
    digitalWrite(motor_R1,HIGH);
    digitalWrite(motor_R2,LOW);
    digitalWrite(motor_L1,LOW);
    digitalWrite(motor_L2,HIGH);
  }else if(status == "back"){
    digitalWrite(motor_R1,LOW);
    digitalWrite(motor_R2,HIGH);
    digitalWrite(motor_L1,LOW);
    digitalWrite(motor_L2,HIGH);
  }else if(status == "stop"){
    digitalWrite(motor_R1,LOW);
    digitalWrite(motor_R2,LOW);
    digitalWrite(motor_L1,LOW);
    digitalWrite(motor_L2,LOW);
  }else{
    digitalWrite(motor_R1,LOW);
    digitalWrite(motor_R2,LOW);
    digitalWrite(motor_L1,LOW);
    digitalWrite(motor_L2,LOW);
  }
}
void loop(){
  CheckWIFI();
   Press_Button();
}
