# PortMapInterface

**작성일시:** 2026-06-12  
**소스:** [`PortMapInterface.h`](PortMapInterface.h) / [`PortMapInterface.cpp`](PortMapInterface.cpp)  
**네임스페이스:** `AL_KactusAPI`  
**원본:** Kactus2 Component Editor (Mikko Teuho, 2020) — AWorldMagic에서 `AL_KactusAPI_EXPORT` 등 로컬 수정 포함

---

## 개요

`PortMapInterface`는 **IP-XACT Bus Interface의 Port Map**을 편집하기 위한 KactusAPI 도메인 인터페이스이다.

Bus Interface의 **Abstraction Definition logical signal**과 Component **physical port** 사이의 매핑(port map)을 읽고·쓰고·검증하며, UI(Component Editor, Wizard, HW Design)와 IP-XACT 모델(`AbstractionType`, `PortMap`) 사이의 **중간 계층(어댑터)** 역할을 한다.

```cpp
// PortMapInterface.h L40
class AL_KactusAPI_EXPORT PortMapInterface : public ParameterizableInterface, public CommonInterface
```

---

## 아키텍처

```mermaid
flowchart TB
    subgraph IPXACT["IP-XACT 모델"]
        AT[AbstractionType]
        PM[PortMap 목록]
        AD[AbstractionDefinition]
        COMP[Component / physical ports]
        AT --> PM
    end

    subgraph KactusAPI["KactusAPI"]
        PMI[PortMapInterface]
        PAI[PortAbstractionInterface<br/>logical ports]
        PPI[PortsInterface<br/>physical ports]
        VAL[PortMapValidator]
        PMI --> PAI
        PMI --> PPI
        PMI --> VAL
    end

    subgraph UI["UI 레이어"]
        TAB[BusInterfacePortMapTab]
        MODEL[PortMapModel]
        AUTO[PortMapAutoConnector]
        WIZ[BusInterfaceWizard]
        DIALOG[PortmapDialog]
    end

    AT <-->|setupPortMaps / portMaps_| PMI
    AD <-->|setupAbstractionDefinition| PAI
    COMP <-->|setupPhysicalPorts| PPI

    TAB --> PMI
    MODEL --> PMI
    AUTO --> PMI
    WIZ --> PMI
    DIALOG --> PMI
```

**데이터 흐름 요약**

| 방향 | 설명 |
|------|------|
| UI → API | `connectPorts()`, `setPhysicalPort()`, `setLogicalTieOff()` 등으로 port map 변경 |
| API → 모델 | `portMaps_`가 가리키는 `QList<PortMap>`을 직접 갱신 (`AbstractionType` 소유 목록) |
| API ← 모델 | `setupPortMaps()` 시 `abstractionType->getPortMaps()`로 목록 포인터 연결 |

---

## 상속 구조

| 부모 클래스 | 제공 기능 |
|-------------|-----------|
| **`CommonInterface`** | 항목 공통 패턴 — `itemCount()`, `getItemNames()`, `getIndexedItemName()` |
| **`ParameterizableInterface`** | 표현식 파싱·포맷 (`ExpressionParser`, `ExpressionFormatter`) — tie-off, bit range 등 |

KactusAPI의 `PortsInterface`, `ResetInterface`, `TransparentBridgeInterface` 등과 동일한 **편집 인터페이스 패턴**을 따른다.

---

## 생성 및 수명

`PortMapInterface`는 UI가 직접 `new` 하지 않고, **`BusInterfaceInterfaceFactory`** 가 Bus Interface 편집 컨텍스트를 만들 때 함께 생성한다.

```cpp
// BusInterfaceInterfaceFactory.cpp — createPortMapInterface()
PortsInterface* physicalPortInterface = new PortsInterface(...);
physicalPortInterface->setPorts(component);

PortAbstractionInterface* logicalPortInterface = new PortAbstractionInterface();

PortMapInterface* portMapInterface = new PortMapInterface(
    portMapValidator, expressionParser, expressionFormatter,
    physicalPortInterface, logicalPortInterface);
```

이후 `AbstractionTypeInterface`가 `portMapInterface`를 소유·노출한다.

| 단계 | 함수 | 역할 |
|------|------|------|
| 1 | `createPortMapInterface()` | physical/logical 하위 인터페이스 + `PortMapInterface` 생성 |
| 2 | `createAbstractionTypeInterface()` | `AbstractionTypeInterface`에 port map 인터페이스 주입 |
| 3 | `AbstractionTypeInterface::getPortMapInterface()` | UI가 포인터 획득 |
| 4 | `setupAbstractionTypeForPortMapInterface()` | abstraction type·definition·port map 목록 연결 |

**UI 진입 예**

- [`BusInterfacePortMapTab`](../../UI/ComponentEditor/busInterfaces/portmaps/BusInterfacePortMapTab.cpp) — 생성자에서 `PortMapInterface*` 주입, `ActivePortMapInterface()`로 현재 abstraction의 인스턴스 반환
- [`ComponentEditorShellContext`](../../UI/Editor/ComponentEditorEx/ComponentEditorShellContext.cpp) — 활성 Port Maps 탭의 인터페이스 노출
- [`BusInterfaceWizard`](../../UI/wizards/BusInterfaceWizard/BusInterfaceWizard.cpp), [`PortmapDialog`](../../UI/HWDesign/PortmapDialog.cpp)

