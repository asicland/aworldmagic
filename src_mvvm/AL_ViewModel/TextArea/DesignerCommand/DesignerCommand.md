# Designer Shell 명령 레퍼런스

AWorldMagic **Designer Shell**은 Tcl/Tk 기반 텍스트 명령 셸이다. 명령 구현은 [`SubClass/`](SubClass/) 아래에 두고, [`Manager.cpp`](Manager.cpp)에서 Tcl 인터프리터에 등록한다.

---

## 0. 개요 (Overview)

### 0.1 Shell 사용 규칙

| 항목 | 설명 |
|------|------|
| 명령 접두 `#` | Designer Shell 입력에서 `#`로 시작하면 접두를 제거한 뒤 실행 |
| 대소문자 | **첫 단어(명령 이름)만 소문자로 정규화** |
| 데이터 인자 | **`-key=value`** (양끝 `"` 선택). 서브커맨드 **동사**는 위치 인자. SSOT: [`ArgParse`](ArgParse.h) |
| 도움말 | `help {명령} [하위...]` / `? {명령} [하위...]`. `help` 자신은 주제로 다루지 않는다. 본문은 Linux 스타일 `Usage:` / `Options:` / `Examples:` (배너 `[ INFO ] \| Help \|` 없음) |
| 내장 Tcl | `help`와 `?`는 `SubClass/Help/HelpCommand`. `puts`는 Manager에서 별도 등록 |

### 0.2 등록 상태 범례

| 표기 | 의미 |
|------|------|
| **[활성]** | Release/Debug 모두 `Manager::InitCommand`에 등록 |
| **[DEBUG 전용]** | `#ifdef _DEBUG` 블록에서만 등록 |
| **[미등록]** | SubClass에 구현만 있고 Manager 등록 주석 처리 |

### 0.3 Top-level 명령 요약

#### [활성] Top-level

| 명령 | 한 줄 설명 |
|------|------------|
| `library` | 글로벌 라이브러리 관리 |
| `project` | 프로젝트 열기·생성·내보내기 등 |
| `system` | 사용자 ID, OS 정보 |
| `ipxact` | IP-XACT 파일 목록, 현재 design 탭 조작 |
| `componenteditor` | Component Editor 탭 조작 (bus interface port map 등) |
| `texteditor` | 텍스트 에디터 제어 |
| `hdl` | HDL/Verilog 유틸 (import 등) |
| `client` | 원격 서버 파일·명령 클라이언트 |
| `debugtcl` | 메뉴 enable/disable 등 디버그 |

#### [DEBUG 전용] Top-level

| 명령 | 한 줄 설명 |
|------|------------|
| `syn` | 합성(Synthesis) 테스트 |
| `design_to_ipxact` | Design→IP-XACT ROA 워크플로 |

#### [미등록] Top-level

| 명령 | 한 줄 설명 |
|------|------------|
| `open` | 탭 열기 (WIP) |
| `close` | 탭 닫기 (WIP) |
| `save` | 포커스 탭 저장 (stub) |
| `saveall` | 전체 탭 저장 |
| `reload` | 글로벌/프로젝트 수동 리로드 |
| `addtop` | 설계 schematic에 Top I/O 추가 |
| `autotop` | Top I/O 자동 추가 (stub) |
| `connect` | IP 간 / IP–Top I/O 연결 (stub) |
| `putlib` | schematic에 컴포넌트 배치 (WIP) |
| `run` | Tcl/시뮬/합성/FPGA 실행 |
| `testpy` | Python 테스트 (stub) |

### 0.4 전체 명령 트리

