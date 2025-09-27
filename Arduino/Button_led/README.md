# Button_led: Basic Button Controlled LED Toggle

이 프로젝트는 Arduino를 사용하여 푸시 버튼 입력에 따라 LED를 토글(켜고 끄는)하는 기본적인 디지털 I/O 실습 코드입니다. 버튼이 눌릴 때마다 LED의 상태가 반전되며, 시리얼 모니터를 통해 LED의 상태 변화와 버튼이 눌린 횟수를 확인할 수 있습니다. 이는 버튼 입력 처리 및 디지털 출력 제어의 기초를 이해하는 데 유용합니다.

## 기능 및 로직

*   **버튼 입력 감지:** 디지털 핀 3번(`buttonPin`)에 연결된 푸시 버튼의 상태를 `digitalRead()` 함수를 사용하여 지속적으로 읽습니다.
*   **LED 토글 제어:**
    *   버튼의 현재 상태(`buttonState`)가 이전 상태(`buttonStateOld`)와 다를 때, 즉 버튼이 눌리거나 떼어지는 순간을 감지합니다.
    *   버튼이 눌린 상태(HIGH)일 때 `buttonFlag` 변수를 토글(`!buttonFlag`)하여 LED의 상태를 반전시킵니다.
    *   `digitalWrite(ledPin, HIGH)` 또는 `LOW`를 사용하여 디지털 핀 13번(`ledPin`)에 연결된 LED를 켜거나 끕니다.
*   **시리얼 모니터 출력:**
    *   `buttonFlag`의 상태를 시리얼 모니터에 출력하여 LED의 현재 상태를 나타냅니다.
    *   `cnt` 변수를 증가시켜 버튼이 눌린 횟수를 기록하고 시리얼 모니터에 출력합니다.
*   **상태 추적:** `buttonStateOld` 변수를 사용하여 버튼의 이전 상태를 저장하여 상태 변화를 정확하게 감지합니다.

## 사용된 개념

*   **디지털 I/O:** `pinMode()`, `digitalRead()`, `digitalWrite()` 함수를 사용한 디지털 핀 제어.
*   **변수 및 상수:** 핀 번호 정의 (`#define`), 버튼 상태 및 플래그 변수 (`buttonState`, `buttonFlag`, `buttonStateOld`, `cnt`).
*   **조건문:** `if` 문을 사용하여 버튼 상태 변화 감지 및 LED 제어 로직 구현.
*   **루프:** `loop()` 함수 내에서 지속적인 버튼 상태 확인 및 LED 제어.
*   **시리얼 통신:** `Serial.begin()`, `Serial.print()`, `Serial.println()` 함수를 사용한 디버깅 및 데이터 출력.

## 하드웨어 연결 (예시)

*   **LED:** 디지털 핀 13번 (220옴 저항을 통해 GND 연결).
*   **푸시 버튼:** 디지털 핀 3번 (풀업 또는 풀다운 저항 연결 필요).

## 참고

이 폴더에는 `Button.txt`, `layout.png`, `schematic.png` 파일이 포함되어 있어 하드웨어 연결 및 관련 설명에 대한 추가 정보를 제공할 수 있습니다. 이 코드는 기본적인 버튼 입력 처리와 LED 제어 로직을 학습하는 데 적합합니다.
