README : AWorldMagic
 Copyright (c) 2023-2026 Asicland

## 개요
![AWorldMagic 로고](src_qt/Res/asicland_logo.png)

AWorldMagic은 SoC를 블록 다이어그램으로 설계하는 그래픽 EDA 도구입니다. 기존 HDL을 재사용할 수 있는 IP로 패키징하고, 캔버스에서 IP를 배치·연결해 하드웨어 구조를 만들고, 같은 프로젝트에서 시뮬레이션과 합성까지 진행할 수 있습니다. 설계 정보는 국제 표준인 IEEE 1685-2014 IP-XACT 형식으로 저장합니다.

IP-XACT 라이브러리, 컴포넌트 편집기, 설계 캔버스는 핀란드 탐페레 대학교(Tampere University)의 오픈소스 프로젝트인 [Kactus2](https://github.com/kactus2/kactus2dev)를 바탕으로 만들었습니다.

AWorldMagic은 누구나 쓸 수 있도록 공공의 목적으로 배포합니다. 소스 코드는 GitHub에 모두 공개되어 있고, Windows용 실행 파일도 함께 제공하므로 내려받아 PC에서 바로 실행할 수 있습니다. 공공기관, 학교, 규모가 작은 설계팀도 부담 없이 SoC 설계 환경을 갖출 수 있게 하려는 것이 배포 취지입니다.

설치, 화면 구성, 설계 편집, 시뮬레이션, 합성, 소스 빌드 방법은 [사용자 매뉴얼](https://asicland.github.io/aworldmagic/)에 정리되어 있습니다.

### 어떻게 사용하나요
처음 쓰신다면 대개 아래 순서로 진행합니다.

1. Windows에서는 설치 파일로, Linux에서는 공개된 소스를 받아 직접 빌드/설치합니다.
2. [메인메뉴]/Proejct/New/Project에서 새 프로젝트를 만듭니다. 
3. 가지고 있는 HDL을 IP-XACT 컴포넌트로 가져오거나, 이미 만들어 둔 IP-XACT 컴포넌트를 불러옵니다. 불러온 IP는 Global Library나 Project Library에서 고칠 수 있습니다.
4. HW Design 캔버스에 아키텍처를 그리고 인스턴스끼리 연결합니다.
5. 편집하다가 IP-XACT 규칙에 맞지 않는 부분이 생기면 IP-XACT Validator가 바로 알려 줍니다. 알려 준 위치로 가서 그 자리에서 고치면 됩니다.
6. 설계가 끝나면 같은 프로젝트에서 시뮬레이션과 합성까지 이어서 진행합니다. 
    ** GitHub버젼에서는 Verilator를 이용한 시뮬레이션만 공식 지원합니다.
    ** Configuration을 이용해 다른 Simulator 연동 가능합니다.

### AWorldMagic으로 할 수 있는 일
IP 패키징과 재사용
 * 기존 HDL을 IP-XACT 컴포넌트로 가져오기
 * IP-XACT 컴포넌트를 만들고 General, File sets, Parameters, Views, Ports, Bus interfaces 편집하기
 * 다른 IP-XACT 파일을 재사용하고, 인스턴스 사이를 와이어와 버스로 연결하기
 * 공용 Global Library와 프로젝트별 Project Library 관리하기
 * Import / Export로 IP를 주고받아 다른 프로젝트에서 다시 쓰기

계층 구조를 가진 HW 설계
 * 캔버스에서 여러 단계로 이루어진 하드웨어 설계 작성하기
 * 컴포넌트 인스턴스, 버스 인터페이스, 연결 설정하기
 * Project Design 트리에서 설계 열기

프로젝트 작업 흐름
 * 템플릿(Vendor, CPU Type, Project Version)으로 프로젝트 만들기
 * Ver1 프로젝트 시뮬레이션: Verilog List, TestBench, Build, Regression, Break
 * Ver1 프로젝트 합성: Verilog List, SDC, Run, Break
 * 로그 창에서 Port Map, Abstraction Definition 검증 결과 확인하기
 * Designer Shell 명령(`project`, `settings`, `system` 등)으로 작업 자동화하기

### 다른 설계 도구와 다른 점
 * 아키텍처를 설계한 프로젝트에서 그대로 시뮬레이션과 합성까지 이어 갈 수 있습니다. FPGA 타깃도 같은 흐름에서 다룹니다. 도구를 바꿀 때마다 설정을 다시 맞추는 일이 줄어듭니다.
 * Export와 Import를 지원하므로 모든 작업을 AWorldMagic 안에서만 할 필요가 없습니다.
 * Windows와 Linux에서 모두 쓸 수 있습니다.
 * 검증·합성 기능은 외부 json파일을 이용한 Configuraiotn을 사용해, 이미 쓰고 계신 외부 검증·합성 도구와 연결할 수 있습니다.

### AWorldMagic으로 할 수 없는 일
 * 동작(behavioral) 로직 작성: IP-XACT는 구조와 패키징을 기술합니다. 모듈 내부 구현은 HDL로 작성합니다.
 * 시뮬레이션·합성 자체: AWorldMagic 안에 시뮬레이터나 합성기가 들어 있지 않습니다. Run과 Break는 외부 도구를 실행하고 멈추는 기능입니다.

연결할 수 있는 외부 도구는 다음과 같습니다.

| 구분 | 도구 |
| --- | --- |
| 시뮬레이션 | Synopsys VCS, Cadence irun, Verilator |
| 합성 | Synopsys syn |

Synopsys와 Cadence 도구는 라이선스 문제로 GitHub 배포판에서 지원하지 않습니다. GitHub 배포판에서 쓸 수 있는 시뮬레이터는 Verilator뿐입니다.

### 문서
* 사용자 매뉴얼: [https://asicland.github.io/aworldmagic/](https://asicland.github.io/aworldmagic/)

## Windows 설치
설치 방법은 사용자 매뉴얼의 [Install on Windows](https://asicland.github.io/aworldmagic/getting-started/install-app-windows.html)를 참고하세요.

## Linux 빌드
Ubuntu 26.04에서 소스를 빌드하는 방법은 사용자 매뉴얼의 [How to Build (Ubuntu 26.04)](https://asicland.github.io/aworldmagic/how-to-build-ubuntu-26/overview.html)를 참고하세요.

## 설정 파일

AWorldMagic은 사용자 설정을 INI 파일에 저장합니다. 조직 이름은 **Asicland**이고, 파일 위치는 `<ini 루트>/Asicland/<레이아웃 이름>.ini`입니다.

| 빌드 | 설정 파일 |
| --- | --- |
| Release, Windows | `C:/AWorldMagicGitHub/ini/Asicland/BaseLayOutWin.ini` |
| Release, Linux | `~/AWorldMagic/ini/Asicland/BaseLayOut.ini` |

Debug 빌드는 PC마다 데이터 루트와 레이아웃 이름이 다릅니다. Designer Shell에서 `system info`를 실행하면 `AwmDataRootPath_ini`, `OrganizationName`, `BaseLayOutName` 값이 나옵니다. 설정 파일은 `<AwmDataRootPath_ini>/Asicland/<BaseLayOutName>.ini`입니다.

설정은 GUI(테마, 라이브러리 위치 등)나 `settings` 명령으로 바꾸시길 권합니다. INI 파일을 직접 고치는 것은 익숙한 사용자에게만 권합니다.

실행 파일 옆에 있는 **upgrade.cfg**는 새 설정 항목이 추가될 때 기존 사용자 설정을 갱신하는 데 씁니다. 이 파일은 고치지 마세요. Linux에서는 실행 파일 옆에 이 파일이 없으면 `/usr/share/kactus2/upgrade.cfg`를 찾습니다.

## 레포 구성

| 경로 | 역할 |
| --- | --- |
| `src_mvvm/` | 앱 로직 (Model, View, ViewModel, 시뮬레이션, 합성) |
| `src_qt/` | IP-XACT 모델, KactusAPI, AWorldMagicAPI, Qt UI |
| `build/win11/` | Windows 솔루션 (`AWorldMagic.sln`, Visual Studio 2022) |
| `build/linux/` | Linux qmake 프로젝트 |
| `doc/www/user-manual/aworldmagic/` | 사용자 매뉴얼 원본 |

## 라이선스
이 소프트웨어는 [GNU General Public License 버전 2](LICENSE)(GPL-2.0)를 따릅니다.

`src_qt`에는 탐페레 대학교가 저작권을 가진 Kactus2 파생 코드가 들어 있으며, 이 코드도 GPL-2.0입니다. 원본은 [kactus2/kactus2dev](https://github.com/kactus2/kactus2dev)에서 볼 수 있습니다.

AWorldMagic은 The Qt Company가 저작권을 가진 Qt 6.9.3 오픈소스 라이브러리(LGPL)를 동적 링크합니다. Qt 모듈별 라이선스는 사용자 매뉴얼의 [License / Qt](https://asicland.github.io/aworldmagic/license/qt.html)에 정리되어 있습니다.

Designer Shell 명령 입력에는 Tcl을 사용합니다.
