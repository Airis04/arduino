#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h> // Library komunikasi I2C 
#include <LiquidCrystal_I2C.h> // Library modul I2C LCD

#define SS_PIN 10  // Pin SS RFID
#define RST_PIN 9  // Pin RST RFI
#define relay 8
LiquidCrystal_I2C lcd = LiquidCrystal_I2C(0x27, 16, 2);
int num;
int nama;
char dataBaca[20];
char dataBase[10][20]={"73EE8DAB","39DC3402","9C1A4102","734F8496"};
char dataNama[10][20]={"yoga","arfan","Khaeirull","lutfi"};

MFRC522 mfrc522(SS_PIN, RST_PIN);  // Buat instance MFRC522

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(2, 0);
  lcd.print("Selamat Datang"); 
  delay(2000);
  


  pinMode(relay,OUTPUT);
  while (!Serial); // Tunggu Serial aktif (untuk board seperti Leonardo)

  SPI.begin();
  mfrc522.PCD_Init(); // Inisialisasi RFID
  Serial.println("Inisialisasi RFID selesai");

  Serial.println("Scan kartu RFID...");
  digitalWrite(relay, HIGH);
}


void loop() {
  // Cek apakah ada kartu yang baru didekatkan
  dataBaca[0] = '\0';
  mfrc522.PCD_Init();
  lcd.clear();
  lcd.setCursor(2,0);
  lcd.print("Tempelkan Kartu");
  //lcd.clear();
  if (!mfrc522.PICC_IsNewCardPresent()) {
    delay(50);
    return;
  }
  if (!mfrc522.PICC_ReadCardSerial()) {
    delay(50);
    return;
  }

  // Jika berhasil, tampilkan UID ke Serial Monitor
  Serial.print("UID Kartu: ");
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    char hexStr[3]; // 2 chars + '\0'
    sprintf(hexStr, "%02X", mfrc522.uid.uidByte[i]);  // konversi byte ke string hex
    strcat(dataBaca, hexStr);                         // gabungkan ke dataBaca
  }
  Serial.println(dataBaca);
  for(int i=0; i<=50; i++){
    nama = i;
    if(strcmp(dataBaca, dataBase[i]) == 0){
      num = 1;
      break;
    }
    else {
      num = 0;
    }
  }
  if (num == 1){
    Serial.println("data benar");
    digitalWrite(relay, LOW);
    lcd.clear();
    lcd.setCursor(2, 0);
    lcd.print("akses di terima"); 
    delay(2000);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Selamat datang "); 
    lcd.print(dataNama[nama]);
    delay(2000);
    digitalWrite(relay, HIGH);
  } else{
    Serial.println("data tidak terdaftar");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Data tidak terdaftar "); 
    delay(2000);
    digitalWrite(relay, HIGH);
  }

   // Contoh output: "A1B2C3D4"

  // Stop komunikasi dengan kartu setelah membaca
  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
  lcd.clear();

  delay(3500); // Delay agar tidak membaca ulang terlalu cepat
}