---

## 컨텍스트 설정 (Setup API)

Bus Interface 편집 시 아래 setup 호출로 **현재 편집 대상**을 바인딩한다.

| 메서드 | 입력 | 효과 |
|--------|------|------|
| `setupAbstractionDefinition(absDef)` | Abstraction Definition | logical port 정의를 `PortAbstractionInterface`에 설정, validator 갱신 |
| `setupPhysicalPorts(component)` | Component | physical port 목록을 `PortsInterface`에 로드 |
| `setupPortMaps(abstractionType)` | AbstractionType | `portMaps_ = abstractionType->getPortMaps()` — **모델 목록과 공유 포인터 연결** |
| `setupBusMode(busMode)` | master/slave/system 등 | `interfaceMode_` 설정, validator 갱신 |
| `setupSystemGroup(systemGroup)` | system group 이름 | system 모드용 `systemGroup_` 설정 |

`BusInterfacePortMapTab::onAbstractionChanged()` 등에서 abstraction 전환 시 위 setup이 순차 호출된다.

---

## API 분류

### 조회 (Read)

| 메서드 | 설명 |
|--------|------|
| `itemCount()` / `getItemNames()` | port map 항목 수·logical port 이름 목록 portMapInterface_->itemCount()|
| `getLogicalPortName(index)` | port map 행의 logical port 이름 |
| `getPhysicalPortName(index)` | 연결된 physical port (없으면 empty) |
| `getLogicalTieOffValue(index)` | tie-off 값 |
| `getLogicalLeftBoundValue` / `getLogicalRightBoundValue` | logical bit range |
| `getPhysicalLeftBoundValue` / `getPhysicalRightBoundValue` | physical part select range |
| `getLogicalPresence` / `getLogicalPresenceWithLogicalPort` | required/optional/illegal 등 |
| `getInvertValue` / `getIsInformativeValue` | invert, isInformative 플래그 |
| `getPhysicalPortInterface()` / `getLogicalPortInterface()` | 하위 인터페이스 접근 |
| `getInterfaceMode()` / `getSystemGroup()` | 현재 bus mode·system group |

### 변경 (Write)

| 메서드 | 설명 |
|--------|------|
| **`connectPorts(logical, physical)`** | 미연결 port map에 physical port 연결 + bit range 자동 계산 |
| `setLogicalPort` / `setPhysicalPort` | logical·physical 이름 변경 |
| `setLogicalTieOff` | tie-off 설정 (physical 미연결 대안) |
| `setInvertValue` / `setIsInformativeValue` | 플래그 변경 |
| `addPortMap(row)` / `removePortMap(index)` | port map 행 추가·삭제 |
| `removeAllPortMapsFromLogicalPort(logical)` | 특정 logical의 모든 map 제거 |

### 일괄 생성

| 메서드 | 설명 |
|--------|------|
| `createRequiredSignals()` | presence=required logical signal용 port map 생성 |
| `createOptionalSignals()` | presence=optional |
| `createAllSignals()` | abstraction의 모든 signal |

내부적으로 `createPortMapsWithPresence()` → `portMapExistsForLogicalSignal()` 검사 후 `addPortMap()` 호출.

### 검증

| 메서드 | 설명 |
|--------|------|
| `connectedPortsHaveSameRange(index)` | logical·physical range 일치 여부 |
| `tieOffIsValid(index)` | tie-off 표현식 유효성 |
| `logicalPortHasValidRange(index)` | logical range 유효성 |

`PortMapValidator`와 연동 (`validator_` 멤버).

---

## `connectPorts()` 상세

Auto connect, 드래그 앤 드롭, 수동 연결 등 UI 동작의 **공통 최종 반영 API**이다.

파일: [`PortMapInterface.cpp`](PortMapInterface.cpp) L1162~

```mermaid
sequenceDiagram
    participant UI
    participant PMI as PortMapInterface
    participant LPI as PortAbstractionInterface
    participant PPI as PortsInterface
    participant PM as PortMap (IP-XACT)

    UI->>PMI: connectPorts(logicalName, physicalName)
    PMI->>PMI: logical/physical 존재·mode 검증
    PMI->>PMI: getUnconnectedPortMap(logicalName)
    Note over PMI: physical·tie-off 비어 있는 행만 대상
    PMI->>LPI: getWidth(logical, mode, systemGroup)
    PMI->>PPI: getLeftBoundValue / getRightBoundValue
    PMI->>PMI: logical/physical size 비교·range 조정
    PMI->>PM: setPhysicalPort + Range + PartSelect
    PMI-->>UI: true / false
```

**처리 단계**

1. **전제 조건** — 이름 비어 있지 않음, logical이 현재 mode/system group에 존재, physical port 존재
2. **`getUnconnectedPortMap()`** — 동일 logical 이름이면서 physical·tie-off가 모두 비어 있는 기존 port map 행 탐색
3. **Width / Range** — logical wire width와 physical port width 비교 후 `Range`, `PartSelect` 생성·조정
4. **`setPhysicalPort()`** — `PortMap::PhysicalPort`를 port map에 설정