```
help / ? / puts                          [Manager 내장]

library list                             [활성]
library create io|ip -vendor=... -library=... -name=... -version=...  [활성, stub]
library remove io|ip -vendor=... -library=... -name=... -version=...  [활성, stub]

project list [-filter=wildcard]          [활성]
project open                             [활성]
project close                            [활성]
project import                           [활성]
project export                           [활성]
project create                           [활성]
project create -prjname=... -cputype=... [활성, Validation::Create]
project design new -vendor=... -library=... -name=... -version=...  [활성]
project remove                           [활성]
project remove io|ip|design -vendor=... -library=... -name=... -version=...  [활성, stub]
project remove project -prjname=...|-name=...  [활성, stub]
project get io|ip -vendor=... -library=... -name=... -version=...  [활성, stub]

system userid                            [활성]
system info                              [활성]

ipxact flist                             [활성]
curdesign vlnv                    [활성]
curdesign adhoc_connection ...    [활성]  (show/delete/route: -key=value)
curdesign bus_connection show all [활성, 미구현]
curdesign topio -bus_name=BUS [-action=show|get|set]  [활성]

texteditor goto -line=N                  [활성]
hdl verilog import -file=... [-module=...]  [활성]

componenteditor cur businterface portmap show -logicalport=...  [활성]

client flist                             [활성]
client dntest                            [DEBUG 전용]
client cmd                               [DEBUG 전용]

syn test [-n=N]                          [DEBUG 전용]

design_to_ipxact test [-n=N]             [DEBUG 전용]
design_to_ipxact roa loadxml             [DEBUG 전용]
design_to_ipxact roa flist sim create    [DEBUG 전용]
design_to_ipxact roa flist syn create    [DEBUG 전용]
design_to_ipxact roa flist syn_soc create[DEBUG 전용]
design_to_ipxact roa flist sim verify    [DEBUG 전용]
design_to_ipxact roa flist syn verify    [DEBUG 전용]
design_to_ipxact roa genv -tier=... -component=...  [DEBUG 전용]

debugtcl                                 [활성]
debugtcl menu enable|disable|check|uncheck -id=menuId

run tcl -file=...                        [미등록]
run sim|synth|fpga -vendor=... -library=... -name=... -version=...  [미등록]

open / close / save / saveall / reload   [미등록]
addtop -design_*=... -io_*=... -mode=... -displayname=...  [미등록]
autotop -vendor=... -library=... -name=... -version=...  [미등록]
connect -vendor=... -type=ipip|ipio ...  [미등록]
putlib [-design_*=...] [-vendor=...]     [미등록]
testpy                                   [미등록]
```

---

## 1. Library

라우터: [`SubClass/Library/Library.cpp`](SubClass/Library/Library.cpp)  
등록: **[활성]**

### 1.1 `library list`

| 항목 | 내용 |
|------|------|
| **구문** | `library list` |
| **설명** | 글로벌 라이브러리 목록 표시 |
| **인자** | 없음 |
| **동작** | 현재 **stub** — `[ SYSTEM ] \| Library - List \| Done.` 만 반환 |
| **소스** | [`LibraryList.cpp`](SubClass/Library/LibraryList.cpp) |

### 1.2 `library create`

| 항목 | 내용 |
|------|------|
| **구문** | `library create io -vendor=... -library=... -name=... -version=...` |
| | `library create ip -vendor=... -library=... -name=... -version=...` |
| **설명** | 글로벌 라이브러리에 I/O 또는 IP 파일 생성 |
| **인자** | 동사 `io`/`ip` + VLNV dash 키 |
| **동작** | **stub** — `Done (I/O)` / `Done (IP)` 메시지만 반환 |
| **소스** | [`LibraryCreate.cpp`](SubClass/Library/LibraryCreate.cpp) |

### 1.3 `library remove`

| 항목 | 내용 |
|------|------|
| **구문** | `library remove io -vendor=... -library=... -name=... -version=...` |
| | `library remove ip -vendor=... -library=... -name=... -version=...` |
| **설명** | 글로벌 라이브러리에서 파일 제거 |
| **동작** | **stub** |
| **소스** | [`LibraryRemove.cpp`](SubClass/Library/LibraryRemove.cpp) |

---

## 2. Project

라우터: [`SubClass/Project/Project.cpp`](SubClass/Project/Project.cpp)  
등록: **[활성]**

### 2.1 `project list`

| 항목 | 내용 |
|------|------|
| **구문** | `project list` |
| | `project list -filter={와일드카드패턴}` |
| **설명** | 사용 가능한 IP-XACT design 프로젝트 목록 출력 |
| **동작** | `ProjectListModel`에서 이름·생성 시각 나열. `-filter=`가 있으면 와일드카드(대소문자 무시) 필터 |
| **출력 예** | `N project(s):` + `- {이름} ({생성시각})` |
| **소스** | [`ProjectList.cpp`](SubClass/Project/ProjectList.cpp) |

### 2.2 `project open`

