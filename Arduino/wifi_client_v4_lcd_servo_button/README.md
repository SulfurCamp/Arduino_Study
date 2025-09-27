# wifi_client_v4_lcd_servo_button: Advanced Wi-Fi Client with LCD, Servo, Button, and Sensors

이 프로젝트는 Arduino 보드에 ESP8266 Wi-Fi 모듈을 연결하여 Wi-Fi 네트워크에 접속하고, 특정 TCP/IP 서버에 클라이언트로 연결하여 다양한 IoT 기능을 수행하는 고급 예제입니다. I2C LCD를 통해 상태 및 시간 정보를 표시하고, DHT11 온습도 센서와 CDS(조도) 센서로부터 환경 데이터를 수집합니다. 또한, 서보 모터와 푸시 버튼을 제어하며, 서버로부터 원격 제어 명령을 수신하여 실행합니다.

## 기능 및 로직

*   **Wi-Fi 모듈 초기화 및 연결:** `WiFiEsp` 라이브러리와 `SoftwareSerial`을 사용하여 ESP8266 모듈을 초기화하고, 정의된 SSID와 비밀번호로 Wi-Fi 네트워크에 연결합니다. 연결 성공 시 LCD에 ID와 IP 주소를 표시합니다.
*   **TCP/IP 서버 연결:** 정의된 서버 IP 주소와 포트에 연결을 시도하고, 연결 성공 시 미리 정의된 ID와 비밀번호(`LOGID`, `PASSWD`)를 서버로 전송합니다.
*   **I2C LCD 디스플레이:** `LiquidCrystal_I2C` 라이브러리를 사용하여 16x2 I2C LCD에 현재 시간, Wi-Fi 연결 상태, 수신된 명령 등을 표시합니다.
*   **RTC (Real-Time Clock) 기능 (소프트웨어 구현):** `MsTimer2` 인터럽트를 통해 1초마다 `clock_calc()` 함수를 호출하여 소프트웨어적으로 시간을 계산하고 LCD에 표시합니다. 서버로부터 시간을 동기화하는 기능도 포함합니다.
*   **센서 데이터 수집:**
    *   **CDS 센서:** 아날로그 핀 `A0`에 연결된 CDS 센서의 값을 읽어 조도(0-100으로 매핑)를 측정하고, 특정 임계값에 따라 서버로 데이터를 전송합니다.
    *   **DHT11 센서:** 디지털 핀 4번에 연결된 DHT11 센서로부터 온도와 습도를 측정합니다.
*   **서보 모터 제어:** `Servo` 라이브러리를 사용하여 디지털 핀 5번(`SERVO_PIN`)에 연결된 서보 모터를 제어합니다. 서버로부터 "SERVO@ON" 또는 "SERVO@OFF" 명령을 수신하여 서보 모터를 180도 또는 0도로 움직입니다. 일정 시간 후 자동으로 `myservo.detach()`를 호출하여 서보 모터의 전력 소비를 줄입니다.
*   **버튼 입력 처리:** 디지털 핀 2번(`BUTTON_PIN`)에 연결된 푸시 버튼의 입력을 `debounce()` 함수를 통해 안정적으로 처리합니다. 버튼이 눌리면 내장 LED(`LED_BUILTIN_PIN`)의 상태를 토글하고, 특정 형식의 메시지(`[HM_CON]GAS%s`)를 서버로 전송합니다.
*   **원격 제어 (`socketEvent()`):**
    *   서버로부터 수신된 명령을 `[@]`를 기준으로 파싱합니다.
    *   **LED 제어:** "LED" 또는 "LAMP" 명령에 따라 `LED_BUILTIN_PIN`(13번) 또는 `LED_LAMP_PIN`(12번)에 연결된 LED를 켜거나 끕니다.
    *   **센서 데이터 전송 주기 설정:** "GETSENSOR" 명령을 통해 서버에서 센서 데이터 전송 주기를 설정할 수 있습니다.
    *   **시간 동기화:** "GETTIME" 명령을 통해 서버로부터 현재 시간 정보를 수신하여 Arduino의 소프트웨어 RTC를 동기화합니다.
