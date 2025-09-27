# Homework_clock_rtc_lcd_useinterrupt_sol_22: Real-Time Clock (RTC) and I2C LCD Display (Solution with Initial Time Setting)

이 프로젝트는 Arduino를 사용하여 DS1302 Real-Time Clock (RTC) 모듈로부터 현재 시간 정보를 읽어와 I2C LCD 화면에 표시하는 예제의 솔루션 버전입니다. `MsTimer2` 라이브러리를 활용한 타이머 인터럽트와 플래그(`updateFlag`)를 사용하여 1초마다 LCD 업데이트를 트리거하는 방식을 채택합니다. 이는 인터럽트 서비스 루틴(ISR) 내에서 복잡한 작업을 피하고, `loop()` 함수에서 실제 디스플레이 업데이트를 수행하는 더 효율적이고 안정적인 패턴을 보여줍니다. 특히, `setup()` 함수에서 RTC 모듈의 초기 시간을 설정하는 기능과 `snprintf()`를 사용한 안전한 문자열 포맷팅, 그리고 요일 문자열 배열을 활용하는 개선된 로직을 포함합니다.

## 기능 및 로직

*   **RTC 모듈 초기화 및 시간 설정:** `DS1302 rtc(4, 5, 6)`를 사용하여 RTC 모듈을 초기화하고, `rtc.setDOW()`, `rtc.setTime()`, `rtc.setDate()` 함수를 통해 RTC의 초기 날짜와 시간을 설정합니다.
*   **I2C LCD 초기화:** `LiquidCrystal_I2C lcd(0x27, 16, 2)`를 사용하여 I2C LCD를 초기화하고 백라이트를 켭니다.
*   **타이머 인터럽트 설정:** `MsTimer2::set(1000, onTimer)`를 호출하여 1000밀리초(1초)마다 `onTimer()` 함수가 실행되도록 Timer2를 설정하고 시작합니다.
*   **`onTimer()` 함수 (ISR):** 이 함수는 인터럽트가 발생할 때 호출되며, `volatile` 변수인 `updateFlag`를 `true`로 설정합니다.
*   **`loop()` 함수:**
    *   `updateFlag`가 `true`인지 지속적으로 확인합니다.
    *   `updateFlag`가 `true`이면, `updateFlag`를 `false`로 초기화한 후 RTC로부터 현재 시간(`Time t`)을 읽어옵니다.
    *   `snprintf()` 함수를 사용하여 날짜(`dateStr`)와 시간 및 요일(`timeStr`) 정보를 안전하게 문자열로 포맷합니다. `dowTable` 배열을 사용하여 요일 문자열을 가져옵니다.
    *   `lcd.setCursor()`와 `lcd.print()`를 사용하여 포맷된 날짜와 시간을 LCD에 출력합니다.
    *   시리얼 모니터로도 시간 정보를 출력하여 디버깅을 돕습니다.

## 사용된 개념

*   **Real-Time Clock (RTC):** DS1302와 같은 RTC 모듈을 사용하여 전원이 꺼져도 시간을 유지하는 방법.
*   **I2C 통신:** `Wire.h` 라이브러리를 사용하여 Arduino와 I2C 장치(LCD 모듈) 간의 통신.
*   **LCD 제어:** `LiquidCrystal_I2C.h` 라이브러리를 사용하여 I2C LCD 모듈에 텍스트를 표시.
*   **타이머 인터럽트:** `MsTimer2` 라이브러리를 사용하여 정확한 시간 간격으로 특정 함수를 주기적으로 실행.
*   **인터럽트와 플래그:** ISR 내에서 플래그를 설정하고 `loop()` 함수에서 플래그를 확인하여 실제 작업을 수행하는 패턴.
*   **`volatile` 키워드:** ISR과 메인 코드 간에 공유되는 변수(`updateFlag`, `Time t`)의 일관성을 보장하기 위해 사용.
*   **안전한 문자열 포맷팅:** `snprintf()` 함수를 사용하여 버퍼 오버플로우를 방지하고 문자열을 포맷.
*   **배열 활용:** `dowTable` 배열을 사용하여 요일 문자열을 효율적으로 관리.

## 하드웨어 연결 (예시)

*   **DS1302 RTC 모듈:**
    *   CLK 핀 ↔ Arduino 디지털 핀 4번
    *   DAT 핀 ↔ Arduino 디지털 핀 5번
    *   RST 핀 ↔ Arduino 디지털 핀 6번
    *   VCC ↔ Arduino 5V
    *   GND ↔ Arduino GND
*   **I2C LCD 모듈:**
    *   SDA 핀 ↔ Arduino SDA 핀 (Arduino Uno의 경우 A4)
    *   SCL 핀 ↔ Arduino SCL 핀 (Arduino Uno의 경우 A5)
    *   VCC 핀 ↔ Arduino 5V
    *   GND 핀 ↔ Arduino GND

## 라이브러리 설치

이 스케치를 컴파일하고 실행하려면 Arduino IDE의 라이브러리 관리자(`스케치(Sketch)` > `라이브러리 포함(Include Library)` > `라이브러리 관리(Manage Libraries)`)에서 다음 라이브러리들을 검색하여 설치해야 합니다:

1.  **LiquidCrystal I2C** (또는 "LiquidCrystal_I2C")
2.  **DS1302RTC** (또는 "DS1302")
3.  **MsTimer2**
