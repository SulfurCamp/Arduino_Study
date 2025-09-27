# AnalogReadSerial_CDS: CDS Sensor Controlled LED

이 프로젝트는 Arduino의 아날로그 입력 기능을 활용하여 CDS(조도 센서)의 값을 읽고, 그 값에 따라 LED를 제어하는 예제입니다. CDS 센서의 아날로그 값이 특정 임계값(threshold) 이하로 떨어지면 LED를 켜고, 임계값을 초과하면 LED를 끄는 방식으로 동작합니다. 센서의 아날로그 값과 이를 전압으로 변환한 값을 시리얼 모니터로 출력하여 센서의 동작을 실시간으로 확인할 수 있습니다.

## 기능 및 로직

*   **CDS 센서 값 읽기:** `analogRead(A1)` 함수를 사용하여 아날로그 핀 A1에 연결된 CDS 센서의 아날로그 값을 읽습니다. 이 값은 0부터 1023까지의 범위를 가집니다.
*   **LED 제어:**
    *   읽어온 `sensorValue`가 미리 정의된 `threshold` 값(600)보다 작거나 같고, LED가 현재 꺼져 있는 상태(`!ledState`)이면 LED를 켭니다 (`digitalWrite(ledPin, HIGH)`).
    *   `sensorValue`가 `threshold` 값보다 크고, LED가 현재 켜져 있는 상태(`ledState`)이면 LED를 끕니다 (`digitalWrite(ledPin, LOW)`).
*   **시리얼 모니터 출력:**
    *   LED가 켜질 때, 현재 `sensorValue`와 이를 5V 기준으로 변환한 전압 값을 시리얼 모니터에 출력합니다.
    *   "LED ON" 메시지를 출력하여 LED가 켜졌음을 알립니다.
*   **상태 변수:** `ledState` 불리언 변수를 사용하여 LED의 현재 상태(켜짐/꺼짐)를 추적하여 불필요한 `digitalWrite` 호출을 방지합니다.
*   **딜레이:** `delay(10)`을 사용하여 루프 실행 간 10ms의 짧은 지연을 줍니다.

## 사용된 개념

*   **아날로그 I/O:** `analogRead()` 함수를 사용한 아날로그 센서 값 읽기.
*   **디지털 I/O:** `pinMode()`, `digitalWrite()` 함수를 사용한 디지털 핀 제어.
*   **변수 및 상수:** `const int`로 핀 번호와 임계값 정의, `bool` 타입으로 LED 상태 추적.
*   **조건문:** `if-else if` 문을 사용하여 센서 값에 따른 LED 제어 로직 구현.
*   **시리얼 통신:** `Serial.begin()`, `Serial.print()`, `Serial.println()` 함수를 사용한 센서 데이터 및 상태 출력.
*   **데이터 타입 변환:** 아날로그 값을 전압으로 변환하는 계산.

## 하드웨어 연결 (예시)

*   **CDS 센서:** 아날로그 핀 A1 (일반적으로 저항과 함께 전압 분배 회로 구성).
*   **LED:** 디지털 핀 9번 (220옴 저항을 통해 GND 연결).

## 참고

이 폴더에는 `layout.png` 및 `schematic.png` 파일이 포함되어 있어 하드웨어 연결에 대한 시각적인 가이드를 제공할 수 있습니다. `AnalogReadSerial.txt` 파일은 이 프로젝트의 초기 아이디어가 가변 저항을 읽는 것이었음을 시사하지만, 실제 `.ino` 파일은 CDS 센서를 사용합니다.
