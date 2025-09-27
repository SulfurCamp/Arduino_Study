# FlashLed_timer2_lowpower: LED Blinking with Timer2 Interrupt and Low Power Mode

이 프로젝트는 Arduino의 Timer2 하드웨어 타이머와 `MsTimer2` 라이브러리를 사용하여 LED를 제어하고, `LowPower` 라이브러리를 활용하여 Arduino를 저전력 모드로 전환하여 전력 소비를 최소화하는 예제입니다. 타이머 인터럽트와 저전력 모드를 결합하여 배터리 구동 애플리케이션에서 전력 효율을 높이는 방법을 보여줍니다.

## 기능 및 로직

*   **`MsTimer2` 라이브러리 사용:** `MsTimer2::set(1000, flash)`를 호출하여 1000밀리초(1초)마다 `flash()` 함수(인터럽트 서비스 루틴, ISR)가 실행되도록 Timer2를 설정합니다.
*   **인터럽트 서비스 루틴 (`flash()`):**
    *   `timer2Flag`를 `true`로 설정하여 `loop()` 함수에 인터럽트가 발생했음을 알립니다.
    *   `timer2Cnt`를 1 증가시켜 인터럽트 발생 횟수를 기록합니다.
*   **저전력 모드 및 LED 제어:** `loop()` 함수 내에서 `LowPower.idle(SLEEP_2S, ...)`를 호출하여 Arduino를 2초 동안 저전력 Idle 모드로 전환합니다. 2초 후 깨어나면 `state` 변수를 토글하고 `digitalWrite()`를 통해 LED를 켜거나 끕니다.
*   **`volatile` 키워드:** `timer2Flag`와 `timer2Cnt` 변수는 ISR과 `loop()` 함수에서 모두 접근하므로 `volatile`로 선언하여 컴파일러 최적화로 인한 문제를 방지합니다.

## 사용된 개념

*   **하드웨어 타이머:** Arduino 보드에 내장된 타이머/카운터 기능을 사용하여 정확한 시간 간격으로 이벤트를 발생시키는 방법.
*   **타이머 인터럽트:** 하드웨어 타이머가 설정된 시간에 도달하면 자동으로 특정 함수(ISR)를 실행하는 메커니즘.
*   **`MsTimer2` 라이브러리:** Timer2를 밀리초 단위로 쉽게 설정하고 사용할 수 있도록 돕는 라이브러리.
*   **저전력 모드:** `LowPower` 라이브러리를 사용하여 Arduino의 전력 소비를 줄이는 방법. `SLEEP_2S`는 2초 동안 절전 모드로 진입함을 의미합니다.
*   **인터럽트 서비스 루틴 (ISR):** 인터럽트 발생 시 실행되는 함수.
*   **`volatile` 키워드:** 컴파일러가 변수를 최적화하지 않도록 지시하여, ISR과 메인 코드 간에 공유되는 변수의 일관성을 보장합니다.
*   **디지털 I/O:** `pinMode()`, `digitalWrite()` 함수를 사용한 LED 제어.

## 하드웨어 연결 (예시)

*   **LED:** 디지털 핀 13번 (`led_pin`, `LED_BUILTIN`) (220옴 저항을 통해 GND 연결).

## 라이브러리 설치

이 스케치를 컴파일하고 실행하려면 다음 라이브러리들을 Arduino IDE의 라이브러리 관리자(`스케치(Sketch)` > `라이브러리 포함(Include Library)` > `라이브러리 관리(Manage Libraries)`)에서 검색하여 설치해야 합니다:

1.  **MsTimer2**
2.  **Low-Power**
