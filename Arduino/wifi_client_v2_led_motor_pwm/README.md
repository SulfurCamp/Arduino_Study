# wifi_client_v2_led_motor_pwm: Wi-Fi Client for Remote LED and Motor Control

이 프로젝트는 Arduino 보드에 ESP8266 Wi-Fi 모듈을 연결하여 Wi-Fi 네트워크에 접속하고, 특정 TCP/IP 서버에 클라이언트로 연결하여 원격으로 LED와 DC 모터를 제어하는 예제입니다. 서버로부터 수신된 명령을 파싱하여 두 개의 LED(내장 LED 및 외부 LED)를 켜고 끄거나, DC 모터의 속도를 PWM 방식으로 제어합니다. 또한, 주기적으로 서버 연결 상태를 확인하고 재연결을 시도합니다.

## 기능 및 로직

*   **Wi-Fi 모듈 초기화 및 연결:** `WiFiEsp` 라이브러리와 `SoftwareSerial`을 사용하여 ESP8266 모듈을 초기화하고, 정의된 SSID와 비밀번호로 Wi-Fi 네트워크에 연결합니다.
*   **TCP/IP 서버 연결:** 정의된 서버 IP 주소와 포트에 연결을 시도하고, 연결 성공 시 미리 정의된 ID와 비밀번호(`LOGID`, `PASSWD`)를 서버로 전송합니다.
*   **원격 제어 (`socketEvent()`):**
    *   서버로부터 수신된 명령을 `[@]`를 기준으로 파싱합니다.
    *   **LED 제어:** "LED" 또는 "LAMP" 명령에 따라 `LED_BUILTIN_PIN`(13번) 또는 `LED_TEST_PIN`(12번)에 연결된 LED를 켜거나 끕니다.
    *   **모터 제어:** "MOTOR" 명령에 따라 `MOTOR_PIN`(11번)에 연결된 DC 모터의 속도를 PWM(`analogWrite()`)으로 제어합니다. 수신된 속도 값(0-100)을 0-255 범위로 매핑합니다.
    *   **상태 요청:** "GETSTATE@DEV" 명령에 따라 현재 LED들의 ON/OFF 상태를 서버로 다시 전송합니다.
*   **주기적인 서버 연결 확인:** `Timer1` 라이브러리를 사용하여 1초마다 `timerIsr()` 함수를 호출합니다. `timerIsr()`에서 `timerIsrFlag`를 설정하고, `loop()` 함수에서 이 플래그를 확인하여 5초마다 서버 연결 상태를 확인하고 필요시 재연결을 시도합니다.
*   **시리얼 모니터 디버깅:** `#define DEBUG`를 통해 수신 및 송신 데이터를 시리얼 모니터에 출력하여 디버깅을 용이하게 합니다.

## 사용된 개념

*   **ESP8266 Wi-Fi 모듈:** Arduino에 Wi-Fi 기능을 추가하는 데 사용되는 모듈.
*   **`WiFiEsp` 라이브러리:** ESP8266 모듈을 AT 명령어를 통해 제어하여 Wi-Fi 기능을 활용할 수 있도록 돕는 라이브러리.
*   **`SoftwareSerial` 라이브러리:** Arduino Uno와 같은 보드에서 하드웨어 시리얼 포트 외에 추가적인 시리얼 통신 포트를 소프트웨어적으로 구현.
*   **TCP/IP 클라이언트:** 특정 서버에 연결하여 데이터를 송수신하는 클라이언트 기능.
*   **PWM (`analogWrite()`):** DC 모터의 속도를 제어하는 기술.
*   **하드웨어 타이머 (`Timer1`):** `Timer1` 라이브러리를 사용하여 정확한 시간 간격으로 인터럽트를 발생시켜 주기적인 작업을 수행.
*   **문자열 파싱 (`strtok`):** 수신된 명령 문자열을 분석하여 필요한 정보 추출.
*   **문자열 포맷팅 (`sprintf`):** 제어 명령 및 상태 정보를 특정 형식의 문자열로 변환하여 전송.
*   **매크로 정의:** `#define`을 사용하여 SSID, 비밀번호, 서버 정보, 핀 번호 등을 상수로 정의.

## 하드웨어 연결 (예시)

*   **ESP8266 Wi-Fi 모듈:**
    *   RX ↔ Arduino 디지털 핀 7번 (`WIFITX`, SoftwareSerial TX)
    *   TX ↔ Arduino 디지털 핀 6번 (`WIFIRX`, SoftwareSerial RX) (⚠️ **주의:** 레벨 쉬프터 필요)
*   **DC 모터:** 디지털 핀 11번 (`MOTOR_PIN`, PWM 지원 핀). (모터 드라이버 필요)
*   **외부 LED:** 디지털 핀 12번 (`LED_TEST_PIN`).
*   **내장 LED:** 디지털 핀 13번 (`LED_BUILTIN_PIN`).

## 라이브러리 설치

이 스케치를 컴파일하고 실행하려면 Arduino IDE의 라이브러리 관리자(`스케치(Sketch)` > `라이브러리 포함(Include Library)` > `라이브러리 관리(Manage Libraries)`)에서 다음 라이브러리들을 검색하여 설치해야 합니다:

1.  **WiFiEsp**
2.  **SoftwareSerial** (Arduino IDE 내장)
3.  **TimerOne**
