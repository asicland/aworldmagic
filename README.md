README : AWorldMagic
 Copyright (c) 2023-2026 Asicland

## 개요
![AWorldMagic 로고](src_qt/Res/asicland_logo.png)

AWorldMagic은 SoC 설계를 위한 그래픽 EDA 도구입니다. IP를 재사용할 수 있게 패키징하고, 하드웨어 디자인을 편집하고, Verilog 프로젝트 작업 흐름을 한곳에서 진행합니다. IEEE 1685-2014 "IP-XACT" 표준 파일을 읽고 씁니다.

IP-XACT 라이브러리, 컴포넌트 편집기, 디자인 캔버스는 탐페레 대학교(Tampere University)의 [Kactus2](https://github.com/kactus2/kactus2dev)를 바탕으로 만들었습니다.

설치, 메인 화면, 디자인 편집, 시뮬레이션, 합성, 소스 빌드 방법은 레포 안의 사용자 매뉴얼에 정리되어 있습니다: [doc/www/user-manual/aworldmagic/](doc/www/user-manual/aworldmagic/index.html)

### AWorldMagic으로 할 수 있는 일
IP 패키징과 재사용
 * 기존 HDL을 IP-XACT 컴포넌트로 가져오기
 * IP-XACT 컴포넌트를 만들고 General, File sets, Parameters, Views, Ports, Bus interfaces 편집
 * 다른 IP-XACT 파일을 재사용하고, 인스턴스 사이를 와이어와 버스로 연결
 * 공용 Global Library와 프로젝트별 라이브러리 관리

계층 구조를 가진 HW 디자인
 * 캔버스에서 여러 단계의 하드웨어 디자인 작성
 * 컴포넌트 인스턴스, 버스 인터페이스, 연결 설정
 * Project Design 트리에서 디자인 열기

프로젝트 작업 흐름
 * 템플릿(Vendor, CPU Type, Project Version)으로 프로젝트 생성
 * Ver1 프로젝트의 시뮬레이션: Verilog List, TestBench, Build, Regression, Break
 * Ver1 프로젝트의 합성: Verilog List, SDC, Run, Break
 * 로그에서 Port Map, Abstraction Definition 검증 결과 확인
 * Designer Shell 명령(`project`, `settings`, `system` 등)으로 작업 자동화

### AWorldMagic으로 할 수 없는 일
 * 동작(behavioral) 로직 작성: IP-XACT는 구조와 패키징을 기술합니다. 모듈 구현은 HDL에서 합니다.
 * 시뮬레이터·합성기 역할: Run과 Break는 외부 도구를 실행하고 멈추는 기능입니다. AWorldMagic은 프로젝트 프런트엔드입니다.

### 문서
한글·영문 HTML 매뉴얼은 `doc/www/` 아래에 있습니다. 로컬에서 보려면 다음과 같이 띄웁니다.

```powershell
cd doc/www
py -3 -m http.server 8000
```

* 사용자 매뉴얼 (한글): `http://127.0.0.1:8000/user-manual/aworldmagic/index.html`
* 사용자 매뉴얼 (영문): `http://127.0.0.1:8000/user-manual/aworldmagic/index.en.html`
* 개발자 매뉴얼: `doc/www/develop-manual/aworldmagic/`

## Windows 설치
[asicland-aworldmagic-github-setup.zip](doc/www/user-manual/aworldmagic/data/asicland-aworldmagic-github-setup.zip)을 받아 압축을 풀고 **asicland-aworldmagic-github-setup.exe**를 실행합니다. .NET Desktop Runtime 8 (x64)이 없으면 설치 프로그램이 먼저 설치를 안내합니다. 설치가 끝나면 **AWorldMagic Launcher**가 App, AMagic Core, Global Library, Project 패키지를 받은 뒤 AWorldMagic을 실행합니다.

SmartScreen 경고와 Launcher 사용법까지 포함한 단계별 설명은 사용자 매뉴얼의 [Install App (Windows)](doc/www/user-manual/aworldmagic/getting-started/install-app-windows.html)를 참고하세요.

소스에서 빌드하려면 Visual Studio 2022에서 [build/win11/AWorldMagic.sln](build/win11/AWorldMagic.sln)을 엽니다 (toolset v143, C++20). Qt는 **6.9.3**을 사용합니다.

## Linux 설치
공용 설계 서버에서는 런처를 실행하면 됩니다. 런처가 로컬과 원격 패키지 버전을 비교해 필요하면 업데이트한 뒤 GUI를 엽니다.

```
/soc_home/soc_data2/AWorldMagic/awmlaunch
```

자세한 내용은 [Install App (Linux)](doc/www/user-manual/aworldmagic/getting-started/install-app-linux.html)를 참고하세요.

소스에서 빌드하려면 Qt **6.9.3**을 설치한 뒤 `build/linux/` 아래 qmake 트리를 사용합니다. 플랫폼별 트리는 `centos7`, `rocky8`, `ubuntu22`입니다. Ubuntu 26.04 전용 트리는 따로 없으므로 `ubuntu22`를 그대로 씁니다. Ubuntu 26.04와 Rocky 8 빌드 순서는 사용자 매뉴얼의 **빌드** 항목에 있습니다.

Ubuntu 릴리스 빌드 예:

```
cd build/linux/ubuntu22/release
./qmake AWorldMagic.pro
make -j$(nproc)
```

## 설정 파일

AWorldMagic은 사용자 설정을 INI 파일에 저장합니다. 조직 이름은 **Asicland**이고, 파일 위치는 `<ini 루트>/Asicland/<레이아웃 이름>.ini`입니다.

| 빌드 | 설정 파일 |
| --- | --- |
| Release, Windows | `C:/AWorldMagicGitHub/ini/Asicland/BaseLayOutWin.ini` |
| Release, Linux | `~/AWorldMagic/ini/Asicland/BaseLayOut.ini` |

Debug 빌드는 PC마다 데이터 루트와 레이아웃 이름이 다릅니다. Designer Shell에서 `system info`를 실행하면 `AwmDataRootPath_ini`, `OrganizationName`, `BaseLayOutName`이 출력되며, 설정 파일은 `<AwmDataRootPath_ini>/Asicland/<BaseLayOutName>.ini`입니다.

설정은 GUI(테마, 라이브러리 위치 등)나 `settings` 명령으로 바꾸는 것을 권장합니다. INI 파일을 직접 고치는 것은 숙련된 사용자에게만 권합니다.

실행 파일 옆의 **upgrade.cfg**는 새 설정 항목이 추가될 때 기존 사용자 설정을 갱신하는 데 쓰입니다. 이 파일은 수정하지 마세요. Linux에서는 실행 파일 옆에 없으면 `/usr/share/kactus2/upgrade.cfg`도 찾아봅니다.

## 레포 구성

| 경로 | 역할 |
| --- | --- |
| `src_mvvm/` | 앱 로직 (Model, View, ViewModel, 시뮬레이션, 합성) |
| `src_qt/` | IP-XACT 모델, KactusAPI, AWorldMagicAPI, Qt UI |
| `build/win11/` | Windows 솔루션 (`AWorldMagic.sln`, Visual Studio 2022) |
| `build/linux/` | Linux qmake 프로젝트 |
| `doc/www/user-manual/aworldmagic/` | 사용자 매뉴얼 |
| `doc/www/develop-manual/aworldmagic/` | 개발자 매뉴얼 |

## 라이선스
이 소프트웨어는 [GNU General Public License 버전 2](LICENSE)를 따릅니다.

`src_qt`에는 탐페레 대학교가 저작권을 가진 Kactus2 파생 코드가 들어 있으며, 이 코드 역시 GPL-2.0입니다. 원본은 [kactus2/kactus2dev](https://github.com/kactus2/kactus2dev)에서 볼 수 있습니다.

AWorldMagic은 The Qt Company가 저작권을 가진 Qt 6.9.3 오픈소스 라이브러리(LGPL)를 동적 링크합니다. Qt 모듈별 라이선스는 사용자 매뉴얼의 [License / Qt](doc/www/user-manual/aworldmagic/license/qt.html)에 정리되어 있습니다.

Designer Shell의 명령 입력에는 Tcl을 사용합니다.
