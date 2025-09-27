# at_cmd2: ESP8266 AT Command Communication using SoftwareSerial

이 프로젝트는 Arduino Uno와 ESP8266 Serial WIFI 모듈 간의 AT 명령어 통신을 `SoftwareSerial` 라이브러리를 사용하여 구현하는 예제입니다. Arduino의 하드웨어 시리얼 포트(핀 0, 1) 대신 디지털 핀(여기서는 핀 6, 7)을 사용하여 ESP8266과 통신하며, 시리얼 모니터를 통해 사용자가 직접 AT 명령어를 입력하고 ESP8266의 응답을 실시간으로 확인할 수 있도록 합니다.

## 기능 및 로직

*   **소프트웨어 시리얼 통신 설정:** `SoftwareSerial wifi(6, 7)`을 사용하여 디지털 핀 6번(RX)과 7번(TX)을 ESP8266과의 통신을 위한 시리얼 포트로 설정합니다.
*   **시리얼 포트 초기화:** `setup()` 함수에서 `wifi.begin(38400)`으로 ESP8266과의 통신 속도를 38400bps로 설정하고, `Serial.begin(38400)`으로 Arduino와 컴퓨터 간의 시리얼 모니터 통신 속도를 38400bps로 설정합니다.
*   **양방향 데이터 전달:** `loop()` 함수에서 시리얼 모니터로부터 입력된 데이터를 ESP8266으로 전달하고 (`Serial.available()`, `wifi.write()`), ESP8266으로부터 수신된 데이터를 시리얼 모니터로 출력합니다 (`wifi.available()`, `Serial.write()`). 이를 통해 사용자는 시리얼 모니터에서 AT 명령어를 입력하고 ESP8266의 응답을 직접 볼 수 있습니다.

## 사용된 개념

*   **`SoftwareSerial` 라이브러리:** Arduino의 디지털 핀을 사용하여 추가적인 시리얼 통신 포트를 생성하는 방법. 이는 하드웨어 시리얼 포트가 다른 용도로 사용되거나, 여러 시리얼 장치와 통신해야 할 때 유용합니다.
*   **AT 명령어 통신:** ESP8266과 같은 통신 모듈을 제어하기 위한 AT 명령어의 송수신.
*   **시리얼 통신:** Arduino와 외부 장치, 그리고 Arduino와 컴퓨터 간의 데이터 교환.
*   **데이터 가용성 확인:** `Serial.available()` 및 `wifi.available()` 함수를 사용하여 수신 버퍼에 데이터가 있는지 확인.

## 하드웨어 연결 (예시)

Arduino Uno와 ESP8266 Serial WIFI 모듈 간의 연결은 다음과 같습니다:

*   **Arduino 3.3V 핀** ↔ **ESP8266 VCC, CH_PD 핀**
*   **Arduino D7 (TX) 핀** ↔ **ESP8266 RX 핀** (⚠️ **주의:** ESP8266은 3.3V 로직을 사용하므로, Arduino의 5V TX 신호를 ESP8266의 RX로 연결할 때는 **레벨 쉬프터**를 사용하여 전압을 낮춰야 합니다. 그렇지 않으면 ESP8266이 손상될 수 있습니다.)
*   **Arduino D6 (RX) 핀** ↔ **ESP8266 TX 핀**
*   **Arduino GND 핀** ↔ **ESP8266 GND 핀**

## 사용 방법

1.  위의 하드웨어 연결 지침에 따라 Arduino Uno와 ESP8266 모듈을 연결합니다. **특히 레벨 쉬프터 사용에 유의하십시오.**
2.  Arduino IDE에서 이 스케치를 Arduino Uno 보드에 업로드합니다.
3.  Arduino IDE의 시리얼 모니터를 엽니다.
4.  시리얼 모니터의 통신 속도를 **38400bps**로 설정하고, 줄 끝 설정은 **Both NL & CR**로 설정합니다.
5.  시리얼 모니터 입력창에 `AT+RST`와 같은 AT 명령어를 입력하고 전송하여 ESP8266 모듈의 응답을 확인합니다.
