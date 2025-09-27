# iot_client_bluetooth_dcMotor_sql: Smart IoT Client with Bluetooth, Sensors, Motor Control, and SQL Data Logging

이 프로젝트는 Arduino를 기반으로 하는 다기능 IoT 클라이언트 스케치입니다. HC-06 블루투스 모듈을 통해 외부 장치(예: 스마트폰 앱 또는 서버)와 통신하며, DHT11 온습도 센서와 CDS(조도) 센서로부터 환경 데이터를 수집합니다. 또한, DC 모터를 제어하고 푸시 버튼 입력을 처리하며, I2C LCD에 상태 정보를 표시합니다. 수집된 센서 데이터와 제어 명령은 특정 형식으로 블루투스를 통해 전송되어, 외부 시스템(예: SQL 데이터베이스)에 저장될 수 있도록 설계되었습니다.

## 기능 및 로직

*   **블루투스 통신 (HC-06):** `SoftwareSerial`을 사용하여 HC-06 모듈과 통신합니다.
    *   외부로부터 수신된 명령(`bluetoothEvent()`)을 파싱하여 LED 제어, DC 모터 속도 제어, 센서 데이터 전송 주기 설정 등을 수행합니다.
    *   센서 데이터 및 버튼 상태를 특정 형식의 문자열로 구성하여 블루투스를 통해 전송합니다.
*   **환경 센서 데이터 수집:**
    *   **CDS 센서:** 아날로그 핀 `A0`에 연결된 CDS 센서의 값을 읽어 조도(0-100으로 매핑)를 측정합니다.
    *   **DHT11 센서:** 디지털 핀 4번에 연결된 DHT11 센서로부터 온도와 습도를 측정합니다.
*   **DC 모터 제어:** 블루투스 명령에 따라 디지털 핀 6번(`MOTOR_PIN`)에 연결된 DC 모터의 속도를 PWM(`analogWrite()`)으로 제어합니다.
*   **버튼 입력 처리:** 디지털 핀 2번(`BUTTON_PIN`)에 연결된 푸시 버튼의 입력을 `debounce()` 함수를 통해 안정적으로 처리합니다. 버튼이 눌리면 내장 LED(`LED_BUILTIN_PIN`)의 상태를 토글하고, 해당 상태를 블루투스로 전송합니다.
*   **I2C LCD 디스플레이:** `LiquidCrystal_I2C` 라이브러리를 사용하여 16x2 I2C LCD에 현재 상태 및 수신된 명령을 표시합니다.
*   **타이머 인터럽트:** `MsTimer2` 라이브러리를 사용하여 1초마다 `timerIsr()` 함수를 호출합니다.
    *   `timerIsr()` 내에서 `timerIsrFlag`를 설정하여 `loop()` 함수에서 주기적인 센서 데이터 읽기 및 처리를 트리거합니다.
    *   `secCount`를 증가시켜 센서 데이터 전송 주기를 제어합니다.
*   **데이터 포맷팅 및 전송:**
    *   센서 데이터는 `[ID]SENSOR@CDS값@온도@습도
` 형식으로 블루투스를 통해 전송됩니다.
    *   버튼 상태는 `[HM_CON]GASON
` 또는 `[HM_CON]GASOFF
` 형식으로 전송됩니다.
    *   수신된 명령은 `strtok`을 사용하여 `[@]`를 기준으로 파싱됩니다. (예: `[XXX_BTM]LED@ON` -> `pArray[0]="XXX_BTM"`, `pArray[1]="LED"`, `pArray[2]="ON"`)
*   **SQL 데이터 로깅 연동 (추정):** `recvId` 변수가 "HJY_SQL"로 설정되어 있고, `SETDB` 명령어가 포함된 것으로 보아, 이 클라이언트가 전송하는 데이터가 외부 서버의 SQL 데이터베이스에 저장될 수 있도록 설계되었음을 시사합니다.

## 사용된 개념

*   **`SoftwareSerial`:** Arduino의 디지털 핀을 사용하여 추가적인 시리얼 통신 포트 구현.
*   **`Wire.h` & `LiquidCrystal_I2C.h`:** I2C 통신 및 I2C LCD 제어.
*   **`DHT.h`:** DHT11 온습도 센서 데이터 읽기.
*   **`MsTimer2.h`:** 하드웨어 타이머 인터럽트를 이용한 주기적인 작업 수행.
*   **아날로그/디지털 I/O:** 센서 값 읽기, LED 및 모터 제어.
*   **PWM (`analogWrite()`):** DC 모터 속도 제어.
*   **디바운싱:** 버튼 입력의 채터링 제거.
*   **문자열 파싱 (`strtok`):** 수신된 명령 문자열을 분석하여 필요한 정보 추출.
*   **문자열 포맷팅 (`sprintf`, `dtostrf`):** 센서 데이터를 특정 형식의 문자열로 변환하여 전송.
*   **매크로 (`#define`, `#ifdef DEBUG`):** 코드의 가독성 향상 및 디버그 모드 활성화/비활성화.

## 하드웨어 연결 (예시)

*   **HC-06 블루투스 모듈:**
    *   TXD ↔ Arduino 디지털 핀 10 (RX)
    *   RXD ↔ Arduino 디지털 핀 11 (TX) (⚠️ **주의:** 전압 레벨 매칭 필요)
*   **DHT11 온습도 센서:** 디지털 핀 4번 (`DHTPIN`)
*   **CDS (조도) 센서:** 아날로그 핀 `A0` (`CDS_PIN`)
*   **푸시 버튼:** 디지털 핀 2번 (`BUTTON_PIN`)
*   **DC 모터:** 디지털 핀 6번 (`MOTOR_PIN`, PWM 지원 핀) (모터 드라이버 필요)
*   **내장 LED:** 디지털 핀 13번 (`LED_BUILTIN_PIN`)
*   **I2C LCD 모듈:**
    *   SDA ↔ Arduino SDA (A4)
    *   SCL ↔ Arduino SCL (A5)
    *   VCC ↔ Arduino 5V
    *   GND ↔ Arduino GND

## 라이브러리 설치

이 스케치를 컴파일하고 실행하려면 Arduino IDE의 라이브러리 관리자(`스케치(Sketch)` > `라이브러리 포함(Include Library)` > `라이브러리 관리(Manage Libraries)`)에서 다음 라이브러리들을 검색하여 설치해야 합니다:

1.  **SoftwareSerial** (Arduino IDE 내장)
2.  **Wire** (Arduino IDE 내장)
3.  **LiquidCrystal I2C** (또는 "LiquidCrystal_I2C")
4.  **DHT sensor library** by Adafruit
5.  **MsTimer2**

## 통신 프로토콜 (예시)

*   **센서 데이터 전송:** `[HJY_SQL]SENSOR@CDS값@온도@습도
`
    *   예: `[HJY_SQL]SENSOR@50@25.1@60.5
`
*   **버튼 상태 전송:** `[HM_CON]GASON
` 또는 `[HM_CON]GASOFF
`
*   **명령 수신 (예시):**
    *   LED 켜기: `[송신자ID]LAMP@ON
`
    *   LED 끄기: `[송신자ID]LAMP@OFF
`
    *   모터 속도 제어: `[송신자ID]MOTOR@속도값(0-100)
`
    *   센서 데이터 전송 주기 설정: `[송신자ID]GETSENSOR@주기(초)
` (주기가 0이면 전송 중지)

```