| 항목 | 내용 |
|------|------|
| **구문** | `project open` |
| **설명** | 프로젝트 열기 대화상자 표시 |
| **동작** | `AwmSignal2::signalWindowDialogProjectOpen` emit |
| **소스** | [`ProjectOpen.cpp`](SubClass/Project/ProjectOpen.cpp) |

### 2.3 `project close`

| 항목 | 내용 |
|------|------|
| **구문** | `project close` |
| **설명** | 현재 열린 프로젝트 닫기 (디스크 파일은 삭제하지 않음) |
| **동작** | `signalWindowDialogProjectClose` emit |
| **소스** | [`ProjectClose.cpp`](SubClass/Project/ProjectClose.cpp) |

### 2.4 `project import`

| 항목 | 내용 |
|------|------|
| **구문** | `project import` |
| **설명** | 프로젝트 가져오기 대화상자 |
| **동작** | `signalWindowDialogProjectImport` emit |
| **소스** | [`ProjectImport.cpp`](SubClass/Project/ProjectImport.cpp) |

### 2.5 `project export`

| 항목 | 내용 |
|------|------|
| **구문** | `project export` |
| **설명** | 현재 프로젝트 내보내기 대화상자 |
| **동작** | `signalWindowDialogProjectExport` emit |
| **소스** | [`ProjectExport.cpp`](SubClass/Project/ProjectExport.cpp) |

### 2.6 `project create`

| 항목 | 내용 |
|------|------|
| **구문** | `project create` — 새 프로젝트 대화상자 |
| | `project create -prjname=... -vendor=... -version=... -cputype=... [-soc=...] [-parent=...] [-prjver=0\|1]` |
| **설명** | New Project와 동일 규칙 (`AL_Comm::Validation::Project::Create`) |
| **동작** | 인자 없으면 Dialog. `-key=value`면 Validate 후 `signalProjectCreateRun` (Busy 포함). `-vendor="x"`와 `-vendor=x` 동일 |
| **소스** | [`ProjectCreate.cpp`](SubClass/Project/ProjectCreate.cpp) |

### 2.7 `project design new`

| 항목 | 내용 |
|------|------|
| **구문** | `project design new -vendor=... -library=... -name=... -version=...` |
| **설명** | 현재 프로젝트에 새 **design** IP-XACT 파일 생성 |
| **전제** | 프로젝트 열림, `ProjectDesignHandler` 사용 가능 |
| **동작** | VLNV 중복 검사 → HW design, IO/Components 컬럼 포함 → `writeModelToFile` 저장 |
| **실패** | VLNV 비어 있음, 이미 존재, 프로젝트 경로 비어 있음, 저장 실패 |
| **소스** | [`ProjectDesignNew.cpp`](SubClass/Project/ProjectDesignNew.cpp) |

### 2.8 `project remove`

| 항목 | 내용 |
|------|------|
| **구문** | `project remove` — 제거 대화상자 |
| | `project remove io\|ip\|design -vendor=... -library=... -name=... -version=...` |
| | `project remove project -prjname=...` (alias `-name=`) |
| **설명** | 프로젝트/파일 제거 (디스크에서 영구 삭제 가능) |
| **동작** | 인자 없으면 `signalWindowDialogProjectRemove`. 나머지 **stub** |
| **소스** | [`ProjectRemove.cpp`](SubClass/Project/ProjectRemove.cpp) |

### 2.9 `project get`

| 항목 | 내용 |
|------|------|
| **구문** | `project get io -vendor=... -library=... -name=... -version=...` |
| | `project get ip -vendor=... -library=... -name=... -version=...` |
| **설명** | 글로벌 라이브러리 파일을 프로젝트 라이브러리로 가져오기 |
| **동작** | **stub** |
| **소스** | [`ProjectGet.cpp`](SubClass/Project/ProjectGet.cpp) |

---

## 3. System

라우터: [`SubClass/System/System.cpp`](SubClass/System/System.cpp)  
등록: **[활성]**

### 3.1 `system userid`

| 항목 | 내용 |
|------|------|
| **구문** | `system userid` |
| **설명** | 현재 사용자 ID 반환 |
| **동작** | `AwmConst::GetUserID()` 문자열을 결과로 반환 |
| **참고** | 구현에 `signalLogApp` 테스트 emit 1000회 루프 포함 (디버그용) |
| **소스** | [`SystemUserID.cpp`](SubClass/System/SystemUserID.cpp) |

