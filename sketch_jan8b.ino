#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

#define trig1 23
#define echo1 35
#define trig2 21
#define echo2 34
#define trig3 17
#define echo3 16
#define trig4 4
#define echo4 2
#define r1 0
#define g1 19
#define trig5 15
#define echo5 13
#define r2 22
#define g2 32
#define trig6 5
#define echo6 18
#define r3 14
#define g3 12
#define trig7 33
#define echo7 25
#define r4 26
#define g4 27
#define SOUND_SPEED 0.034

float d1, d2, d3, d4, d5, d6, d7;
int x = 0;
int y = 0;

unsigned long previousMillis = 0;
const long interval = 30000;
bool redOn = true;

const char* ssid = "Etisalat 4G Router-2485";      
const char* password = "2s4xbcb7";  
const char* scriptUrl = "https://script.google.com/macros/s/AKfycbzKZZW8DEua3BN34sKyzWrabCjmm7oEXmi4wVUQUZ58DgN072yeLs7Ap6WyDHRzgjQ/exec";   

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
  pinMode(trig1, OUTPUT); pinMode(echo1, INPUT);
  pinMode(trig2, OUTPUT); pinMode(echo2, INPUT);
  pinMode(trig3, OUTPUT); pinMode(echo3, INPUT);
  pinMode(trig4, OUTPUT); pinMode(echo4, INPUT);
  pinMode(trig5, OUTPUT); pinMode(echo5, INPUT);
  pinMode(trig6, OUTPUT); pinMode(echo6, INPUT);
  pinMode(trig7, OUTPUT); pinMode(echo7, INPUT);
  pinMode(r1, OUTPUT); pinMode(g1, OUTPUT);
  pinMode(r2, OUTPUT); pinMode(g2, OUTPUT);
  pinMode(r3, OUTPUT); pinMode(g3, OUTPUT);
  pinMode(r4, OUTPUT); pinMode(g4, OUTPUT);
}

void loop() {

  d1 = readDistance(trig1, echo1);
  d2 = readDistance(trig2, echo2);
  d3 = readDistance(trig3, echo3);
  d4 = readDistance(trig4, echo4);
  d5 = readDistance(trig5, echo5);
  d6 = readDistance(trig6, echo6);
  d7 = readDistance(trig7, echo7);
  sendDataToSheet(d1, d2, d3, d4, d5, d6, d7);
  traffic();
  delay(300); 
}

float readDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 30000);
  if (duration == 0) return -1;
  return duration * SOUND_SPEED / 2;
}

void traffic() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    redOn = !redOn;
    if (redOn) {
      digitalWrite(r1, HIGH);
      digitalWrite(g1, LOW);
    } else {
      digitalWrite(r1, LOW);
      digitalWrite(g1, HIGH);
    }
  }
}

void sendDataToSheet(float d1, float d2, float d3, float d4, float d5, float d6, float d7) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = String(scriptUrl) + "?d1=" + String(d1) + "&d2=" + String(d2) +
                 "&d3=" + String(d3) + "&d4=" + String(d4) + "&d5=" + String(d5) +
                 "&d6=" + String(d6) + "&d7=" + String(d7);
    http.begin(url);
    int httpResponseCode = http.GET();
    if (httpResponseCode > 0) {
      String response = http.getString();
      Serial.println("Orders received: " + response);
      applyOrders(response);
    } else {
      Serial.println("Error sending data: " + String(httpResponseCode));
    }
    http.end();
  } else {
    Serial.println("WiFi not connected");
  }
}

void applyOrders(String response) {
  if (response.indexOf("PAIR1=1") >= 0) {
    digitalWrite(r2, LOW); digitalWrite(g2, HIGH);
  } else if (response.indexOf("PAIR1=0") >= 0) {
    digitalWrite(r2, HIGH); digitalWrite(g2, LOW);
  }
  if (response.indexOf("PAIR2=1") >= 0) {
    digitalWrite(r3, LOW); digitalWrite(g3, HIGH);
  } else if (response.indexOf("PAIR2=0") >= 0) {
    digitalWrite(r3, HIGH); digitalWrite(g3, LOW);
  }
  if (response.indexOf("PAIR3=1") >= 0) {
    digitalWrite(r4, LOW); digitalWrite(g4, HIGH);
  } else if (response.indexOf("PAIR3=0") >= 0) {
    digitalWrite(r4, HIGH); digitalWrite(g4, LOW);
  }
}
