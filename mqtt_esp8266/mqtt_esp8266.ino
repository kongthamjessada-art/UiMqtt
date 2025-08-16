
#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>
//dht22
const int DHTPIN =D5;      
#define DHTTYPE DHT22    // DHT 22 (AM2302)

DHT dht(DHTPIN, DHTTYPE);
// wifi
const char* ssid = "Jessada_2.4GHz";
const char* password = "0807466560";
// mqtt
const char* mqtt_server = "mqtt-dashboard.com";
const char* topic_sub = "esp8266/control";
const char* topic_pub_temp="esp8266/dht22/temp";

WiFiClient espClient;
PubSubClient client(espClient);

unsigned long lastMsg = 0;
#define MSG_BUFFER_SIZE	(50)
char msg[MSG_BUFFER_SIZE];
int value = 0;

void setup_wifi() {
  // ---------------------------------------
  delay(10);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);
  //----------------------------------------
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  randomSeed(micros());

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

void callback(char* topic, byte* payload, unsigned int length) {
  String message;
  for (int i = 0; i < length; i++) {
    message +=(char)payload[i];
  }
  Serial.print("Message:");
  Serial.println(message);

  if (message == "ON") {
    digitalWrite(BUILTIN_LED, LOW);   //ON
  } else if(message == "OFF"){
    digitalWrite(BUILTIN_LED, HIGH);  // LED off 
  }

}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    String clientId = "ESP8266Client-";
    clientId += String(random(0xffff), HEX);
    // Attempt to connect
    if (client.connect(clientId.c_str())) {
      Serial.println("connected");
      // Once connected, publish an announcement...
      client.publish("esp8266/dht22/temp","OK");
      // ... and resubscribe
      client.subscribe(topic_sub);
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      // Wait 5 seconds before retrying
      delay(5000);
    }
  }
}

void setup() {
  pinMode(BUILTIN_LED, OUTPUT);     // Initialize the BUILTIN_LED pin as an output
  digitalWrite(BUILTIN_LED, LOW); 
  Serial.begin(115200);
  setup_wifi();
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);
}

void loop() {
  dht.begin();

  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  float temp = dht.readTemperature();
  if(!isnan(temp)){
    char tempStr[8];
    dtostrf(temp,1,2,tempStr);
    client.publish("esp8266/dht22/temp",tempStr);
  }


  delay(1000);  // Wait 2 seconds between readings

}








  // unsigned long now = millis();
  //   if(!isnan(temp)){
  //     char tempStr[8];
  //     dtostrf(temp,1,2,tempStr);
  //     client.publish(topic_pub_temp,tempStr);
  //     snprintf (msg, MSG_BUFFER_SIZE, "Temp #%ld", tempStr);
  //     Serial.print("Publish message:");
  //     Serial.println(msg);
  //     client.publish("esp8266/dht22/temp",msg);
  //   }
    


  // unsigned long now = millis();
  // if (now - lastMsg > 2000) {
  //   lastMsg = now;
  //   ++value;
  //   snprintf (msg, MSG_BUFFER_SIZE, "Temp #%ld", value);
  //   Serial.print("Publish message: ");
  //   Serial.println(msg);
  //   client.publish("test/temp", msg);
  // }
  // if(value==100){
  //   value=0;
  // }
