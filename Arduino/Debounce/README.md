# Debounce: Software Debouncing for Push Button Input

이 프로젝트는 Arduino에서 푸시 버튼 입력의 채터링(chattering) 현상을 소프트웨어적으로 제거하여 안정적인 버튼 입력을 처리하는 방법을 보여주는 예제입니다. 버튼이 눌릴 때마다 LED의 상태가 토글되며, `millis()` 함수를 사용하여 시간 간격을 측정하고 `debounceDelay`를 통해 일정 시간 동안의 노이즈를 무시함으로써 정확한 버튼 입력을 감지합니다. 이는 물리적인 버튼의 불안정한 신호를 안정적으로 처리하는 데 필수적인 기술입니다.

## 기능 및 로직

*   **버튼 입력 감지:** 디지털 핀 2번(`buttonPin`)에 연결된 푸시 버튼의 상태를 `digitalRead()` 함수를 사용하여 지속적으로 읽습니다.
*   **디바운싱 로직:**
    *   버튼의 현재 읽기 값(`reading`)이 이전 읽기 값(`lastButtonState`)과 다를 경우, `lastDebounceTime`을 현재 `millis()` 값으로 업데이트합니다. 이는 버튼 상태가 변경되었음을 감지하는 시작점입니다.
    *   `millis()`에서 `lastDebounceTime`을 뺀 값이 `debounceDelay`(50ms)보다 클 경우, 즉 버튼 상태가 일정 시간 동안 안정적으로 유지되었을 경우에만 해당 상태를 유효한 입력으로 간주합니다.
    *   유효한 입력으로 판단되면, `buttonState`를 업데이트하고, `buttonState`가 `HIGH`일 때(`if (buttonState == HIGH)`) LED의 상태(`ledState`)를 토글하고 `digitalWrite()`를 통해 LED를 제어합니다.
*   **LED 토글 제어:** 디지털 핀 13번(`ledPin`)에 연결된 LED의 상태를 `ledState` 변수에 따라 켜거나 끕니다.

## 사용된 개념

*   **디바운싱 (Debouncing):** 물리적인 스위치나 버튼에서 발생하는 짧은 시간 동안의 불안정한 신호(채터링)를 소프트웨어적으로 걸러내어 하나의 안정적인 입력으로 인식하게 하는 기술.
*   **시간 함수:** `millis()` 함수를 사용하여 프로그램 시작 이후 경과된 시간을 밀리초 단위로 측정.
*   **상태 머신:** `buttonState`, `lastButtonState`, `ledState`와 같은 변수를 사용하여 시스템의 현재 상태를 추적하고 관리.
*   **디지털 I/O:** `pinMode()`, `digitalRead()`, `digitalWrite()` 함수를 사용한 핀 제어.
*   **조건문:** `if` 문을 사용하여 복잡한 디바운싱 로직 구현.

## 하드웨어 연결 (예시)

*   **LED:** 디지털 핀 13번 (220옴 저항을 통해 GND 연결).
*   **푸시 버튼:** 디지털 핀 2번 (풀업 또는 풀다운 저항 연결 필요, 예시 코드 주석에 따르면 5V에 연결하고 10K 저항을 통해 GND 연결).

## 참고

이 폴더에는 `button.png`, `Debounce.txt`, `schematic.png` 파일이 포함되어 있어 하드웨어 연결 및 관련 설명에 대한 추가 정보를 제공할 수 있습니다. 이 코드는 Arduino의 내장 "Debounce" 예제를 기반으로 하며, 안정적인 버튼 입력을 구현하는 데 중요한 개념을 다룹니다.