### 3.2 `system info`

| 항목 | 내용 |
|------|------|
| **구문** | `system info` |
| **설명** | 런타임 환경 정보 조회 |
| **동작** | `AwmConst`의 layout, paths, user, platform, debug 여부를 정렬된 형식으로 반환 |
| **소스** | [`SystemInfo.cpp`](SubClass/System/SystemInfo.cpp) |

---

## 4. IPXAct

라우터: [`SubClass/IPXAct/IPXAct.cpp`](SubClass/IPXAct/IPXAct.cpp)  
등록: **[활성]**

### 4.1 `ipxact flist`

| 항목 | 내용 |
|------|------|
| **구문** | `ipxact flist` |
| **설명** | 현재 프로젝트 system component 기준 **Verilog 파일 경로 목록** 출력 |
| **전제** | `ProjectDesignHandler`, `ProjectLibraryHandler`, system component 존재 |
| **동작** | `GetAllVerilogPathFileList(isRemote=true)` — 한 줄에 한 경로 |
| **소스** | [`IPXActFList.cpp`](SubClass/IPXAct/IPXActFList.cpp) |

### 4.2 `curdesign`

라우터: [`Base_designcmd_curdesign.cpp`](SubClass/CurDesign/Base_designcmd_curdesign.cpp)

**전제 조건 (공통)**

- DesignTab에 **포커스된 탭** 필요
- 지원: **DesignWidget**(설계 다이어그램) 또는 design configuration이 있는 **ComponentEditor**
- 미지원: ComponentEditorEx, 일반 텍스트 에디터 등

#### 4.2.1 `curdesign vlnv`

| 항목 | 내용 |
|------|------|
| **구문** | `curdesign vlnv` |
| **설명** | 포커스 탭의 design VLNV·component VLNV 출력 |
| **출력** | `design: ...`, `component: ...` (display string) |

#### 4.2.2 `curdesign adhoc_connection`

소스: [`AdHocConnection_designcmd_curdesign.cpp`](SubClass/CurDesign/AdHocConnection_designcmd_curdesign.cpp)

포커스 design 탭에서 IP-XACT `adHocConnection` 조회·삭제·route(offPage) 설정.

**인자 형식**

- 데이터는 `-key=value` (ArgParse). 동사 `show` / `delete` / `route` / `offpage`는 위치 인자
- 타깃 값: `compInst`만, 또는 `compInst/port` (슬래시는 **첫 `/`만** 구분자). `-t0=` / `-t1=` (alias `-target0=` / `-target1=`)
- bus suffix: component에 **bus interface 이름**이 있으면 physical port보다 **bus 우선**
- 플래그 `-all=` / `-recurse=`: 값이 비어 있거나 `true`/`1`이면 활성, `false`/`0`이면 비활성

##### show

| 구문 | 설명 |
|------|------|
| `... adhoc_connection show -all=` | design의 모든 ad hoc connection |
| `... show -t0=<compInst>` | 해당 instance를 internal port reference에 포함하는 connection |
| `... show -t0=<compInst0> -t1=<compInst1>` | 두 instance 모두 포함 (이름은 달라야 함) |
| `... show -t0=<compInst>/<suffix>` | physical port 또는 bus (bus면 portMap physical port 전개) |
| `... show -t0=<compInst0>/<port0> -t1=<compInst1>/<port1>` | 두 port reference 모두 포함 (bus suffix **미지원**) |

**출력 형식:** `[connRef], compInst/port, ...` (external/internal 구분은 `show -all=`과 동일)

**예시**

```text
curdesign adhoc_connection show -all=
curdesign adhoc_connection show -t0=u_CORTEXM3INTEGRATION_cm3/HADDRD
curdesign adhoc_connection show -t0=u_CORTEXM3INTEGRATION_cm3 -t1=u_bus
curdesign adhoc_connection show -target0=u_CORTEXM3INTEGRATION_cm3/AHBLite
```

##### delete

| 구문 | 설명 |
|------|------|
| `... delete -t0=<compInst>/<port>` | 해당 port 참조 connection 전부 삭제 후 design 저장 |
| `... delete -t0=<compInst>/<bus>` | bus portMap physical port 관련 connection 삭제 + 해당 port `adHocVisible` true→false (component 저장) + design 저장 |
| `... delete -t0=<compInst0>/<port0> -t1=<compInst1>/<port1>` | 두 port 모두 참조하는 connection 삭제 (bus suffix **미지원**) |

