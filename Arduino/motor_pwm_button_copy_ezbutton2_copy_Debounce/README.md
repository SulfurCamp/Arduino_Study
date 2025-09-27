# motor_pwm_button_copy_ezbutton2_copy_Debounce: Motor PWM Control with Interrupts and Software Debouncing (Copy)

이 프로젝트는 Arduino의 외부 인터럽트 기능을 활용하여 두 개의 푸시 버튼 입력을 처리하고, 이를 통해 DC 모터의 PWM(Pulse Width Modulation) 속도를 제어하는 예제입니다. 각 버튼에 인터럽트를 연결하여 버튼이 눌리는 이벤트를 감지하며, 소프트웨어적인 디바운싱 로직을 인터럽트 서비스 루틴(ISR) 내에 구현하여 안정적인 입력을 보장합니다. 이 코드는 `motor_pwm_button_copy_ezbutton2` 프로젝트와 동일한 기능을 제공합니다.

## 기능 및 로직

*   **모터 핀 설정:** 디지털 핀 9번(`motorPin`)을 모터 제어용 PWM 출력 핀으로 설정합니다.
*   **버튼 핀 설정:** 디지털 핀 2번(`BUTTON_1_PIN`)과 3번(`BUTTON_2_PIN`)을 버튼 입력 핀으로 설정합니다. (이전 버전과 달리 `INPUT_PULLUP`이 아닌 `INPUT`으로 설정되어 외부 풀업/풀다운 저항이 필요할 수 있습니다.)
*   **외부 인터럽트 설정:**
    *   `BUTTON_1_PIN`에 `button1Isr` 함수를 `FALLING` 엣지(버튼이 눌릴 때) 인터럽트로 연결합니다.
    *   `BUTTON_2_PIN`에 `button2Isr` 함수를 `FALLING` 엣지 인터럽트로 연결합니다.
*   **인터럽트 서비스 루틴 (ISR) 및 디바운싱:**
    *   `button1Isr()` 및 `button2Isr()` 함수는 해당 버튼의 인터럽트가 발생할 때 호출됩니다.
    *   ISR 내에서 `millis()`와 `debounceDelay`를 사용하여 소프트웨어 디바운싱을 구현합니다. 일정 시간(`debounceDelay`) 내에 다시 인터럽트가 발생하지 않도록 합니다.
    *   유효한 버튼 입력이 감지되면 `volatile` 변수인 `buttonState`에 해당 버튼의 상태(`BUTTON1_ON` 또는 `BUTTON2_ON`)를 설정하고, 해당 인터럽트를 일시적으로 비활성화(`detachInterrupt()`)하여 중복 트리거를 방지합니다.
*   **모터 PWM 제어:**
    *   `loop()` 함수 내에서 `buttonState`의 값을 확인합니다.
    *   `buttonState`가 `BUTTON1_ON`이면 `motorPower` 값을 25씩 감소시키고, `motorPower`가 0보다 작아지지 않도록 합니다.
    *   `buttonState`가 `BUTTON2_ON`이면 `motorPower` 값을 25씩 증가시키고, `motorPower`가 250을 초과하지 않도록 합니다.
    *   `analogWrite(motorPin, motorPower)`를 사용하여 모터의 속도를 조절합니다.
    *   모터 속도 변경 후 `buttonState`를 `BUTTON_OFF`로 초기화하고, 인터럽트를 다시 활성화(`attachInterrupt()`)합니다.
*   **시리얼 모니터 출력:** 모터의 현재 `motorPower` 값을 시리얼 모니터에 출력합니다.

## 사용된 개념

*   **외부 인터럽트:** 특정 핀의 상태 변화를 감지하여 프로그램의 흐름을 즉시 변경하는 고급 기능. `attachInterrupt()`, `digitalPinToInterrupt()` 함수 사용.
*   **인터럽트 서비스 루틴 (ISR):** 인터럽트 발생 시 실행되는 함수. ISR 내에서 `millis()`를 사용하여 디바운싱을 구현하고, `volatile` 변수를 통해 `loop()` 함수와 통신합니다.
*   **소프트웨어 디바운싱:** `millis()` 함수를 사용하여 버튼의 채터링을 제거하는 기법.
*   **PWM (Pulse Width Modulation):** `analogWrite()` 함수를 사용하여 DC 모터의 속도를 제어하는 기술.
*   **`volatile` 키워드:** ISR과 메인 코드 간에 공유되는 변수(`buttonState`, `lastDebounceTime1`, `lastDebounceTime2`)의 일관성을 보장합니다.
*   **디지털 I/O:** `pinMode()`, `digitalRead()` (ISR 내에서 간접적으로) 함수를 사용한 핀 제어.
*   **시리얼 통신:** `Serial.begin()`, `Serial.println()` 함수를 사용한 모터 속도 로깅.

## 하드웨어 연결 (예시)

*   **푸시 버튼 1:** 디지털 핀 2번 (인터럽트 핀). 외부 풀업/풀다운 저항이 필요할 수 있습니다.
*   **푸시 버튼 2:** 디지털 핀 3번 (인터럽트 핀). 외부 풀업/풀다운 저항이 필요할 수 있습니다.
*   **DC 모터:** 디지털 핀 9번 (`motorPin`, PWM 지원 핀). (모터 드라이버(예: L298N)가 필요합니다.)

## 참고

이 코드는 `motor_pwm_button_copy_ezbutton2` 프로젝트의 복사본으로 보이며, `INPUT_PULLUP` 대신 `INPUT`을 사용한 점을 제외하면 기능적으로 동일합니다. 이는 직접 외부 풀업/풀다운 저항을 연결하는 시나리오를 가정할 수 있습니다.
