# FlashLed_timer2_timer2Flag2: LED Blinking using Timer2 Interrupt (3-second interval, Copy)

이 프로젝트는 Arduino의 Timer2 하드웨어 타이머와 `MsTimer2` 라이브러리를 활용하여 LED를 정확한 시간 간격으로 깜빡이는 예제입니다. `delay()` 함수와 달리, 타이머 인터럽트는 `loop()` 함수가 다른 작업을 수행하는 동안에도 백그라운드에서 정밀한 시간 제어를 가능하게 합니다. 이 스케치는 3초마다 LED의 상태를 토글하여 깜빡이는 기능을 구현합니다. 이 코드는 `FlashLed_timer2_timer2Flag` 프로젝트와 동일한 기능을 제공합니다.

## 기능 및 로직

*   **`MsTimer2` 라이브러리 사용:** `MsTimer2::set(1000, flash)`를 호출하여 1000밀리초(1초)마다 `flash()` 함수(인터럽트 서비스 루틴, ISR)가 실행되도록 Timer2를 설정합니다.
*   **인터럽트 서비스 루틴 (`flash()`):**
    *   `timer2Flag`를 `true`로 설정하여 `loop()` 함수에 인터럽트가 발생했음을 알립니다.
    *   `timer2Cnt`를 1 증가시켜 인터럽트 발생 횟수를 기록합니다.
*   **LED 제어 로직:** `loop()` 함수 내에서 `timer2Flag`가 `true`이고 `timer2Cnt`가 3의 배수일 때(`!(timer2Cnt%3)`), 즉 3초마다 LED의 상태(`state`)를 토글하고 `digitalWrite()`를 통해 LED를 켜거나 끕니다. 이후 `timer2Flag`를 `false`로 초기화합니다.
*   **`volatile` 키워드:** `timer2Flag`와 `timer2Cnt` 변수는 ISR과 `loop()` 함수에서 모두 접근하므로 `volatile`로 선언하여 컴파일러 최적화로 인한 문제를 방지합니다.

## 사용된 개념

*   **하드웨어 타이머:** Arduino 보드에 내장된 타이머/카운터 기능을 사용하여 정확한 시간 간격으로 이벤트를 발생시키는 방법.
*   **타이머 인터럽트:** 하드웨어 타이머가 설정된 시간에 도달하면 자동으로 특정 함수(ISR)를 실행하는 메커니즘.
*   **`MsTimer2` 라이브러리:** Timer2를 밀리초 단위로 쉽게 설정하고 사용할 수 있도록 돕는 라이브러리.
*   **인터럽트 서비스 루틴 (ISR):** 인터럽트 발생 시 실행되는 함수.
*   **`volatile` 키워드:** 컴파일러가 변수를 최적화하지 않도록 지시하여, ISR과 메인 코드 간에 공유되는 변수의 일관성을 보장합니다.
*   **디지털 I/O:** `pinMode()`, `digitalWrite()` 함수를 사용한 LED 제어.

## 하드웨어 연결 (예시)

*   **LED:** 디지털 핀 13번 (`led_pin`, `LED_BUILTIN`) (220옴 저항을 통해 GND 연결).

## 라이브러리 설치

이 스케치를 컴파일하고 실행하려면 Arduino IDE의 라이브러리 관리자(`스케치(Sketch)` > `라이브러리 포함(Include Library)` > `라이브러리 관리(Manage Libraries)`)에서 "MsTimer2" 라이브러리를 검색하여 설치해야 합니다.
