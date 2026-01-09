#define BLYNK_TEMPLATE_ID   "TMPL6IbtPA814"
#define BLYNK_TEMPLATE_NAME "Pendeteksi Gas MQ2"
#define BLYNK_AUTH_TOKEN    "7vkz15tKnPw_czu3QPZ1Ya6BXvtEuyaY"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "Kuota Free";
char pass[] = "ananggggg";

const int mq2_analog = 34; // MQ-2 AO
const int ledMerah   = 23; // LED D23

// threshold gas
const int GAS_BOCOR = 2500;

BlynkTimer timer;

void sendToBlynk() {
  int gasValue = analogRead(mq2_analog);

  Serial.print("MQ-2: ");
  Serial.println(gasValue);

  // kirim ke Blynk (V1)
  Blynk.virtualWrite(V1, gasValue);

  // kontrol LED
  if (gasValue >= GAS_BOCOR) {
    digitalWrite(ledMerah, HIGH); // LED NYALA
  } else {
    digitalWrite(ledMerah, LOW);  // LED MATI
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(ledMerah, OUTPUT);    
  digitalWrite(ledMerah, LOW);

  Serial.println("Connecting to Blynk...");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(500L, sendToBlynk);
}

void loop() {
  Blynk.run();
  timer.run();
}