미연결 행이 없으면 `getUnconnectedPortMap()`이 null을 반환하고 `connectPorts`는 `false`를 반환한다.  
(일괄 signal 생성 API로 port map 행을 먼저 만들어 두는 것이 일반적이다.)

---

## 내부 데이터 (private)

```cpp
// PortMapInterface.h L748-767
QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortMap>>> portMaps_;
General::InterfaceMode interfaceMode_;
std::string systemGroup_;
QSharedPointer<AL_IPXACTModels::AbstractionDefinition const> abstractionDef_;
QSharedPointer<Validator::PortMapValidator> validator_;
PortsInterface* physicalPortInterface_;
PortAbstractionInterface* logicalPortInterface_;
```

- **`portMaps_`** — `setupPortMaps()`로 `AbstractionType`이 소유한 목록과 **동일 포인터**를 공유한다. API에서 `insert`/`remove`/`setPhysicalPort` 시 IP-XACT 문서 모델이 직접 변경된다.
- **하위 인터페이스** — factory가 생성·주입; `PortMapInterface` 소멸 시 함께 관리되는 구조는 factory/AbstractionTypeInterface 쪽 수명에 따른다.

---

## UI 소비자 목록

| 파일 | 용도 |
|------|------|
| [`BusInterfacePortMapTab`](../UI/ComponentEditor/busInterfaces/portmaps/BusInterfacePortMapTab.cpp) | Port Maps 탭 메인 UI |
| [`PortMapModel`](../UI/ComponentEditor/busInterfaces/portmaps/PortMapModel.cpp) | Port Maps 테이블 Qt 모델 |
| [`PortMapAutoConnector`](../UI/ComponentEditor/busInterfaces/portmaps/PortMapAutoConnector.cpp) | Auto connect all / 선택 logical 자동 연결 |
| [`PortMapView`](../UI/ComponentEditor/busInterfaces/portmaps/PortMapView.cpp) | Port Maps 테이블 뷰 |
| [`businterfaceeditor`](../UI/ComponentEditor/busInterfaces/BusInterfaceEditor.cpp) | Bus Interface 편집기 셸 |
| [`BusInterfaceWizardPortMapPage`](../UI/wizards/BusInterfaceWizard/BusInterfaceWizardPortMapPage.cpp) | Bus Interface 생성 Wizard |
| [`PortmapDialog`](../UI/HWDesign/PortmapDialog.cpp) | HW Design port map 다이얼로그 |
| [`ComponentEditorEx`](../UI/Editor/ComponentEditorEx/ComponentEditorEx.cpp) | 확장 Component Editor |

Auto connect 호출 체인 상세: [`__PortMap_AutoConnect_Button_Call_Chain.md`](../UI/ComponentEditor/busInterfaces/portmaps/__PortMap_AutoConnect_Button_Call_Chain.md)

---

## IP-XACT 개념과의 대응

| IP-XACT 요소 | PortMapInterface 관점 |
|--------------|----------------------|
| `component/busInterface/abstractionType/portMaps/portMap` | `portMaps_`의 각 항목 (index = 테이블 행) |
| `logicalPort` | abstraction signal 이름 + optional `range` |
| `physicalPort` | component port 이름 + optional `partSelect` |
| tie-off (`logicalPort` 내) | physical 미연결 시 대체 값 |
| Abstraction Definition ports | `PortAbstractionInterface` + `setupAbstractionDefinition` |
| Component ports | `PortsInterface` + `setupPhysicalPorts` |

---

## 요약

| 질문 | 답 |
|------|-----|
| `PortMapInterface`란? | Bus Interface **port map 편집 API** (KactusAPI) |
| 누가 생성? | `BusInterfaceInterfaceFactory::createPortMapInterface()` |
| UI는 어떻게 접근? | `AbstractionTypeInterface::getPortMapInterface()` |
| 모델과 관계? | `setupPortMaps()`로 `AbstractionType`의 port map 목록과 포인터 공유 |
| 연결의 핵심 API? | `connectPorts(logical, physical)` |
| Auto connect와 관계? | `PortMapAutoConnector`가 매칭 후 `connectPorts()` 호출 |

---

## 관련 파일

| 경로 | 역할 |
|------|------|
| [`PortMapInterface.h`](PortMapInterface.h) / [`.cpp`](PortMapInterface.cpp) | 본 인터페이스 |
| [`BusInterfaceInterfaceFactory.cpp`](BusInterfaceInterfaceFactory.cpp) | 생성 팩토리 |
| [`AbstractionTypeInterface.h`](AbstractionTypeInterface.h) / [`.cpp`](AbstractionTypeInterface.cpp) | port map 인터페이스 보유·setup |
| [`PortsInterface.h`](PortsInterface.h) | physical port 접근 |
| [`PortAbstractionInterface.h`](PortAbstractionInterface.h) | logical port(abstraction) 접근 |
| [`Validator/PortMapValidator`](Validator/) | port map 검증 |
