// --- SÜRÜCÜ 1 PİNLERİ ---
const int pul1 = 2;
const int dir1 = 3;

// --- SÜRÜCÜ 2 PİNLERİ ---
const int pul2 = 5;
const int dir2 = 6;

// --- JOYSTICK PİNLERİ ---
const int joyY = A0; // İleri - Aşağı (Motor 1 kontrolü)
const int joyX = A1; // Sağ - Sol (Motor 2 kontrolü)

// --- ÖLÜ BÖLGE VE HIZ AYARLARI ---
const int merkezMin = 480;
const int merkezMax = 540;

const unsigned long minAralik = 400;   // Maksimum hız
const unsigned long maxAralik = 2500;  // Minimum hız

unsigned long sonAdimZamani1 = 0;
unsigned long sonAdimZamani2 = 0;
bool adimDurumu1 = false;
bool adimDurumu2 = false;

// --- SERIAL MONITOR ZAMANLAYICI ---
unsigned long sonYazdirmaZamani = 0;
const unsigned long yazdirmaAraligi = 200; // 200 ms'de bir yazdır (motoru yavaşlatmaz)

void setup() {
  Serial.begin(115200); // Serial Monitor sağ alt köşeden 115200 baud seçilmeli

  pinMode(pul1, OUTPUT);
  pinMode(dir1, OUTPUT);

  pinMode(pul2, OUTPUT);
  pinMode(dir2, OUTPUT);

  Serial.println("Sistem baslatildi. Joystick bekleniyor...");
}

void loop() {
  unsigned long suAnMikros = micros();
  unsigned long suAnMilis = millis();

  int yDeger = analogRead(joyY);
  int xDeger = analogRead(joyX);

  String motor1Durum = "DURUYOR";
  String motor2Durum = "DURUYOR";

  // ================= MOTOR 1 (Joystick İleri -> Sola, Aşağı -> Sağa) =================
  if (yDeger > merkezMax) {
    digitalWrite(dir1, LOW);
    motor1Durum = "SOLA DONUYOR (Ileri)";
    unsigned long aralik1 = map(yDeger, merkezMax, 1023, maxAralik, minAralik);
    if (suAnMikros - sonAdimZamani1 >= aralik1) {
      sonAdimZamani1 = suAnMikros;
      adimDurumu1 = !adimDurumu1;
      digitalWrite(pul1, adimDurumu1);
    }
  } 
  else if (yDeger < merkezMin) {
    digitalWrite(dir1, HIGH);
    motor1Durum = "SAGA DONUYOR (Asagi)";
    unsigned long aralik1 = map(yDeger, merkezMin, 0, maxAralik, minAralik);
    if (suAnMikros - sonAdimZamani1 >= aralik1) {
      sonAdimZamani1 = suAnMikros;
      adimDurumu1 = !adimDurumu1;
      digitalWrite(pul1, adimDurumu1);
    }
  }

  // ================= MOTOR 2 (Joystick Sağ / Sol) =================
  if (xDeger > merkezMax) {
    digitalWrite(dir2, LOW);
    motor2Durum = "YON 1 (Sag/Sol)";
    unsigned long aralik2 = map(xDeger, merkezMax, 1023, maxAralik, minAralik);
    if (suAnMikros - sonAdimZamani2 >= aralik2) {
      sonAdimZamani2 = suAnMikros;
      adimDurumu2 = !adimDurumu2;
      digitalWrite(pul2, adimDurumu2);
    }
  } 
  else if (xDeger < merkezMin) {
    digitalWrite(dir2, HIGH);
    motor2Durum = "YON 2 (Sag/Sol)";
    unsigned long aralik2 = map(xDeger, merkezMin, 0, maxAralik, minAralik);
    if (suAnMikros - sonAdimZamani2 >= aralik2) {
      sonAdimZamani2 = suAnMikros;
      adimDurumu2 = !adimDurumu2;
      digitalWrite(pul2, adimDurumu2);
    }
  }

  // ================= SERIAL MONITOR YAZDIRMA =================
  if (suAnMilis - sonYazdirmaZamani >= yazdirmaAraligi) {
    sonYazdirmaZamani = suAnMilis;

    Serial.print("Y (A0): ");
    Serial.print(yDeger);
    Serial.print(" [");
    Serial.print(motor1Durum);
    Serial.print("]   |   X (A1): ");
    Serial.print(xDeger);
    Serial.print(" [");
    Serial.print(motor2Durum);
    Serial.println("]");
  }
}