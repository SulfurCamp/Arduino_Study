# iot_client_Bluetooth: Linux Client for TCP/IP and Bluetooth RFCOMM Bridge

이 프로젝트는 Linux 환경에서 동작하는 C 언어 기반의 클라이언트 애플리케이션으로, TCP/IP 소켓 통신과 Bluetooth RFCOMM 소켓 통신을 동시에 처리하여 두 통신 채널 간의 메시지를 중계하는 브릿지 역할을 수행합니다. 이 클라이언트는 원격 TCP/IP 서버에 연결하고, 특정 Bluetooth 장치(예: HC-06 모듈)에 연결하여 양방향 데이터 전송을 가능하게 합니다.

## 기능 및 로직

*   **TCP/IP 서버 연결:** 프로그램 실행 시 인자로 받은 IP 주소와 포트 번호를 사용하여 TCP/IP 서버에 소켓을 생성하고 연결합니다.
*   **Bluetooth RFCOMM 장치 연결:** 미리 정의된 Bluetooth 장치의 MAC 주소(`dest`)를 사용하여 RFCOMM 소켓을 생성하고 해당 Bluetooth 장치에 연결합니다.
*   **멀티스레딩:**
    *   `send_msg` 스레드: Bluetooth 장치로부터 데이터를 수신하여 TCP/IP 서버로 전송합니다. `select()` 함수를 사용하여 Bluetooth 소켓의 데이터 가용성을 모니터링합니다.
    *   `recv_msg` 스레드: TCP/IP 서버로부터 데이터를 수신하여 Bluetooth 장치로 전송합니다.
*   **데이터 중계:** Bluetooth를 통해 들어오는 메시지를 TCP/IP 서버로 전달하고, TCP/IP 서버로부터 오는 메시지를 Bluetooth 장치로 전달하여 양방향 통신을 구현합니다.
*   **오류 처리:** 소켓 생성, 연결, 읽기/쓰기 작업 중 발생하는 오류를 `error_handling()` 함수를 통해 처리합니다.

## 사용된 개념

*   **소켓 프로그래밍:** TCP/IP (IPv4) 및 Bluetooth RFCOMM 소켓 생성, 바인딩, 연결, 데이터 송수신.
*   **TCP/IP 통신:** 클라이언트-서버 모델에서 TCP 프로토콜을 사용한 신뢰성 있는 데이터 전송.
*   **Bluetooth RFCOMM:** Bluetooth Serial Port Profile (SPP)을 위한 RFCOMM 프로토콜을 사용한 통신.
*   **멀티스레딩 (Pthreads):** `pthread_create()`, `pthread_join()`을 사용하여 동시성 작업을 처리하고, `send_msg`와 `recv_msg` 스레드를 통해 독립적인 송수신 작업을 수행.
*   **I/O 멀티플렉싱 (`select()`):** `send_msg` 스레드에서 `select()` 함수를 사용하여 여러 파일 디스크립터(여기서는 Bluetooth 소켓)의 이벤트를 효율적으로 감지.
*   **리눅스 시스템 프로그래밍:** 파일 디스크립터, `read()`, `write()` 함수 등 리눅스 시스템 호출 사용.

## 파일 구성

*   `iot_client_bluetooth.c`: 이 프로젝트의 메인 C 소스 코드 파일입니다.
*   `build_bt.sh`: `iot_client_bluetooth.c` 파일을 컴파일하기 위한 쉘 스크립트입니다.

## 빌드 및 실행 방법

이 프로젝트는 Linux 환경에서 컴파일 및 실행되어야 합니다. Bluetooth 개발 라이브러리(`libbluetooth-dev`)가 설치되어 있어야 합니다.

1.  **필요한 라이브러리 설치 (Debian/Ubuntu 기준):**
    ```bash
    sudo apt-get update
    sudo apt-get install libbluetooth-dev
    ```
2.  **컴파일:**
    `build_bt.sh` 스크립트를 사용하여 컴파일합니다.
    ```bash
    ./build_bt.sh
    ```
    또는 GCC를 사용하여 직접 컴파일합니다.
    ```bash
    gcc -o iot_client_bluetooth iot_client_bluetooth.c -lbluetooth -lpthread
    ```
3.  **실행:**
    프로그램 실행 시 TCP/IP 서버의 IP 주소, 포트 번호, 그리고 클라이언트 이름을 인자로 제공해야 합니다.
    ```bash
    ./iot_client_bluetooth <서버_IP_주소> <서버_포트> <클라이언트_이름>
    ```
    예시:
    ```bash
    ./iot_client_bluetooth 192.168.0.100 8080 myClient
    ```

## 하드웨어/환경 요구사항

*   **Linux 운영체제:** Bluetooth 기능이 활성화된 Linux 시스템.
*   **Bluetooth 동글/내장 모듈:** Bluetooth 통신을 위한 하드웨어.
*   **Bluetooth 장치:** 연결할 HC-06과 같은 Bluetooth 모듈 (MAC 주소 `98:DA:60:09:9B:BC`는 예시이며, 실제 사용 시 연결할 장치의 MAC 주소로 변경해야 합니다).
*   **TCP/IP 서버:** 이 클라이언트가 연결할 수 있는 TCP/IP 서버가 실행 중이어야 합니다.
