#define BLYNK_TEMPLATE_ID "TMPL6FEhDIcWf"
#define BLYNK_TEMPLATE_NAME "2207111 Seven Segment Display"
#define BLYNK_AUTH_TOKEN "KuOrU_Mq3kNZOCIt8jyIJ9dsP5q92D8l"
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "Wokwi-GUEST";
char pass[] = "";

// 7-seg pins
int seg[] = {23, 22, 21, 19, 18, 4, 5};

// number map (common cathode)
int num[10][7] = {
  {1,1,1,1,1,1,0}, // 0
  {0,1,1,0,0,0,0}, // 1
  {1,1,0,1,1,0,1}, // 2
  {1,1,1,1,0,0,1}, // 3
  {0,1,1,0,0,1,1}, // 4
  {1,0,1,1,0,1,1}, // 5
  {1,0,1,1,1,1,1}, // 6
  {1,1,1,0,0,0,0}, // 7
  {1,1,1,1,1,1,1}, // 8
  {1,1,1,1,0,1,1}  // 9
};

void showNumber(int n) {
  for (int i = 0; i < 7; i++) {
    digitalWrite(seg[i], num[n][i]);
  }
}

// 🔥 Blynk V0 handler
BLYNK_WRITE(V0)
{
  int value = param.asInt();
  showNumber(value);
}

void setup() {
  for (int i = 0; i < 7; i++) {
    pinMode(seg[i], OUTPUT);
  }

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop() {
  Blynk.run();
}