**delete (physical port):** component `adHocVisible`은 변경하지 않음.

**delete (bus):** portMap에 나열된 physical port 전체에 대해 `adHocVisible` 강제 false, `ProjectLibraryHandler`로 component 저장.

##### route offpage

| 구문 | 설명 |
|------|------|
| `... route offpage -offpage=true\|false -conn=<connectionName>` | connRef 하나에 `kactus2:route` / `kactus2:offPage` 설정 |
| `... route offpage -offpage=true\|false -all=` | design 내 모든 ad hoc connection |
| `... route offpage -offpage=true\|false -all= -recurse=` | `-all=` + hierarchy child design (design view 있는 component) |

**주의:** `-offpage=true|false` 필수. `-conn=`과 `-all=`은 택일. `-recurse=`는 `-all=`과만 사용.

##### adhoc_connection 오류 (요약)

| 상황 | 메시지 유형 |
|------|-------------|
| instance 없음 | Instance error |
| 두 instance 동일 | Argument error |
| 형식 혼합 (instance vs compInst/port) | Argument error |
| delete 두 인자에 bus suffix | Argument error |
| bus 삭제 후 component 저장 실패 | Save error |

#### 4.2.3 `curdesign bus_connection`

| 항목 | 내용 |
|------|------|
| **구문** | `curdesign bus_connection show all` |
| **설명** | bus connection 목록 |
| **동작** | **미구현 stub** — `(command received; not implemented yet)` |
| **소스** | [`BusConnection_designcmd_curdesign.cpp`](SubClass/CurDesign/BusConnection_designcmd_curdesign.cpp) |

#### 4.2.4 `curdesign topio`

| 항목 | 내용 |
|------|------|
| **구문** | `curdesign topio -bus_name=BUS [-action=show\|get\|set]` |
| **설명** | 포커스 Design을 소유한 컴포넌트의 bus interface PortMap |
| **show** | logical / physical / tie-off 한 줄씩. 없으면 `port maps (0)` |
| **get/set** | `ALOGD`만. 설계는 바꾸지 않음 |
| **소스** | [`TopIo_designcmd_curdesign.cpp`](SubClass/CurDesign/TopIo_designcmd_curdesign.cpp) |

---

## 5. ComponentEditor

라우터: [`SubClass/ComponentEditor/ComponentEditor.cpp`](SubClass/ComponentEditor/ComponentEditor.cpp)  
등록: **[활성]**

### 5.1 `componenteditor cur businterface portmap show`

라우터: [`ComponentEditor_portmap_show.cpp`](SubClass/ComponentEditor/BusInterface/PortMaps/ComponentEditor_portmap_show.cpp)

**전제 조건**

- DesignTab에 **포커스된 탭**이 `ComponentEditorByProject` 또는 `ComponentEditorEx`
- 네비게이션 트리에서 **단일 bus interface** 항목 선택
- Bus interface 에디터에서 **"Port maps"** 탭 활성 (General 탭이면 ERROR)

| 항목 | 내용 |
|------|------|
| **구문** | `componenteditor cur businterface portmap show -logicalport={logicalPort}` |
| **설명** | Port maps 탭 **현재 abstraction** 기준으로 logical port의 physical/tie-off 매핑 출력 |
| **인자** | `-logicalport=` — 대소문자 구분 exact match |
| **데이터** | live `PortMapInterface` (UI abstraction 콤보와 동일 상태) |
| **출력** | `component`, `bus interface`, `abstraction` 헤더 + `physical:` / `tieoff:` / `(unmapped)` |
| **빈 결과** | `TCL_OK` + `(no port map for logical "...")` |

**도움말**

- `help componenteditor`
- `help componenteditor cur`
- `help componenteditor cur businterface portmap`

---

## 6. TextEditor

라우터: [`SubClass/TextEditor/TextEditor.cpp`](SubClass/TextEditor/TextEditor.cpp)  
등록: **[활성]**

### 6.1 `texteditor goto`

