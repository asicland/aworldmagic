README : AWorldMagic
 Copyright (c) 2023-2026 Asicland

<p align="center">
  <img src="src_qt/Res/asicland_logo.png" alt="AWorldMagic 로고" width="30%">
</p>

AWorldMagic을 찾아 주셔서 감사합니다.

## 1. AWorldMagic은 어떤 도구인가?

AWorldMagic은 SoC 설계를 도와주는 그래픽 EDA 도구입니다. IP를 다시 쓰기 좋은 형태로 묶어 두고, 하드웨어 구조를 편집하고, 설계/시뮬레이션/합성을 Project 내부에서 할 수 있습니다. 설계 정보는 국제 표준인 [IEEE 1685-2014](#참고) IP-XACT 형식으로 읽고 저장하며, IP-XACT Library와 Component Editor, BusDefinition Editor, Abstraction Editor, HW-Design GUI는 오픈소스 프로젝트인 [Kactus2](https://github.com/kactus2/kactus2dev)를 기반으로 만들었습니다.

AWorldMagic은 누구나 쓸 수 있도록 공공 목적으로 공개 배포합니다. 소스 코드는 GitHub에 공개되며, Windows용 설치 파일도 함께 제공하므로 내려받아 PC에서 바로 실행할 수 있습니다. 공공기관이나 학교, 규모가 작은 설계팀도 부담 없이 SoC 설계 환경을 갖출 수 있도록 하려는 것이 배포 취지입니다. 라이선스는 GNU General Public License 2.0(GPL-2.0)을 따릅니다.

참고로 AWorldMagic 안에 시뮬레이션이나 합성 도구가 들어 있는 것은 아닙니다. 이미 쓰고 계신 외부 도구를 연결해서 사용하는 방식입니다. 연결할 수 있는 도구는 다음과 같습니다.

| | Tool | 지원 정책 | GitHub 버전 구동 Script 제공 여부 |
| --- | --- | --- | --- |
| Simulation | [Verilator](https://verilator.org/guide/latest/index.html) | Free | O |
| Simulation | synopsys/vcs | Commercial | X |
| Simulation | cadence/irun | Commercial | X |
| Synthesis | OpenLoad | Free | Planned |
| Synthesis | synopsys/syn | Commercial | X |
| Synthesis | SDC | Commercial | X |
| FPGA | Vivado | Free | Planned |

다만 Synopsys와 Cadence 도구는 라이선스 문제로 GitHub 배포판에서는 지원하지 않습니다. GitHub 배포판에서 쓸 수 있는 시뮬레이터는 [Verilator](https://verilator.org/guide/latest/index.html)뿐입니다.

## 2. User Manual

설치, 화면 구성, 설계 편집, 시뮬레이션, 합성, 소스 빌드 방법은 사용자 매뉴얼에 정리되어 있습니다.

[https://asicland.github.io/aworldmagic](https://asicland.github.io/aworldmagic)

## 3. 사용법

처음 쓰신다면 대개 아래 순서로 진행하게 됩니다.

1. Windows에서는 설치 파일로, Linux에서는 런처로 설치합니다. 공개된 소스를 받아 직접 빌드해도 됩니다.
2. Template Project로 새 프로젝트를 만듭니다. Vendor, CPU 종류, 프로젝트 버전 같은 기본 설정이 미리 되어 있어서 바로 설계에 들어갈 수 있습니다. Quick Start에서는 **Custom**, **Ver1**로 만들어 봅니다.
3. 가지고 있는 HDL을 IP-XACT 컴포넌트로 가져오거나, 이미 만들어 둔 IP-XACT 컴포넌트를 불러옵니다. 불러온 IP는 Global Library나 Project Library에서 고칠 수 있습니다.
4. HW Design 캔버스에 아키텍처를 그리고 인스턴스끼리 연결합니다.
5. 편집하다가 IP-XACT 규칙에 맞지 않는 부분이 생기면 IP-XACT Validator가 바로 알려 줍니다. 알려 준 위치로 가서 그 자리에서 고치면 됩니다.
6. 설계가 끝나면 같은 프로젝트에서 시뮬레이션과 합성까지 이어서 진행합니다. 이때 검증·합성 플러그인이 외부 도구를 불러 실행합니다. IP를 Export해 두면 AWorldMagic이 없는 환경에서도 작업할 수 있고, 작업한 결과는 다시 Import해서 가져오면 됩니다.

## 4. 다른 설계도구와 차이점

- 아키텍처를 설계한 프로젝트에서 그대로 시뮬레이션과 합성까지 이어 갈 수 있습니다. FPGA 타깃도 같은 흐름 안에서 다룹니다. 도구를 바꿔 가며 설정을 다시 맞출 필요가 줄어듭니다.
- Export와 Import를 지원하므로, 꼭 AWorldMagic 안에서만 작업하지 않아도 됩니다.
- Windows와 Linux 어느 쪽에서나 쓸 수 있습니다.
- 검증·합성 기능은 플러그인 방식이라, 이미 쓰고 계신 여러 외부 검증·합성 도구와 연결할 수 있습니다.

## 5. 사용시 이점

| 구분 | 내용 |
| --- | --- |
| IP 재사용이 쉬워집니다 | IP를 Import / Export로 주고받을 수 있어서, 한 번 만든 IP를 다른 프로젝트에서도 쉽게 다시 씁니다. |
| 설계 흐름이 끊기지 않습니다 | 편집부터 시뮬레이션, 합성까지 한 도구 안에서 이어서 진행할 수 있습니다. |
| 설계를 빨리 시작할 수 있습니다 | Template Project에 기본 설정이 갖춰져 있어서, 환경을 꾸리는 데 드는 시간을 줄이고 곧바로 설계에 들어갑니다. |
| IP 오류를 바로 잡을 수 있습니다 | IP를 잘못 고치면 IP-XACT Validator가 곧바로 알려 주므로, 문제를 뒤로 미루지 않고 그 자리에서 고칠 수 있습니다. |
| 누구나 쉽게 써 볼 수 있습니다 | 소스가 GitHub에 공개되어 있고, Windows용 실행 파일을 받으면 PC에서 바로 실행해 볼 수 있습니다. |

## 참고

1. IP-XACT의 정식 표준 번호는 IEEE Std 1685-2014입니다. 이 설명서에서는 줄여서 IEEE 1685-2014라고 씁니다.
2. IP-XACT 라이브러리, 컴포넌트 편집기, 설계 캔버스는 핀란드 Tampere University에서 만든 [Kactus2](https://github.com/kactus2/kactus2dev)를 바탕으로 합니다.

## Windows 설치

설치 방법은 사용자 매뉴얼의 [Install on Windows](https://asicland.github.io/aworldmagic/getting-started/install-app-windows.html)를 참고하세요.

## Linux 빌드

Ubuntu 26.04에서 소스를 빌드하는 방법은 사용자 매뉴얼의 [How to Build (Ubuntu 26.04)](https://asicland.github.io/aworldmagic/how-to-build-ubuntu-26/overview.html)를 참고하세요.

## License

This software is licensed under the [GNU General Public License version 2](LICENSE) (GPL-2.0).

`src_qt` contains Kactus2-derived code copyrighted by Tampere University, also under GPL-2.0. The upstream project is [kactus2/kactus2dev](https://github.com/kactus2/kactus2dev).

AWorldMagic dynamically links the Qt 6.9.3 open-source libraries (LGPL), copyrighted by The Qt Company. Per-module Qt licenses are listed in the user manual under [License / Qt](https://asicland.github.io/aworldmagic/license/qt.html).

Designer Shell command input uses Tcl.
