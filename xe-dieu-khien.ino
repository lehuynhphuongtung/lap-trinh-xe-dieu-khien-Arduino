// Khai báo chân điều khiển tốc độ (PWM)
const int ENA = 5;
const int ENB = 6;

// Khai báo chân điều khiển chiều quay
const int IN1 = 8;
const int IN2 = 9;
const int IN3 = 10;
const int IN4 = 11;

int tocDoXe = 100; // Tốc độ mặc định (0 - 255)
char lenh;         // Biến lưu ký tự nhận từ điện thoại

void setup() {
  // Khởi tạo cổng Serial cứng (chân D0, D1) ở tốc độ 9600
  Serial.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  
  dungLai();
}

void loop() {
  // Đọc dữ liệu trực tiếp từ chân D0 (RX)
  if (Serial.available() > 0) {
    lenh = Serial.read();

    switch (lenh) {
      case 'F': // Tiến
        diTien(tocDoXe);
        break;
      case 'B': // Lùi
        diLui(tocDoXe);
        break;
      case 'L': // Xoay trái
        xoayTrai(tocDoXe);
        break;
      case 'R': // Xoay phải
        xoayPhai(tocDoXe);
        break;
      case 'S': // Dừng
        dungLai();
        break;
        
      // Điều chỉnh tốc độ nếu app có thanh trượt tốc độ
      case '1': tocDoXe = 80; break;
      case '3': tocDoXe = 120; break;
      case '5': tocDoXe = 160; break;
      case '7': tocDoXe = 200; break;
      case '9': tocDoXe = 255; break;
    }
  }
}

// --- CÁC HÀM ĐIỀU KHIỂN ---

void diTien(int tocDo) {
  analogWrite(ENA, tocDo);
  analogWrite(ENB, tocDo);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void diLui(int tocDo) {
  analogWrite(ENA, tocDo);
  analogWrite(ENB, tocDo);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void xoayPhai(int tocDo) {
  analogWrite(ENA, tocDo);
  analogWrite(ENB, tocDo);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void xoayTrai(int tocDo) {
  analogWrite(ENA, tocDo);
  analogWrite(ENB, tocDo);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void dungLai() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}