# wifi_client_v3_sensor_sql_final_copy_homework_final: Wi-Fi Client for Sensor Data Logging to SQL (Final Homework Copy)

이 프로젝트는 Arduino 보드에 ESP8266 Wi-Fi 모듈을 연결하여 Wi-Fi 네트워크에 접속하고, 특정 TCP/IP 서버에 클라이언트로 연결하여 센서 데이터를 전송하는 예제의 최종 과제 복사본입니다. DHT11 온습도 센서와 CDS(조도) 센서로부터 환경 데이터를 주기적으로 수집하며, 이 데이터를 특정 형식으로 서버에 전송하여 SQL 데이터베이스에 저장될 수 있도록 설계되었습니다. 또한, 서버로부터 LED 및 모터 제어 명령을 수신하여 실행하는 기능도 포함합니다. 이 코드는 `wifi_client_v3_sensor_sql_final` 프로젝트와 기능적으로 동일하며, 최종 과제 제출을 위한 버전으로 보입니다.

## 기능 및 로직

*   **Wi-Fi 모듈 초기화 및 연결:** `WiFiEsp` 라이브러리와 `SoftwareSerial`을 사용하여 ESP8266 모듈을 초기화하고, 정의된 SSID와 비밀번호로 Wi-Fi 네트워크에 연결합니다.
*   **TCP/IP 서버 연결:** 정의된 서버 IP 주소와 포트에 연결을 시도하고, 연결 성공 시 미리 정의된 ID와 비밀번호(`LOGID`, `PASSWD`)를 서버로 전송합니다.
*   **센서 데이터 수집:**
    *   **CDS 센서:** 아날로그 핀 `A0`에 연결된 CDS 센서의 값을 읽어 조도(0-100으로 매핑)를 측정합니다.
    *   **DHT11 센서:** 디지털 핀 4번에 연결된 DHT11 센서로부터 온도와 습도를 측정합니다.
*   **주기적인 센서 데이터 전송:** `Timer1` 라이브러리를 사용하여 1초마다 `timerIsr()` 함수를 호출합니다. `timerIsr()`에서 `timerIsrFlag`를 설정하고, `loop()` 함수에서 이 플래그를 확인하여 5초마다 센서 데이터를 읽고, `sensorTime` 변수에 설정된 주기에 따라 서버에 전송합니다.
    *   `sensorTime`이 0보다 클 때만 센서 데이터를 전송합니다.
    *   센서 데이터는 `[HJY_SQL]SENSOR@CDS값@온도@습도
` 형식으로 전송됩니다.
*   **원격 제어 (`socketEvent()`):**
    *   서버로부터 수신된 명령을 `[@]`를 기준으로 파싱합니다.
    *   **LED 제어:** "LED" 또는 "LAMP" 명령에 따라 `LED_BUILTIN_PIN`(13번) 또는 `LED_TEST_PIN`(12번)에 연결된 LED를 켜거나 끕니다.
    *   **모터 제어:** "MOTOR" 명령에 따라 `MOTOR_PIN`(11번)에 연결된 DC 모터의 속도를 PWM(`analogWrite()`)으로 제어합니다.
    *   **센서 데이터 전송 주기 설정:** "GETSENSOR" 명령을 통해 서버에서 `sensorTime` 변수의 값을 설정하여 센서 데이터 전송 주기를 동적으로 제어할 수 있습니다.
*   **SQL 데이터 로깅 연동:** 전송되는 센서 데이터는 `[HJY_SQL]` 접두사를 포함하여, 외부 서버에서 SQL 데이터베이스에 저장될 수 있도록 설계되었습니다.
*   **시리얼 모니터 디버깅:** `#define DEBUG`를 통해 수신 및 송신 데이터를 시리얼 모니터에 출력하여 디버깅을 용이하게 합니다.

## 사용된 개념

*   **ESP8266 Wi-Fi 모듈:** Arduino에 Wi-Fi 기능을 추가하는 데 사용되는 모듈.
*   **`WiFiEsp` 라이브러리:** ESP8266 모듈을 AT 명령어를 통해 제어하여 Wi-Fi 기능을 활용할 수 있도록 돕는 라이브러리.
*   **`SoftwareSerial` 라이브러리:** Arduino Uno와 같은 보드에서 하드웨어 시리얼 포트 외에 추가적인 시리얼 통신 포트를 소프트웨어적으로 구현.
*   **TCP/IP 클라이언트:** 특정 서버에 연결하여 데이터를 송수신하는 클라이언트 기능.
*   **DHT11 센서:** 온도와 습도를 측정하는 디지털 센서.
*   **CDS 센서:** 조도를 측정하는 아날로그 센서.
*   **PWM (`analogWrite()`):** DC 모터의 속도를 제어하는 기술.
*   **하드웨어 타이머 (`Timer1`):** `Timer1` 라이브러리를 사용하여 정확한 시간 간격으로 인터럽트를 발생시켜 주기적인 작업을 수행.
*   **문자열 파싱 (`strtok`):** 수신된 명령 문자열을 분석하여 필요한 정보 추출.
*   **문자열 포맷팅 (`sprintf`, `dtostrf`):** 센서 데이터를 특정 형식의 문자열로 변환하여 전송.
*   **매크로 정의:** `#define`을 사용하여 SSID, 비밀번호, 서버 정보, 핀 번호 등을 상수로 정의.

## 하드웨어 연결 (예시)

*   **ESP8266 Wi-Fi 모듈:**
    *   RX ↔ Arduino 디지털 핀 7번 (`WIFITX`, SoftwareSerial TX)
    *   TX ↔ Arduino 디지털 핀 6번 (`WIFIRX`, SoftwareSerial RX) (⚠️ **주의:** 레벨 쉬프터 필요)
*   **DHT11 온습도 센서:** 디지털 핀 4번 (`DHT_PIN`).
*   **CDS (조도) 센서:** 아날로그 핀 `A0` (`CDS_PIN`).
*   **DC 모터:** 디지털 핀 11번 (`MOTOR_PIN`, PWM 지원 핀). (모터 드라이버 필요)
*   **외부 LED:** 디지털 핀 12번 (`LED_TEST_PIN`).
*   **내장 LED:** 디지털 핀 13번 (`LED_BUILTIN_PIN`).

## 라이브러리 설치

이 스케치를 컴파일하고 실행하려면 Arduino IDE의 라이브러리 관리자(`스케치(Sketch)` > `라이브러리 포함(Include Library)` > `라이브러리 관리(Manage Libraries)`)에서 다음 라이브러리들을 검색하여 설치해야 합니다:

1.  **WiFiEsp**
2.  **SoftwareSerial** (Arduino IDE 내장)
3.  **TimerOne**
4.  **DHT sensor library** by Adafruit