*   **시리얼 모니터 디버깅:** `#define DEBUG`를 통해 수신 및 송신 데이터를 시리얼 모니터에 출력하여 디버깅을 용이하게 합니다.

## 사용된 개념

*   **ESP8266 Wi-Fi 모듈:** Arduino에 Wi-Fi 기능을 추가하는 데 사용되는 모듈.
*   **`WiFiEsp` 라이브러리:** ESP8266 모듈을 AT 명령어를 통해 제어하여 Wi-Fi 기능을 활용할 수 있도록 돕는 라이브러리.
*   **`SoftwareSerial` 라이브러리:** Arduino Uno와 같은 보드에서 하드웨어 시리얼 포트 외에 추가적인 시리얼 통신 포트를 소프트웨어적으로 구현.
*   **TCP/IP 클라이언트:** 특정 서버에 연결하여 데이터를 송수신하는 클라이언트 기능.
*   **I2C 통신:** `Wire.h` 및 `LiquidCrystal_I2C.h` 라이브러리를 사용한 I2C LCD 제어.
*   **DHT11 센서:** 온도와 습도를 측정하는 디지털 센서.
*   **CDS 센서:** 조도를 측정하는 아날로그 센서.
*   **서보 모터 제어:** `Servo.h` 라이브러리를 사용한 서보 모터 제어.
*   **하드웨어 타이머 (`MsTimer2`):** `MsTimer2` 라이브러리를 사용하여 정확한 시간 간격으로 인터럽트를 발생시켜 주기적인 작업을 수행.
*   **소프트웨어 RTC:** `DATETIME` 구조체와 `clock_calc()` 함수를 사용하여 소프트웨어적으로 시간 관리.
*   **디바운싱:** 버튼 입력의 채터링 제거.
*   **문자열 파싱 (`strtok`):** 수신된 명령 문자열을 분석하여 필요한 정보 추출.
*   **문자열 포맷팅 (`sprintf`, `dtostrf`):** 센서 데이터를 특정 형식의 문자열로 변환하여 전송.
*   **매크로 정의:** `#define`을 사용하여 SSID, 비밀번호, 서버 정보, 핀 번호 등을 상수로 정의.

## 하드웨어 연결 (예시)

*   **ESP8266 Wi-Fi 모듈:**
    *   RX ↔ Arduino 디지털 핀 7번 (`WIFITX`, SoftwareSerial TX)
    *   TX ↔ Arduino 디지털 핀 6번 (`WIFIRX`, SoftwareSerial RX) (⚠️ **주의:** 레벨 쉬프터 필요)
*   **I2C LCD 모듈:**
    *   SDA ↔ Arduino SDA (A4)
    *   SCL ↔ Arduino SCL (A5)
*   **DHT11 온습도 센서:** 디지털 핀 4번 (`DHTPIN`).
*   **CDS (조도) 센서:** 아날로그 핀 `A0` (`CDS_PIN`).
*   **푸시 버튼:** 디지털 핀 2번 (`BUTTON_PIN`).
*   **서보 모터:** 디지털 핀 5번 (`SERVO_PIN`).
*   **외부 LED:** 디지털 핀 12번 (`LED_LAMP_PIN`).
*   **내장 LED:** 디지털 핀 13번 (`LED_BUILTIN_PIN`).

## 라이브러리 설치

이 스케치를 컴파일하고 실행하려면 Arduino IDE의 라이브러리 관리자(`스케치(Sketch)` > `라이브러리 포함(Include Library)` > `라이브러리 관리(Manage Libraries)`)에서 다음 라이브러리들을 검색하여 설치해야 합니다:

1.  **WiFiEsp**
2.  **SoftwareSerial** (Arduino IDE 내장)
3.  **MsTimer2**
4.  **Wire** (Arduino IDE 내장)
5.  **LiquidCrystal I2C** (또는 "LiquidCrystal_I2C")
6.  **Servo** (Arduino IDE 내장)
7.  **DHT sensor library** by Adafruit
