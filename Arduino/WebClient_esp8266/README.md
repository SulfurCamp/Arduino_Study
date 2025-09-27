# WebClient_esp8266: ESP8266 as a Web Client for Arduino

이 프로젝트는 Arduino 보드(예: Arduino Uno)에 ESP8266 Wi-Fi 모듈을 연결하여 웹 클라이언트 기능을 구현하는 예제입니다. `WiFiEsp` 라이브러리를 사용하여 ESP8266 모듈을 제어하고, Wi-Fi 네트워크에 연결한 후 HTTP GET 요청을 보내 웹 서버로부터 데이터를 수신합니다. 이 예제는 Arduino를 사용하여 인터넷에 연결하고 웹 기반 서비스를 활용하는 방법을 학습하는 데 유용합니다.

## 기능 및 로직

*   **Wi-Fi 모듈 초기화:** `WiFi.init(&Serial1)`을 사용하여 ESP8266 모듈을 초기화합니다. `Serial1`은 `SoftwareSerial`을 통해 디지털 핀 6번(RX)과 7번(TX)에 에뮬레이트된 시리얼 포트입니다.
*   **Wi-Fi 네트워크 연결:** `WiFi.begin(ssid, pass)`를 사용하여 지정된 SSID와 비밀번호로 Wi-Fi 네트워크에 연결을 시도합니다. 연결이 성공할 때까지 재시도합니다.
*   **Wi-Fi 상태 출력:** `printWifiStatus()` 함수를 호출하여 연결된 네트워크의 SSID, Arduino의 IP 주소, 신호 강도(RSSI)를 시리얼 모니터에 출력합니다.
*   **웹 서버 연결:** `client.connect(server, 80)`를 사용하여 지정된 웹 서버(`arduino.cc`)의 80번 포트에 연결을 시도합니다.
*   **HTTP GET 요청:** 서버 연결에 성공하면 `client.println()`을 사용하여 HTTP GET 요청을 보냅니다. (예: `GET /asciilogo.txt HTTP/1.1`)
*   **서버 응답 수신 및 출력:** `loop()` 함수에서 `client.available()`을 통해 서버로부터 수신된 데이터가 있는지 확인하고, `client.read()`를 통해 데이터를 읽어 시리얼 모니터에 출력합니다.
*   **연결 종료:** 서버와의 연결이 끊어지면 `client.stop()`을 호출하여 클라이언트 연결을 종료하고, 프로그램은 더 이상 진행되지 않습니다.

## 사용된 개념

*   **ESP8266 Wi-Fi 모듈:** Arduino에 Wi-Fi 기능을 추가하는 데 사용되는 모듈.
*   **`WiFiEsp` 라이브러리:** ESP8266 모듈을 AT 명령어를 통해 제어하여 Wi-Fi 기능을 활용할 수 있도록 돕는 라이브러리.
*   **`SoftwareSerial` 라이브러리:** Arduino Uno와 같은 보드에서 하드웨어 시리얼 포트 외에 추가적인 시리얼 통신 포트를 소프트웨어적으로 구현.
*   **HTTP 클라이언트:** 웹 서버에 HTTP 요청을 보내고 응답을 받는 클라이언트 기능.
*   **TCP/IP 통신:** `WiFiEspClient` 객체를 사용하여 TCP/IP 소켓 통신을 통해 웹 서버와 데이터 교환.
*   **Wi-Fi 네트워크 연결:** SSID와 비밀번호를 사용하여 무선 네트워크에 연결하는 과정.
*   **IP 주소 및 RSSI:** 네트워크 연결 상태를 나타내는 정보.

## 하드웨어 연결 (예시)

Arduino Uno와 ESP8266 모듈 간의 연결은 다음과 같습니다:

*   **ESP8266 RX 핀** ↔ Arduino 디지털 핀 6번 (SoftwareSerial TX)
*   **ESP8266 TX 핀** ↔ Arduino 디지털 핀 7번 (SoftwareSerial RX) (⚠️ **주의:** ESP8266은 3.3V 로직을 사용하므로, Arduino의 5V TX 신호를 ESP8266의 RX로 연결할 때는 **레벨 쉬프터**를 사용하여 전압을 낮춰야 합니다. 그렇지 않으면 ESP8266이 손상될 수 있습니다.)
*   **ESP8266 VCC, CH_PD 핀** ↔ 3.3V 전원 (Arduino의 3.3V 핀은 전류 공급이 부족할 수 있으므로 외부 3.3V 전원 사용 권장)
*   **ESP8266 GND 핀** ↔ Arduino GND

## 라이브러리 설치

이 스케치를 컴파일하고 실행하려면 Arduino IDE의 라이브러리 관리자(`스케치(Sketch)` > `라이브러리 포함(Include Library)` > `라이브러리 관리(Manage Libraries)`)에서 "WiFiEsp" 라이브러리를 검색하여 설치해야 합니다. 또한, `SoftwareSerial` 라이브러리는 Arduino IDE에 내장되어 있습니다.
