# motor_pwm_button_interrupt_final: Motor PWM Control with Interrupts (Final Version)

이 프로젝트는 Arduino의 외부 인터럽트 기능을 활용하여 두 개의 푸시 버튼 입력을 처리하고, 이를 통해 DC 모터의 PWM(Pulse Width Modulation) 속도를 제어하는 최종 버전 예제입니다. 각 버튼에 인터럽트를 연결하여 버튼이 눌리는 이벤트를 감지하며, `RISING` 엣지(버튼이 눌렸다가 떼어지는 순간)에서 인터럽트가 발생하도록 설정되어 있습니다.

## 기능 및 로직

*   **모터 핀 설정:** 디지털 핀 9번(`motorPin`)을 모터 제어용 PWM 출력 핀으로 설정합니다.
*   **버튼 핀 설정:** 디지털 핀 2번(`BUTTON_1_PIN`)과 3번(`BUTTON_2_PIN`)을 버튼 입력 핀으로 설정합니다.
*   **외부 인터럽트 설정:**
    *   `BUTTON_1_PIN`에 `button1Isr` 함수를 `RISING` 엣지(버튼이 눌렸다가 떼어지는 순간) 인터럽트로 연결합니다.
    *   `BUTTON_2_PIN`에 `button2Isr` 함수를 `RISING` 엣지 인터럽트로 연결합니다.
    *   `interrupts()` 함수를 호출하여 전역 인터럽트를 활성화합니다.
*   **인터럽트 서비스 루틴 (ISR):**
    *   `button1Isr()` 및 `button2Isr()` 함수는 해당 버튼의 인터럽트가 발생할 때 호출됩니다.
    *   ISR 내에서 `volatile` 변수인 `buttonState`에 해당 버튼의 상태(`BUTTON1_ON` 또는 `BUTTON2_ON`)를 설정합니다. 이 코드에는 별도의 디바운싱 로직이 ISR 내에 포함되어 있지 않습니다.
*   **모터 PWM 제어:**
    *   `loop()` 함수 내에서 `buttonState`의 값을 확인합니다.
    *   `buttonState`가 `BUTTON1_ON`이면 `motorPwm` 값을 25씩 감소시키고, `motorPwm`이 0보다 작아지지 않도록 합니다.
    *   `buttonState`가 `BUTTON2_ON`이면 `motorPwm` 값을 25씩 증가시키고, `motorPwm`이 250을 초과하지 않도록 합니다.
    *   `analogWrite(motorPin, motorPwm)`를 사용하여 모터의 속도를 조절합니다.
    *   모터 속도 변경 후 `buttonState`를 `BUTTON_OFF`로 초기화합니다.
*   **시리얼 모니터 출력:** 모터의 현재 `motorPwm` 값을 시리얼 모니터에 출력합니다.

## 사용된 개념

*   **외부 인터럽트:** 특정 핀의 상태 변화를 감지하여 프로그램의 흐름을 즉시 변경하는 고급 기능. `attachInterrupt()`, `digitalPinToInterrupt()` 함수 사용.
*   **인터럽트 서비스 루틴 (ISR):** 인터럽트 발생 시 실행되는 함수. ISR 내에서는 `volatile` 변수를 통해 `loop()` 함수와 통신합니다.
*   **PWM (Pulse Width Modulation):** `analogWrite()` 함수를 사용하여 DC 모터의 속도를 제어하는 기술.
*   **`volatile` 키워드:** ISR과 메인 코드 간에 공유되는 변수(`buttonState`, `motorPwm`)의 일관성을 보장합니다.
*   **디지털 I/O:** `pinMode()` 함수를 사용한 핀 제어.
*   **시리얼 통신:** `Serial.begin()`, `Serial.println()` 함수를 사용한 모터 속도 로깅.

## 하드웨어 연결 (예시)

*   **푸시 버튼 1:** 디지털 핀 2번 (인터럽트 핀).
*   **푸시 버튼 2:** 디지털 핀 3번 (인터럽트 핀).
*   **DC 모터:** 디지털 핀 9번 (`motorPin`, PWM 지원 핀). (모터 드라이버(예: L298N)가 필요합니다.)

## 참고

이 폴더에는 `motor_pwm_button_interrupt.ino` 파일이 포함되어 있으며, 이는 이 프로젝트의 동일한 코드 또는 이전 버전으로 보입니다. 이 코드는 이전 `motor_pwm_button_copy_ezbutton2` 버전과 유사하지만, `RISING` 엣지에서 인터럽트를 트리거하고 ISR 내에 디바운싱 로직이 명시적으로 포함되어 있지 않습니다. 실제 환경에서는 버튼의 채터링으로 인해 의도치 않은 동작이 발생할 수 있으므로, 하드웨어 또는 소프트웨어 디바운싱을 추가하는 것이 좋습니다.
