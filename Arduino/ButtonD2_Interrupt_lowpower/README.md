# ButtonD2_Interrupt_lowpower: External Interrupt Controlled LED with Low Power Mode (Optimized)

이 프로젝트는 Arduino의 외부 인터럽트 기능을 활용하여 푸시 버튼 입력에 따라 LED를 제어하는 예제입니다. 특히, 디지털 핀 2번(인터럽트 핀)에 연결된 버튼의 `FALLING` 엣지(버튼이 눌리는 순간)를 감지하여 인터럽트를 발생시키고, 이를 통해 LED의 상태를 토글합니다. `LowPower` 라이브러리를 사용하여 Arduino를 저전력 모드(Idle)로 전환하여 전력 소비를 최소화하는 데 중점을 둡니다. 이 코드는 `ButtonD2_Interrupt` 프로젝트와 유사하지만, 시리얼 출력 부분을 최소화하여 저전력 동작에 더 최적화된 버전으로 보입니다.

## 기능 및 로직

*   **외부 인터럽트 설정:** 디지털 핀 2번(`interruptPin`)을 인터럽트 핀으로 설정하고, `attachInterrupt()` 함수를 사용하여 `FALLING` 엣지(HIGH에서 LOW로 변할 때)에서 `blink()` 함수(ISR)가 호출되도록 합니다.
*   **LED 제어:** 디지털 핀 13번(`ledPin`)에 연결된 LED의 상태를 제어합니다.
*   **인터럽트 서비스 루틴 (ISR):** `blink()` 함수는 인터럽트가 발생할 때 호출되며, `volatile` 변수인 `intFlag`를 `true`로 설정합니다. ISR 내에서는 최소한의 작업만 수행하여 효율성을 높입니다.
*   **LED 토글 로직:** `loop()` 함수 내에서 `intFlag`가 `true`일 때 `state` 변수를 토글하고, `digitalWrite()`를 사용하여 LED의 상태를 변경합니다. 이후 `intFlag`를 다시 `false`로 설정하여 다음 인터럽트를 기다립니다.
*   **저전력 모드:** `LowPower.idle(SLEEP_FOREVER, ...)` 함수를 사용하여 Arduino를 저전력 Idle 모드로 전환합니다. 이 모드에서는 CPU가 정지하고 대부분의 주변 장치가 꺼지지만, 외부 인터럽트가 발생하면 깨어나 `loop()` 함수를 다시 실행합니다. 이는 배터리 구동 장치에서 전력 효율을 높이는 데 중요합니다.
*   **시리얼 출력 최소화:** `Serial.println(state);` 부분이 주석 처리되어 있어, 저전력 모드에서의 불필요한 시리얼 통신을 줄였습니다.

## 사용된 개념

*   **외부 인터럽트:** 특정 핀의 상태 변화(엣지)를 감지하여 프로그램의 흐름을 즉시 변경하는 고급 기능. `attachInterrupt()`, `digitalPinToInterrupt()` 함수 사용.
*   **인터럽트 서비스 루틴 (ISR):** 인터럽트 발생 시 실행되는 특별한 함수. ISR 내에서는 전역 변수를 `volatile`로 선언하여 컴파일러 최적화를 방지하고, 가능한 한 짧고 빠르게 실행되어야 합니다.
*   **저전력 모드:** `LowPower` 라이브러리를 사용하여 Arduino의 전력 소비를 줄이는 방법.
*   **디지털 I/O:** `pinMode()`, `digitalWrite()` 함수를 사용한 핀 제어.
*   **시리얼 통신:** `Serial.begin()`, `Serial.println()` 함수를 사용한 디버깅 (초기 설정 시).

## 하드웨어 연결 (예시)

*   **LED:** 디지털 핀 13번 (220옴 저항을 통해 GND 연결).
*   **푸시 버튼:** 디지털 핀 2번 (인터럽트 핀). 버튼을 누르면 핀 2번이 LOW로 떨어지도록 연결 (예: 버튼 한쪽은 GND, 다른 한쪽은 핀 2번과 풀업 저항을 통해 5V 연결).

## 라이브러리 설치

이 스케치를 컴파일하고 실행하려면 Arduino IDE의 라이브러리 관리자(`스케치(Sketch)` > `라이브러리 포함(Include Library)` > `라이브러리 관리(Manage Libraries)`)에서 "Low-Power" 라이브러리를 검색하여 설치해야 합니다.
