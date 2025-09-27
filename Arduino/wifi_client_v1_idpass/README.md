# wifi_client_v1_idpass: ESP8266 Wi-Fi Client with ID/Password Authentication

이 프로젝트는 Arduino 보드에 ESP8266 Wi-Fi 모듈을 연결하여 Wi-Fi 네트워크에 접속하고, 특정 TCP/IP 서버에 클라이언트로 연결하여 데이터를 송수신하는 예제입니다. 특히, 서버 연결 시 미리 정의된 ID와 비밀번호(`LOGID`, `PASSWD`)를 전송하여 간단한 인증 절차를 수행합니다. 이는 Arduino를 이용한 기본적인 네트워크 통신 및 서버 연동 방법을 학습하는 데 유용합니다.

## 기능 및 로직

*   **Wi-Fi 모듈 초기화:** `WiFi.init(&wifiSerial)`을 사용하여 ESP8266 모듈을 초기화합니다. `wifiSerial`은 `SoftwareSerial`을 통해 디지털 핀 6번(RX)과 7번(TX)에 에뮬레이트된 시리얼 포트입니다.
*   **Wi-Fi 네트워크 연결:** `WiFi.begin(AP_SSID, AP_PASS)`를 사용하여 정의된 SSID(`embA`)와 비밀번호(`embA1234`)로 Wi-Fi 네트워크에 연결을 시도합니다. 연결이 성공할 때까지 재시도합니다.
*   **Wi-Fi 상태 출력:** `printWifiStatus()` 함수를 호출하여 연결된 네트워크의 SSID, Arduino의 IP 주소, 신호 강도(RSSI)를 시리얼 모니터에 출력합니다.
*   **TCP/IP 서버 연결:** `client.connect(SERVER_NAME, SERVER_PORT)`를 사용하여 정의된 서버 IP 주소(`10.10.141.90`)와 포트(`5000`)에 연결을 시도합니다.
*   **ID/비밀번호 전송:** 서버 연결에 성공하면 `client.print("[LOGID:PASSWD]")` 형식으로 미리 정의된 `LOGID`("HJY_ARD")와 `PASSWD`("PASSWD")를 서버로 전송합니다.
*   **양방향 데이터 통신:**
    *   `loop()` 함수에서 `client.available()`을 통해 서버로부터 수신된 데이터가 있는지 확인하고, `client.readBytesUntil()`을 통해 데이터를 읽어 시리얼 모니터에 출력합니다.
    *   `Serial.available()`을 통해 시리얼 모니터로부터 입력된 데이터가 있는지 확인하고, `Serial.readBytes()`를 통해 데이터를 읽어 서버로 전송합니다.
*   **디버그 모드:** `#define DEBUG_WIFI`를 통해 디버그 메시지 출력을 제어할 수 있습니다.

## 사용된 개념

*   **ESP8266 Wi-Fi 모듈:** Arduino에 Wi-Fi 기능을 추가하는 데 사용되는 모듈.
*   **`WiFiEsp` 라이브러리:** ESP8266 모듈을 AT 명령어를 통해 제어하여 Wi-Fi 기능을 활용할 수 있도록 돕는 라이브러리.
*   **`SoftwareSerial` 라이브러리:** Arduino Uno와 같은 보드에서 하드웨어 시리얼 포트 외에 추가적인 시리얼 통신 포트를 소프트웨어적으로 구현.
*   **TCP/IP 클라이언트:** 특정 서버에 연결하여 데이터를 송수신하는 클라이언트 기능.
*   **Wi-Fi 네트워크 연결:** SSID와 비밀번호를 사용하여 무선 네트워크에 연결하는 과정.
*   **데이터 송수신:** `client.readBytesUntil()`, `client.write()`, `Serial.readBytes()` 등을 사용하여 시리얼 및 네트워크 데이터 처리.
*   **매크로 정의:** `#define`을 사용하여 SSID, 비밀번호, 서버 정보 등을 상수로 정의.

## 하드웨어 연결 (예시)

Arduino Uno와 ESP8266 모듈 간의 연결은 다음과 같습니다:

*   **ESP8266 RX 핀** ↔ Arduino 디지털 핀 7번 (`WIFITX`, SoftwareSerial TX)
*   **ESP8266 TX 핀** ↔ Arduino 디지털 핀 6번 (`WIFIRX`, SoftwareSerial RX) (⚠️ **주의:** ESP8266은 3.3V 로직을 사용하므로, Arduino의 5V TX 신호를 ESP8266의 RX로 연결할 때는 **레벨 쉬프터**를 사용하여 전압을 낮춰야 합니다. 그렇지 않으면 ESP8266이 손상될 수 있습니다.)
*   **ESP8266 VCC, CH_PD 핀** ↔ 3.3V 전원 (Arduino의 3.3V 핀은 전류 공급이 부족할 수 있으므로 외부 3.3V 전원 사용 권장)
*   **ESP8266 GND 핀** ↔ Arduino GND

## 라이브러리 설치

이 스케치를 컴파일하고 실행하려면 Arduino IDE의 라이브러리 관리자(`스케치(Sketch)` > `라이브러리 포함(Include Library)` > `라이브러리 관리(Manage Libraries)`)에서 "WiFiEsp" 라이브러리를 검색하여 설치해야 합니다. 또한, `SoftwareSerial` 라이브러리는 Arduino IDE에 내장되어 있습니다.
