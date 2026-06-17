// ========================================================
// PROGRAM LINE FOLLOWER PURE PID - ESP32 & DRV8833
// ========================================================
// Nama : Farhan Maulana
// NIM  : 225443008
// Mata Kuliah : Elektonika
// Jurusan : Teknik Otomasi Manufaktur & Mekatronika
// Program Studi : Teknologi Rekayasa Informatika Industri
// Politeknik Manufaktur Bandung
// Tahun Ajaran : 2025/2026 (Semester Genap)

// ========== PIN MOTOR DRIVER DRV8833 ==========
#define AIN1 18
#define AIN2 5
#define BIN1 2
#define BIN2 4
#define STBY 15

// ========== PIN SENSOR GARIS (5 CHANNEL) ==========
#define S1 33   // Sensor Paling Kiri
#define S2 25   // Sensor Kiri Tengah
#define S3 26   // Sensor Tengah
#define S4 27   // Sensor Kanan Tengah
#define S5 14   // Sensor Paling Kanan

// ========== PENGATURAN PWM ==========
const int PWM_FREQ       = 1000;
const int PWM_RESOLUTION = 8;
const int MAX_SPEED      = 255;

// ========== THRESHOLD SENSOR ==========
const int THRESHOLD = 1500;

// --- PID ---
float Kp = 0.45;
float Ki = 0.0;
float Kd = 0.23;

// --- KECEPATAN ---
int baseSpeed = 90;

// ========== VARIABEL INTERNAL ==========
int sensorDigital[5] = {0, 0, 0, 0, 0};
int error             = 0;
int previousError     = 0;
float I_term          = 0.0;

// ==========================================
// PROTOTYPES
// ==========================================
void readSensors();
int  calculateError();
void setMotor(int left, int right);

// ==========================================
// SETUP
// ==========================================
void setup() {
  Serial.begin(115200);
  Serial.println("\n=== Line Follower - Farhan Maulana (225443008) ===");

  // Motor driver
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  pinMode(STBY, OUTPUT);

  // Sensor
  pinMode(S1, INPUT);
  pinMode(S2, INPUT);
  pinMode(S3, INPUT);
  pinMode(S4, INPUT);
  pinMode(S5, INPUT);

  // PWM
  ledcAttach(AIN1, PWM_FREQ, PWM_RESOLUTION);
  ledcAttach(AIN2, PWM_FREQ, PWM_RESOLUTION);
  ledcAttach(BIN1, PWM_FREQ, PWM_RESOLUTION);
  ledcAttach(BIN2, PWM_FREQ, PWM_RESOLUTION);

  digitalWrite(STBY, HIGH);
  Serial.println("Siap! Mulai dalam 3 detik...");
  delay(3000);
}

// ==========================================
// LOOP UTAMA
// ==========================================
void loop() {
  // 1. Baca sensor
  readSensors();

  // 2. Hitung error posisi
  error = calculateError();

  // 3. Hitung PID
  float P = error;

  I_term += error;
  if (I_term >  50) I_term =  50;
  if (I_term < -50) I_term = -50;

  float D = error - previousError;

  float PIDvalue = (Kp * P) + (Ki * I_term) + (Kd * D);
  previousError  = error;

  // 4. Atur kecepatan motor
  int leftSpeed  = baseSpeed + PIDvalue;
  int rightSpeed = baseSpeed - PIDvalue;

  leftSpeed  = constrain(leftSpeed,  -100, MAX_SPEED);
  rightSpeed = constrain(rightSpeed, -100, MAX_SPEED);

  setMotor(leftSpeed, rightSpeed);

  // 5. Serial monitor (tiap 200ms)
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 200) {
    lastPrint = millis();
    Serial.printf("S:%d %d %d %d %d | Err:%4d | L:%4d R:%4d\n",
                  sensorDigital[0], sensorDigital[1], sensorDigital[2],
                  sensorDigital[3], sensorDigital[4],
                  error, leftSpeed, rightSpeed);
  }
}

// ==========================================
// FUNGSI: BACA SENSOR
// ==========================================
void readSensors() {
  sensorDigital[0] = (analogRead(S1) < THRESHOLD) ? 1 : 0;
  sensorDigital[1] = (analogRead(S2) < THRESHOLD) ? 1 : 0;
  sensorDigital[2] = (analogRead(S3) < THRESHOLD) ? 1 : 0;
  sensorDigital[3] = (analogRead(S4) < THRESHOLD) ? 1 : 0;
  sensorDigital[4] = (analogRead(S5) < THRESHOLD) ? 1 : 0;
}

// ==========================================
// FUNGSI: HITUNG ERROR (Weighted Average)
// ==========================================
int calculateError() {
  int weight[5]     = {-200, -100, 0, 100, 200};
  int activeSensors = 0;
  int sum           = 0;

  static int lostCount = 0;

  for (int i = 0; i < 5; i++) {
    if (sensorDigital[i] == 1) {
      sum += weight[i];
      activeSensors++;
    }
  }

  // Crossover
  if (activeSensors >= 4) {
    lostCount = 0;
    return 0;
  }

  // Garis hilang
  if (activeSensors == 0) {
    lostCount++;
    if (lostCount > 5) {
      return (previousError > 0) ? 200 : -200;
    }
    return previousError;
  }

  lostCount = 0;
  return sum / activeSensors;
}

// ==========================================
// FUNGSI: KENDALI MOTOR DRV8833
// Positif = maju, Negatif = mundur, 0 = berhenti
// ==========================================
void setMotor(int left, int right) {

  // Motor Kiri
  if (left > 0) {
    ledcWrite(AIN1, left);
    ledcWrite(AIN2, 0);
  } else if (left < 0) {
    ledcWrite(AIN1, 0);
    ledcWrite(AIN2, -left);
  } else {
    ledcWrite(AIN1, 0);
    ledcWrite(AIN2, 0);
  }

  // Motor Kanan
  if (right > 0) {
    ledcWrite(BIN1, right);
    ledcWrite(BIN2, 0);
  } else if (right < 0) {
    ledcWrite(BIN1, 0);
    ledcWrite(BIN2, -right);
  } else {
    ledcWrite(BIN1, 0);
    ledcWrite(BIN2, 0);
  }
}