| 항목 | 내용 |
|------|------|
| **구문** | `texteditor goto -line={LineNumber}` |
| **설명** | 현재 포커스 텍스트 에디터에서 지정 **줄 번호**로 이동 |
| **인자** | `-line=` 양의 정수 |
| **동작** | `AwmSignal2::signalWindowTextEditorGotoLine(lineNum)` emit |
| **소스** | [`TextEditorGoto.cpp`](SubClass/TextEditor/TextEditorGoto.cpp) |

---

## 6b. HDL

라우터: [`SubClass/HDL/HDL.cpp`](SubClass/HDL/HDL.cpp)  
등록: **[활성]**

### 6b.1 `hdl verilog import`

| 항목 | 내용 |
|------|------|
| **구문** | `hdl verilog import -file=<absolutePath> [-module=<moduleName>]` |
| **설명** | Verilog 파일을 import하고 wire port 테이블 출력 (Component Wizard와 동일 파이프라인) |
| **인자** | `-file=` 필수(절대 경로). `-module=` 생략 시 파일 첫 모듈 |
| **소스** | [`VerilogImport.cpp`](SubClass/HDL/Verilog/VerilogImport.cpp) |

---

## 7. Client

라우터: [`SubClass/Client/Base_cli.cpp`](SubClass/Client/Base_cli.cpp)  
등록: **[활성]** (하위 일부 DEBUG 전용)

**알려진 이슈:** `Base_cli` 및 하위 Help 문자열이 `ipxact flist`로 잘못 복사되어 있음. 아래는 **실제 Execute 동작** 기준.

### 6.1 `client flist`

| 항목 | 내용 |
|------|------|
| **구문** | `client flist` |
| **설명** | `ipxact flist`와 동일 — system component Verilog 경로 목록 |
| **핸들러** | [`FileUpload.cpp`](SubClass/Client/FileUpload.cpp) (이름과 무관하게 flist 로직) |

### 6.2 `client dntest` [DEBUG 전용]

| 항목 | 내용 |
|------|------|
| **구문** | `client dntest` |
| **설명** | 원격 파일 다운로드 Behavior 테스트 |
| **동작** | `QtConcurrent`로 `FileDownload` Behavior 비동기 실행, 완료 시 Work 로그 |
| **소스** | [`FileDownloadTest.cpp`](SubClass/Client/FileDownloadTest.cpp) |

### 6.3 `client cmd` [DEBUG 전용]

| 항목 | 내용 |
|------|------|
| **구문** | `client cmd` |
| **설명** | 원격 서버에 shell 명령 전송 테스트 (`ls /home`) |
| **동작** | `SendCommand` Behavior `RunAsync` |
| **소스** | [`SendCommand.cpp`](SubClass/Client/SendCommand.cpp) |

---

## 8. Synthesis [DEBUG 전용]

라우터: [`SubClass/Synthesis/Base_syn.cpp`](SubClass/Synthesis/Base_syn.cpp) (`#ifdef _DEBUG` 전체)

### 7.1 `syn test`

| 항목 | 내용 |
|------|------|
| **구문** | `syn test` |
| | `syn test -n={N}` |
| **설명** | 원격 합성(dc_shell-xg-t) 및 파일 업로드 테스트 |
| **N 값** | `1`~`4`: 각각 다른 Tcl 업로드·dc_shell 시나리오; `4`: Windows AllocConsole; 기본: dc_shell `-help` |
| **동작** | `QtConcurrent::run`으로 비동기 실행, 즉시 `Synthesis Test` 반환 |
| **소스** | [`TestSynthesis.cpp`](SubClass/Synthesis/TestSynthesis.cpp) |

---

## 9. DesignToIPXact [DEBUG 전용]

라우터: [`SubClass/DesignToIPXact/Base_designToipxact.cpp`](SubClass/DesignToIPXact/Base_designToipxact.cpp)

**공통:** `roa` 서브커맨드는 ProjectName `roa`를 암시. `design_to_ipxact loadxml` 등 **roa 없는 구형 형식은 미지원**.

### 8.1 `design_to_ipxact test`

| 항목 | 내용 |
|------|------|
| **구문** | `design_to_ipxact test` |
| | `design_to_ipxact test -n={N}` |

| N | 설명 |
|---|------|
| `1` | Verdi hierarchy 텍스트 파싱 테스트 |
| `2` | sim_list.f RTL 파일 확장 테스트 |
| `3` | Verdi 모듈 ↔ RTL 파일 VerilogParser 매칭 |
| `4` | (내부 테스트) |
| `5` | `GenerateTemplateProject_ROA` 실행 (loadxml과 동일 계열) |

