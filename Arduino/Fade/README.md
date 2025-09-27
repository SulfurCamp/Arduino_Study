# Fade: LED Brightness Control using analogWrite()

이 프로젝트는 Arduino의 `analogWrite()` 함수를 사용하여 LED의 밝기를 점진적으로 변화시키는(페이드 인/아웃) 예제입니다. PWM(Pulse Width Modulation) 기능을 활용하여 LED의 밝기를 0부터 255까지 조절하고, 다시 0으로 돌아오는 과정을 반복합니다. 시리얼 모니터로 현재 밝기 값과 해당 전압 값을 출력하여 밝기 변화를 시각적으로 확인할 수 있습니다.

## 기능 및 로직

*   **LED 밝기 제어:** `analogWrite(led, brightness)` 함수를 사용하여 `brightness` 변수 값에 따라 LED의 밝기를 조절합니다. `brightness` 값은 0(완전히 꺼짐)부터 255(최대 밝기)까지의 범위를 가집니다.
*   **페이드 인/아웃:** `brightness` 변수를 `fadeAmount`만큼 증가시키거나 감소시켜 LED의 밝기를 점진적으로 변화시킵니다. `brightness`가 0 또는 255에 도달하면 `fadeAmount`의 부호를 반전시켜 페이드 방향을 바꿉니다.
*   **시리얼 모니터 출력:** 현재 `brightness` 값과 이를 5V 기준으로 변환한 전압 값을 시리얼 모니터에 출력합니다.
*   **딜레이:** `delay(100)`을 사용하여 각 밝기 변화 단계 사이에 100ms의 지연을 줍니다.

## 사용된 개념

*   **PWM (Pulse Width Modulation):** 디지털 핀에서 아날로그 출력을 시뮬레이션하는 기술. 펄스의 폭을 조절하여 LED의 밝기나 모터의 속도 등을 제어합니다.
*   **`analogWrite()` 함수:** PWM 기능을 지원하는 핀에서 아날로그 출력을 생성하는 함수.
*   **변수 및 상수:** `led`, `brightness`, `fadeAmount` 변수를 사용하여 LED 핀, 밝기, 변화량 관리.
*   **조건문:** `if` 문을 사용하여 밝기 범위 제한 및 페이드 방향 전환.
*   **시리얼 통신:** `Serial.begin()`, `Serial.print()`, `Serial.println()` 함수를 사용한 디버깅 및 값 출력.

## 하드웨어 연결 (예시)

*   **LED:** 디지털 핀 13번 (220옴 저항을 통해 GND 연결).
    *   **주의:** 대부분의 Arduino 보드에서 디지털 핀 13번은 PWM을 지원하지 않습니다. `analogWrite()` 함수를 사용하려면 PWM을 지원하는 핀(예: 3, 5, 6, 9, 10, 11번 핀)에 LED를 연결해야 합니다. 이 스케치에서는 핀 13번을 사용하고 있으므로, 의도한 대로 LED 밝기 조절이 되지 않을 수 있습니다.

## 참고

이 폴더에는 `Fade.txt`, `layout.png`, `schematic.png` 파일이 포함되어 있어 하드웨어 연결 및 관련 설명에 대한 추가 정보를 제공할 수 있습니다. 이 코드는 `analogWrite()` 함수와 PWM 개념을 학습하는 데 유용하지만, 올바른 PWM 핀 사용에 대한 이해가 필요합니다.
