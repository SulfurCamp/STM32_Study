# STM32 Microcontroller Programming Examples

이 폴더는 STMicroelectronics의 STM32 마이크로컨트롤러를 사용하여 개발된 프로그래밍 예제 및 실습 코드를 포함합니다. STM32는 ARM Cortex-M 코어를 기반으로 하는 고성능 마이크로컨트롤러 제품군으로, 다양한 임베디드 시스템 개발에 널리 사용됩니다.

## 학습 가능한 주요 개념

*   **GPIO 제어:** LED, 버튼 등 범용 입출력 핀 제어.
*   **인터럽트:** 외부 인터럽트, 타이머 인터럽트 등 인터럽트 처리.
*   **타이머/카운터:** PWM 생성, 지연 시간 구현 등 타이머 기능 활용.
*   **UART/USART 통신:** 시리얼 통신을 이용한 데이터 송수신.
*   **SPI/I2C 통신:** 센서, 외부 메모리 등 주변 장치와의 통신.
*   **ADC/DAC:** 아날로그-디지털 변환 및 디지털-아날로그 변환.
*   **DMA (Direct Memory Access):** CPU 개입 없이 데이터 전송.
*   **RTOS (Real-Time Operating System):** 실시간 운영체제 (예: FreeRTOS)를 활용한 태스크 관리.
*   **HAL (Hardware Abstraction Layer) / LL (Low-Layer) 라이브러리:** ST에서 제공하는 라이브러리를 이용한 하드웨어 제어.

## 폴더 구조 및 내용

이 폴더는 주로 STM32CubeIDE 프로젝트 파일, C/C++ 소스 코드(`.c`, `.cpp`, `.h`), Makefile 또는 기타 빌드 스크립트 등을 포함할 수 있습니다. 각 예제는 특정 주변 장치 제어 또는 기능 구현에 초점을 맞춥니다.

## 개발 환경 및 도구

*   **STM32CubeIDE:** STMicroelectronics에서 제공하는 통합 개발 환경 (IDE).
*   **STM32CubeMX:** 초기화 코드 생성 및 주변 장치 설정 도구.
*   **GCC ARM Embedded:** ARM Cortex-M 마이크로컨트롤러용 컴파일러.
*   **ST-Link/J-Link:** 디버거 및 프로그래머.

## 컴파일 및 플래싱 방법

대부분의 프로젝트는 STM32CubeIDE 내에서 빌드 및 디버깅이 가능합니다. Makefile이 제공되는 경우, 터미널에서 `make` 명령어를 사용하여 빌드할 수 있습니다.

```bash
# STM32CubeIDE 프로젝트 빌드 (IDE 내에서)
# 1. 프로젝트 열기
# 2. 'Project' -> 'Build Project'

# Makefile을 이용한 빌드 (터미널에서)
# 프로젝트 디렉토리로 이동
# make
```