소스: [`TestDesignToIPXact.cpp`](SubClass/DesignToIPXact/TestDesignToIPXact.cpp)

### 8.2 `design_to_ipxact roa loadxml`

| 항목 | 내용 |
|------|------|
| **구문** | `design_to_ipxact roa loadxml` |
| **설명** | VerilogParser 생성 XML을 현재 프로젝트에 로드 |
| **동작** | `GenerateTemplateProject_ROA` 동기 실행(Wait cursor) → hierarchy Design 있는 모든 COMPONENT에 Verilog 생성 |
| **소스** | [`ROA/LoadXml_roa.cpp`](SubClass/DesignToIPXact/ROA/LoadXml_roa.cpp) |

### 8.3 `design_to_ipxact roa flist`

소스: [`ROA/VerilogFileList_roa.cpp`](SubClass/DesignToIPXact/ROA/VerilogFileList_roa.cpp)

| 구문 | 설명 |
|------|------|
| `... flist sim create` | simulation `system_rtl.f` 작성 (`-v`, `+incdir+`, 기타 경로 순) |
| `... flist syn create` | Chip tier `SynthesisGenerateVerilogList` → `synthesis/analyze/system_rtl.f` 및 `.txt` |
| `... flist syn_soc create` | `ROA_TOP/flist/syn_list.f` 확장 → `system_rtl_soc.f` |
| `... flist sim verify` | sim list vs `soc_rtl.f` 비교 → `{system_rtl.f}.verify-err.txt` |
| `... flist syn verify` | syn create 재생성 후 vs `system_rtl_soc.f` → `system_rtl.f.verify-err.txt` |

**verify 규칙 (요약):** 정규화된 non-empty 줄 multiset 비교(순서 무시). `+define+`/`+incdir+`는 문자열 그대로. `-v` 뒤 공백 정규화. `asicland/simple_ip`, `asicland/bit_helpers` helper 소스는 `[only_in_source_required]`로 분류하고 PASS/FAIL에서 제외.

### 8.4 `design_to_ipxact roa genv`

| 항목 | 내용 |
|------|------|
| **구문** | `design_to_ipxact roa genv -tier=system\|chip\|platform -component={component_name}` |
| **설명** | 지정 tier(library) + component name에 대해 Behavior `VerilogGenerator::Generate` |
| **매칭** | project design 또는 project library에서 **정확히 하나**의 COMPONENT VLNV; 아니면 후보 VLNV 목록과 함께 실패 |
| **출력 경로** | `Default_awm::designs_vlnv(vlnv)` |
| **참고** | Generator가 현재 항상 false 반환할 수 있음 — 검증 통과 후 TCL_OK |
| **소스** | [`ROA/GenerateVerilog_roa.cpp`](SubClass/DesignToIPXact/ROA/GenerateVerilog_roa.cpp) |

---

## 10. Run [미등록]

라우터: [`SubClass/Run/Run.cpp`](SubClass/Run/Run.cpp) — Manager 등록 주석 처리.

### 9.1 `run tcl`

| 항목 | 내용 |
|------|------|
| **구문** | `run tcl -file={TclFilePath}` |
| **동작** | 파일 존재 시 `Tcl_EvalFile`, 인터프리터 결과 + `Done` |
| **소스** | [`RunTcl.cpp`](SubClass/Run/RunTcl.cpp) |

### 9.2 `run sim` / `run synth` / `run fpga`

| 명령 | 구문 | 동작 |
|------|------|------|
| `run sim` | `run sim -vendor=... -library=... -name=... -version=...` | **stub** — VLNV dash 키 충족 시 Done |
| `run synth` | `run synth -vendor=... -library=... -name=... -version=...` | **stub** |
| `run fpga` | `run fpga -vendor=... -library=... -name=... -version=...` | **stub** |

소스: [`RunSim.cpp`](SubClass/Run/RunSim.cpp), [`RunSynth.cpp`](SubClass/Run/RunSynth.cpp), [`RunFPGA.cpp`](SubClass/Run/RunFPGA.cpp)

---

## 11. DebugTcl

등록: **[활성]** — [`DebugTcl.cpp`](SubClass/DebugTcl.cpp)

### 10.1 `debugtcl`

