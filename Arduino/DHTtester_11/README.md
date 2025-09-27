# DHTtester_11: DHT11 Temperature and Humidity Sensor Test

이 프로젝트는 DHT11 온습도 센서로부터 온도와 습도 데이터를 읽어와 시리얼 모니터로 출력하는 예제입니다. Adafruit의 DHT Sensor Library와 Adafruit Unified Sensor Lib를 활용하여 센서 데이터를 쉽게 읽고 처리합니다. 습도, 섭씨 온도, 화씨 온도뿐만 아니라 체감 온도(Heat Index)까지 계산하여 보여주므로, 환경 모니터링 시스템의 기초를 학습하는 데 유용합니다. 이 코드는 `DHTtester` 프로젝트와 동일한 기능을 제공하며, 특히 DHT11 센서 사용에 초점을 맞춘 버전입니다.

## 기능 및 로직

*   **DHT 센서 초기화:** `DHT` 객체를 생성하고 `dht.begin()`을 호출하여 센서를 초기화합니다. `DHTPIN`은 센서의 데이터 핀이 연결된 Arduino 디지털 핀을 정의합니다 (기본값: 4번 핀). `DHTTYPE`은 `DHT11`로 명시적으로 정의되어 있습니다.
*   **데이터 읽기:** `loop()` 함수 내에서 `dht.readHumidity()`와 `dht.readTemperature()` 함수를 사용하여 습도와 온도를 읽습니다.
*   **오류 처리:** 센서 읽기 실패 시 `isnan()` 함수를 사용하여 유효하지 않은 값을 감지하고, 시리얼 모니터에 오류 메시지를 출력합니다.
*   **체감 온도 계산:** `dht.computeHeatIndex()` 함수를 사용하여 습도와 온도를 기반으로 체감 온도를 계산합니다.
*   **시리얼 모니터 출력:** 읽어온 습도, 섭씨 온도, 화씨 온도, 그리고 섭씨 및 화씨 체감 온도를 시리얼 모니터에 보기 좋게 출력합니다.
*   **측정 간 지연:** `delay(2000)`을 사용하여 2초마다 센서 값을 측정합니다.

## 사용된 개념

*   **DHT11 센서:** 온도와 습도를 측정하는 디지털 센서.
*   **외부 라이브러리:** Adafruit DHT Sensor Library 및 Adafruit Unified Sensor Lib를 사용하여 센서 데이터를 쉽게 읽고 처리.
*   **아날로그/디지털 핀:** DHT 센서는 단일 디지털 핀을 통해 통신하지만, 내부적으로는 아날로그 신호를 처리합니다.
*   **시리얼 통신:** `Serial.begin()`, `Serial.print()`, `Serial.println()` 함수를 사용한 센서 데이터 출력.
*   **부동 소수점 연산:** 온도 및 습도 값을 `float` 타입으로 처리하고 체감 온도를 계산.
*   **오류 처리:** `isnan()` 함수를 사용하여 센서 데이터의 유효성 검사.

## 하드웨어 연결 (예시)

*   **DHT11 센서:**
    *   VCC 핀 ↔ Arduino 5V
    *   데이터 핀 ↔ Arduino 디지털 핀 4번 (`DHTPIN`)
    *   GND 핀 ↔ Arduino GND
    *   데이터 핀과 VCC 핀 사이에 10K옴 풀업 저항 연결 (권장).

## 라이브러리 설치

이 스케치를 컴파일하고 실행하려면 다음 라이브러리들을 Arduino IDE의 라이브러리 관리자(`스케치(Sketch)` > `라이브러리 포함(Include Library)` > `라이브러리 관리(Manage Libraries)`)에서 검색하여 설치해야 합니다:

1.  **DHT sensor library** by Adafruit
2.  **Adafruit Unified Sensor** by Adafruit
