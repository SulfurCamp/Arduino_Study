# HelloWorld: I2C LCD Display Example

이 프로젝트는 Arduino와 I2C LCD 모듈을 사용하여 "Hello, world!" 메시지를 LCD 화면에 출력하는 기본적인 예제입니다. `Wire.h` (I2C 통신) 및 `LiquidCrystal_I2C.h` (I2C LCD 제어) 라이브러리를 활용하여 LCD를 초기화하고, 백라이트를 켠 후 지정된 위치에 텍스트를 표시합니다. 이는 I2C 통신을 통한 외부 디스플레이 제어의 기초를 학습하는 데 유용합니다.

## 기능 및 로직

*   **I2C LCD 초기화:** `LiquidCrystal_I2C lcd(0x27, 20, 4)`를 사용하여 LCD 객체를 생성합니다. 여기서 `0x27`은 LCD의 I2C 주소, `20`은 컬럼 수, `4`는 행 수를 나타냅니다. `lcd.init()`을 호출하여 LCD를 초기화합니다.
*   **백라이트 제어:** `lcd.backlight()`를 호출하여 LCD의 백라이트를 켭니다.
*   **커서 위치 설정:** `lcd.setCursor(0, 0)` 및 `lcd.setCursor(0, 1)`을 사용하여 텍스트를 출력할 시작 위치(컬럼, 행)를 설정합니다.
*   **메시지 출력:** `lcd.print()` 함수를 사용하여 "Hello, world!"와 "Ywrobot Arduino!" 메시지를 LCD에 출력합니다.
*   **`loop()` 함수:** 비어있으므로, `setup()` 함수에서 한 번 실행된 후 LCD에 메시지가 계속 표시됩니다.

## 사용된 개념

*   **I2C 통신:** `Wire.h` 라이브러리를 사용하여 Arduino와 I2C 장치(LCD 모듈) 간의 통신.
*   **LCD 제어:** `LiquidCrystal_I2C.h` 라이브러리를 사용하여 I2C LCD 모듈의 초기화, 백라이트 제어, 커서 위치 설정, 텍스트 출력.
*   **외부 라이브러리:** I2C LCD를 쉽게 제어하기 위한 `LiquidCrystal_I2C` 라이브러리 활용.
*   **디스플레이 출력:** 텍스트 정보를 외부 디스플레이 장치에 표시하는 방법.

## 하드웨어 연결 (예시)

*   **I2C LCD 모듈:**
    *   SDA 핀 ↔ Arduino SDA 핀 (Arduino Uno의 경우 A4)
    *   SCL 핀 ↔ Arduino SCL 핀 (Arduino Uno의 경우 A5)
    *   VCC 핀 ↔ Arduino 5V
    *   GND 핀 ↔ Arduino GND

## 라이브러리 설치

이 스케치를 컴파일하고 실행하려면 Arduino IDE의 라이브러리 관리자(`스케치(Sketch)` > `라이브러리 포함(Include Library)` > `라이브러리 관리(Manage Libraries)`)에서 "LiquidCrystal I2C" 라이브러리를 검색하여 설치해야 합니다. (일반적으로 "LiquidCrystal I2C" 또는 "LiquidCrystal_I2C"로 검색 가능)