| 항목 | 내용 |
|------|------|
| **구문** | `debugtcl` |
| **설명** | Tcl 인터프리터 online 확인 |
| **출력** | `[ SYSTEM ] \| Debug Tcl \| Tcl Interpreter is Online.` |

### 10.2 `debugtcl menu`

| 항목 | 내용 |
|------|------|
| **구문** | `debugtcl menu {enable\|disable\|check\|uncheck} -id={menuId}` |
| **설명** | 메인 메뉴 항목 enable/disable/check/uncheck |
| **동작** | `AwmSignal::signalMenuRequestEnabled` / `signalMenuRequestChecked` (`EMainMenu` enum 정수) |
| **menuId** | `-id=` 정수 문자열 |

---

## 12. 레거시·미등록 명령

Manager에서 `InitCommand`가 주석 처리된 top-level 명령. 소스는 [`SubClass/`](SubClass/) 루트.

### 11.1 파일·탭

| 명령 | 구문 | 동작 | 소스 |
|------|------|------|------|
| `open` | (WIP) | online 메시지만 | Open.cpp |
| `close` | `close {arg0} {arg1}` | argc=3이면 Done (**stub**) | Close.cpp |
| `save` | `save` | Done (**stub**, 저장 시그널 미연결) | Save.cpp |
| `saveall` | `saveall` | `signalWindowFileSaveAll` emit | SaveAll.cpp |
| `reload` | `reload` | Global/Project/FPGA manual reload 시그널 3개 emit | Reload.cpp |

### 11.2 Schematic Editor

| 명령 | 구문 | 동작 | 소스 |
|------|------|------|------|
| `addtop` | `-design_vendor/-design_library/-design_name/-design_version` + `-io_*` + `-mode` + `-displayname` | design/component 존재 검증 후 Top I/O 추가 로직 | AddTop.cpp |
| `autotop` | `-vendor/-library/-name/-version` | 파일 존재 검증 후 **stub** Done | AutoTop.cpp |
| `connect` | design VLNV + `-type=ipip\|ipio` + 대상 키 | design 존재 검증 후 **stub** | Connect.cpp |
| `putlib` | optional `-design_*=` / component VLNV | online 메시지만 | PutLib.cpp |

**connect 형식**

```text
connect -vendor=... -library=... -name=... -version=... -type=ipip -from_name=... -from_io=... -to_name=... -to_io=...
connect -vendor=... -library=... -name=... -version=... -type=ipio -from_name=... -from_io=... -topio=...
```

**addtop 형식**

```text
addtop -design_vendor=... -design_library=... -design_name=... -design_version=... \
  -io_vendor=... -io_library=... -io_name=... -io_version=... \
  -mode=... -displayname=...
```

### 11.3 `testpy`

| 항목 | 내용 |
|------|------|
| **등록** | 미등록 |
| **동작** | **stub** |
| **소스** | TestPython.cpp |

---

## 부록 A. 구현 상태 요약

| 상태 | 의미 | 예 |
|------|------|-----|
| **완료** | 실제 Model/Behavior/Signal 연동 | `project design new`, `curdesign adhoc_connection`, `componenteditor cur businterface portmap show`, `design_to_ipxact roa loadxml` |
| **UI 연동** | 시그널로 대화상자만 | `project open`, `project export` |
| **stub** | 인자 검증 또는 Done만 | `library list`, `run sim` |
| **미구현** | 수신만 | `bus_connection show all` |
| **미등록** | Shell에서 호출 불가 | `run`, `addtop` (코드는 존재) |

## 부록 B. 관련 파일

| 역할 | 경로 |
|------|------|
| 명령 등록·실행 | [`Manager.cpp`](Manager.cpp), [`Manager.h`](Manager.h) |
| 명령 베이스 | [`BaseTa.cpp`](BaseTa.cpp), [`BaseTa.h`](BaseTa.h) |
| dash 인자 SSOT | [`ArgParse.h`](ArgParse.h), [`ArgParse.cpp`](ArgParse.cpp) |
| adhoc 상세 (기존) | [`SubClass/CurDesign/AdHocConnection.md`](SubClass/CurDesign/AdHocConnection.md) |

---

*문서 기준: SubClass `*.cpp` 및 Manager.cpp. Debug/Release 등록 차이와 무관하게 소스에 존재하는 모든 leaf 명령을 포함.*
