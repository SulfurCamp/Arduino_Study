# Homework_clock_rtc_lcd: Real-Time Clock (RTC) and I2C LCD Display

이 프로젝트는 Arduino를 사용하여 DS1302 Real-Time Clock (RTC) 모듈로부터 현재 시간 정보를 읽어와 I2C LCD 화면에 표시하는 예제입니다. `MsTimer2` 라이브러리를 활용하여 1초마다 LCD를 업데이트함으로써 정확한 시계 기능을 구현합니다. 이는 RTC 모듈 사용법, I2C 통신, 그리고 타이머 인터럽트를 이용한 주기적인 디스플레이 업데이트를 학습하는 데 유용합니다.

## 기능 및 로직

*   **RTC 모듈 초기화:** `DS1302 rtc(4, 5, 6)`를 사용하여 DS1302 RTC 모듈을 디지털 핀 4, 5, 6에 연결하여 초기화합니다. `rtc.halt(false)` 및 `rtc.writeProtect(false)`를 통해 RTC의 동작을 활성화합니다.
*   **I2C LCD 초기화:** `LiquidCrystal_I2C lcd(0x27, 16, 2)`를 사용하여 I2C LCD를 초기화하고 백라이트를 켭니다.
*   **타이머 인터럽트 설정:** `MsTimer2::set(1000, SecondTime)`를 호출하여 1000밀리초(1초)마다 `SecondTime()` 함수가 실행되도록 Timer2를 설정하고 시작합니다.
*   **`SecondTime()` 함수 (ISR):**
    *   `rtc.getTime()`을 호출하여 RTC 모듈로부터 현재 시간(`Time t`)을 읽어옵니다.
    *   `sprintf()` 함수를 사용하여 연도, 월, 일 정보를 `line1` 문자열에 포맷합니다.
    *   `rtc.getDOWStr()`을 사용하여 요일 문자열을 가져와 `day` 배열에 저장합니다.
    *   `sprintf()` 함수를 사용하여 시, 분, 초 및 요일 정보를 `line2` 문자열에 포맷합니다.
    *   `lcd.setCursor()`와 `lcd.print()`를 사용하여 `line1` (날짜)을 LCD의 첫 번째 줄에, `line2` (시간 및 요일)를 두 번째 줄에 출력합니다.
*   **`loop()` 함수:** 비어있으므로, 모든 주요 로직은 Timer2 인터럽트에 의해 주기적으로 실행되는 `SecondTime()` 함수에서 처리됩니다.

## 사용된 개념

*   **Real-Time Clock (RTC):** DS1302와 같은 RTC 모듈을 사용하여 전원이 꺼져도 시간을 유지하는 방법.
*   **I2C 통신:** `Wire.h` 라이브러리를 사용하여 Arduino와 I2C 장치(LCD 모듈) 간의 통신.
*   **LCD 제어:** `LiquidCrystal_I2C.h` 라이브러리를 사용하여 I2C LCD 모듈에 텍스트를 표시.
*   **타이머 인터럽트:** `MsTimer2` 라이브러리를 사용하여 정확한 시간 간격으로 특정 함수를 주기적으로 실행.
*   **문자열 포맷팅:** `sprintf()` 함수를 사용하여 숫자 데이터를 문자열로 변환하고 특정 형식으로 정렬.
*   **`volatile` 키워드:** 인터럽트 서비스 루틴에서 접근하는 변수(`Time t`)는 `volatile`로 선언되어야 합니다. (이 코드에서는 `t`가 전역 변수로 선언되어 ISR에서 사용되므로 `volatile`이 필요할 수 있습니다.)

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
