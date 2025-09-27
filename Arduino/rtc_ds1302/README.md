# rtc_ds1302: DS1302 Real-Time Clock (RTC) Module Basic Example

이 프로젝트는 Arduino와 DS1302 Real-Time Clock (RTC) 모듈을 사용하여 현재 날짜와 시간 정보를 읽어와 시리얼 모니터로 출력하는 기본적인 예제입니다. RTC 모듈은 전원이 공급되지 않아도 내장 배터리를 통해 시간을 계속 유지하므로, Arduino가 재시작되거나 전원이 꺼져도 정확한 시간 정보를 얻을 수 있습니다. 이 스케치는 RTC 모듈의 초기 설정 방법과 시간 정보를 다양한 형식으로 읽고 출력하는 방법을 보여줍니다.

## 기능 및 로직

*   **RTC 모듈 초기화:** `DS1302 rtc(4, 5, 6)`를 사용하여 DS1302 RTC 모듈을 디지털 핀 4(CE/RST), 5(DATA), 6(CLK)에 연결하여 초기화합니다.
*   **RTC 설정 활성화:** `rtc.halt(false)`를 호출하여 RTC를 동작 모드로 설정하고, `rtc.writeProtect(false)`를 호출하여 시간 변경이 가능하도록 설정합니다.
*   **초기 시간 설정:** `setup()` 함수에서 `rtc.setDOW()`, `rtc.setTime()`, `rtc.setDate()` 함수를 사용하여 RTC 모듈의 초기 날짜와 시간을 설정합니다. (예: 2025년 5월 16일 금요일 17:58:00)
*   **시간 정보 읽기 및 출력:** `loop()` 함수에서 `rtc.getDOWStr()`, `rtc.getDateStr()`, `rtc.getTimeStr()` 함수를 사용하여 요일, 날짜, 시간 정보를 문자열 형식으로 읽어와 시리얼 모니터에 출력합니다.
*   **세부 시간 정보 출력:** `rtc.getTime()`을 통해 `Time` 구조체(`t`)를 얻어와 연도, 월, 일, 시, 분, 초, 요일 등 각 시간 구성 요소를 개별적으로 시리얼 모니터에 출력합니다.
*   **주기적인 업데이트:** `delay(1000)`을 사용하여 1초마다 시간 정보를 업데이트하고 시리얼 모니터에 출력합니다.

## 사용된 개념

*   **Real-Time Clock (RTC):** DS1302와 같은 RTC 모듈을 사용하여 전원이 꺼져도 시간을 유지하는 하드웨어 모듈.
*   **외부 라이브러리:** `DS1302.h` 라이브러리를 사용하여 DS1302 RTC 모듈을 쉽게 제어.
*   **시리얼 통신:** `Serial.begin()`, `Serial.print()`, `Serial.println()` 함수를 사용한 시간 정보 출력 및 디버깅.
*   **시간 데이터 구조:** `Time` 구조체를 사용하여 날짜와 시간의 각 구성 요소를 관리.
*   **디지털 I/O:** RTC 모듈과의 통신을 위한 디지털 핀 사용.

## 하드웨어 연결 (예시)

*   **DS1302 RTC 모듈:**
    *   VCC ↔ Arduino 5V
    *   GND ↔ Arduino GND
    *   CE (RST) 핀 ↔ Arduino 디지털 핀 4번
    *   DATA 핀 ↔ Arduino 디지털 핀 5번
    *   CLK 핀 ↔ Arduino 디지털 핀 6번

## 라이브러리 설치

이 스케치를 컴파일하고 실행하려면 Arduino IDE의 라이브러리 관리자(`스케치(Sketch)` > `라이브러리 포함(Include Library)` > `라이브러리 관리(Manage Libraries)`)에서 "DS1302" 라이브러리를 검색하여 설치해야 합니다. (이 예제에서는 `DS1302.zip` 파일이 언급되어 있으므로, 해당 zip 파일을 통해 수동 설치할 수도 있습니다.)
