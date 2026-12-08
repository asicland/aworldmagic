# Port Maps — "Auto connect all" 버튼 호출 체인

**작성일시:** 2026-06-12  
**위치:** Component Editor → Bus Interface → Port Maps 탭  
**관련 디렉터리:** `src_qt/UI/ComponentEditor/busInterfaces/portmaps/`

---

## 개요

**「Auto connect all」** 버튼은 Bus Interface의 **logical signal**과 Component **physical port**를 자동으로 매칭하여 **port map**을 생성한다.

- UI 진입: [`BusInterfacePortMapTab`](BusInterfacePortMapTab.cpp) — 상단 **Auto connect options** 그룹
- 핵심 로직: [`PortMapAutoConnector`](PortMapAutoConnector.cpp)
- 데이터 반영: [`AL_KactusAPI::PortMapInterface::connectPorts`](../../../KactusAPI/PortMapInterface.cpp)
- 테이블 갱신: [`PortMapModel::onAddAutoConnectedPortMaps`](PortMapModel.cpp)

---

## UI 구성

| UI 요소 | 멤버 / 클래스 | 역할 |
|---------|---------------|------|
| **Auto connect all** 버튼 | `BusInterfacePortMapTab::autoConnectButton_` | 전체 미연결 logical port 자동 연결 트리거 |
| Physical port prefix | `physicalPrefixEditor_` | physical 이름 매칭 시 접두사 (`autoConnector_.setPrefix`) |
| Port Maps 테이블 | `portMapView_` / `PortMapModel` | 연결 결과 표시 |
| Physical ports 목록 | `physicalPortView_` | 연결된 port 필터·갱신 |

버튼 생성 (생성자):

```cpp
// BusInterfacePortMapTab.cpp L65-67
autoConnectButton_(QIcon(":/resources/Res/connect.png"), "Auto connect all", this),
autoConnector_(portMapInterface, this),
```

레이아웃 배치 (`setupLayout`):

```cpp
// BusInterfacePortMapTab.cpp L305-309 — "Auto connect options" QGroupBox
functionLayout->addWidget(physicalPrefixEditor_, 0, 1, 1, 1);
functionLayout->addWidget(&autoConnectButton_, 1, 1, 1, 1);
```

---

## 호출 체인 (「Auto connect all」 버튼)

```mermaid
sequenceDiagram
    participant User
    participant Btn as autoConnectButton_
    participant Tab as BusInterfacePortMapTab
    participant PAC as PortMapAutoConnector
    participant PMI as PortMapInterface
    participant Model as PortMapModel
    participant Sorter as physicalPortSorter_

    User->>Btn: clicked
    Btn->>PAC: onAutoConnect()
    PAC->>PAC: 미연결 logical port 목록 수집
    PAC->>PAC: connectSelectedLogicalPorts()
    loop each logical port
        PAC->>PAC: getWeightedPhysicalPorts()
        PAC->>PAC: getBestMatchingPhysicalPort()
        PAC->>PMI: connectPorts(logical, physical)
    end
    PAC->>Model: signal portMapsAutoConnected
    Model->>Model: onAddAutoConnectedPortMaps()
    Model->>Tab: signal portConnected (each physical)
    Tab->>Sorter: onPortConnected()
    Model->>Tab: signal contentChanged
```

### 1단계 — 시그널 연결 (`connectItems`)

[`BusInterfacePortMapTab::connectItems()`](BusInterfacePortMapTab.cpp) L412-417:

```cpp
connect(physicalPrefixEditor_, SIGNAL(textChanged(QString const&)),
    &autoConnector_, SLOT(setPrefix(QString const&)), Qt::UniqueConnection);

connect(&autoConnectButton_, SIGNAL(clicked()),
    &autoConnector_, SLOT(onAutoConnect()), Qt::UniqueConnection);

connect(&autoConnector_, SIGNAL(portMapsAutoConnected(QVector<QString>)),
    &portMapModel_, SLOT(onAddAutoConnectedPortMaps(QVector<QString>)), Qt::UniqueConnection);
```

| 시그널/슬롯 | 설명 |
|-------------|------|
| `autoConnectButton_::clicked` → `PortMapAutoConnector::onAutoConnect` | **버튼 클릭 진입점** |
| `physicalPrefixEditor_::textChanged` → `setPrefix` | prefix 갱신 |
| `portMapsAutoConnected` → `PortMapModel::onAddAutoConnectedPortMaps` | UI 모델 갱신 |

---

### 2단계 — `PortMapAutoConnector::onAutoConnect()`

파일: [`PortMapAutoConnector.cpp`](PortMapAutoConnector.cpp) L57-72

1. `portMapInterface_->itemCount() > 0` 확인
2. 모든 port map 항목을 순회하며 **아직 연결되지 않은 logical port** 수집:
   - `getPhysicalPortName(i).empty()` — physical 미지정
   - `getLogicalTieOffValue(i).empty()` — tie-off 미지정
3. `connectSelectedLogicalPorts(selectedPorts)` 호출

```cpp
void PortMapAutoConnector::onAutoConnect()
{
    if (portMapInterface_ && portMapInterface_->itemCount() > 0)
    {
        QStringList selectedPorts;
        for (int i = 0; i < portMapInterface_->itemCount(); ++i)
        {
            if (portMapInterface_->getPhysicalPortName(i).empty() &&
                portMapInterface_->getLogicalTieOffValue(i).empty())
            {
                selectedPorts.append(
                    QString::fromStdString(portMapInterface_->getLogicalPortName(i)));
            }
        }
        connectSelectedLogicalPorts(selectedPorts);
    }
}
```

**「Auto connect all」** 은 *선택 없이* 위 조건을 만족하는 **모든** logical signal을 대상으로 한다.

---

### 3단계 — `connectSelectedLogicalPorts()`

파일: [`PortMapAutoConnector.cpp`](PortMapAutoConnector.cpp) L94-137

#### 3.1 후보 logical port 필터

각 logical port에 대해:

- `portMapInterface_->getLogicalPresenceWithLogicalPort()` → presence 확인
- `PresenceTypes::ILLEGAL` 이면 제외

#### 3.2 Physical port 가중치 계산 — `getWeightedPhysicalPorts()`

파일: L143-189

순서:

1. **Direction** — `getPortsByDirection(logicalDirection)`  
   - logical과 동일 direction: 가중치 `2`  
   - IN/OUT logical ↔ INOUT physical: 가중치 `0`
2. **Width** — `getPortsByLogicalWidth()` (logical width 파싱 가능 시)  
   - `WIDTH_WEIGHT = 0.2` × min/max width 비율을 기존 가중치에 가산
3. **이름 유사도** — `weightPortsByLogicalName()`  
   - 비교 대상: `physicalPrefix_ + logicalName` vs physical port 이름  
   - [`JaroWinklerAlgorithm::calculateJaroWinklerDistance`](JaroWinklerAlgorithm.cpp)  
   - threshold `JARO_WINKLER_THRESHOLD = 0.75` 이상만 후보 유지

결과는 `QMultiMap<double, QString>` (가중치 → physical port 이름)으로 `PossiblePortMaps` 리스트에 저장.

#### 3.3 최적 physical port 선택 — `getBestMatchingPhysicalPort()`

파일: L195-226

원본 Kactus2 로직은 **다른 logical signal과 physical port 충돌**을 피하기 위해 가중치 비교 후 선택하는 코드가 있었으나, **현재 트리에서는 해당 구현이 주석 처리되어 있고 `return QString();` 만 수행**한다.

```cpp
QString PortMapAutoConnector::getBestMatchingPhysicalPort(...) const
{
    // ... (원본 비교 로직 전체 주석)
    return QString();
}
```

> **개발 참고:** 현재 상태에서는 `bestMatchingPhysicalPort`가 항상 비어 있어 `connectPorts`가 호출되지 않을 수 있다. Auto connect 동작을 복구·개선할 때 이 함수를 우선 확인할 것.

#### 3.4 Port map 생성 — `PortMapInterface::connectPorts()`

매칭 성공 시 (physical 이름이 비어 있지 않을 때):

```cpp
portMapInterface_->connectPorts(
    logicalPort.toStdString(),
    bestMatchingPhysicalPort.toStdString());
connectedPhysicals.append(bestMatchingPhysicalPort);
```

연결된 physical port가 하나라도 있으면:

```cpp
emit portMapsAutoConnected(connectedPhysicals);
```

---

### 4단계 — `PortMapInterface::connectPorts()` (KactusAPI)

파일: [`src_qt/KactusAPI/PortMapInterface.cpp`](../../../KactusAPI/PortMapInterface.cpp) L1162~

주요 처리:

1. logical/physical 이름·모드·존재 여부 검증
2. `getUnconnectedPortMap(logicalPortName)` — 미연결 port map 항목 조회
3. `PortMap::PhysicalPort` 생성 및 logical/physical **bit range** 매핑
4. IP-XACT `PortMap` 모델 갱신

UI 레이어는 `PortMapInterface`를 통해서만 모델에 쓴다.

---

### 5단계 — UI 갱신

#### `PortMapModel::onAddAutoConnectedPortMaps()`

파일: [`PortMapModel.cpp`](PortMapModel.cpp) L763-775

```cpp
void PortMapModel::onAddAutoConnectedPortMaps(QVector<QString> physicalPorts)
{
    beginResetModel();
    for (auto const& portName : physicalPorts)
    {
        emit portConnected(portName);
    }
    endResetModel();
    emit contentChanged();
}
```

#### `BusInterfacePortMapTab` 후속 처리

`connectItems`에서:

```cpp
connect(&portMapModel_, SIGNAL(portConnected(QString const&)),
    this, SLOT(onPortConnected(QString const&)), Qt::UniqueConnection);
```

`onPortConnected()` → `physicalPortSorter_.onPortConnected(portName)`  
→ Physical ports 목록에서 **Hide connected** 필터 등 반영.

`contentChanged` → 상위 Component Editor에 변경 알림.

---

## 대안 경로 — Port Maps 테이블에서 부분 Auto connect

**「Auto connect all」** 과 별도로, Port Maps 뷰 컨텍스트 메뉴 등에서 **선택한 logical signal만** 연결하는 경로가 있다.

| 단계 | 위치 |
|------|------|
| `PortMapView::onAutoConnect()` | [`PortMapView.cpp`](PortMapView.cpp) L143-160 |
| `emit autoConnecteLogicalSignals(selectedLogicalSignals)` | 선택된 행의 logical 이름 목록 |
| `PortMapAutoConnector::onAutoConnectLogicalSignals()` | [`PortMapAutoConnector.cpp`](PortMapAutoConnector.cpp) L78-80 |
| `connectSelectedLogicalPorts(logicalSignals)` | **「Auto connect all」** 과 동일한 매칭·연결 로직으로 합류 |

연결 (`BusInterfacePortMapTab::connectItems` L418-419):

```cpp
connect(&portMapView_, SIGNAL(autoConnecteLogicalSignals(QStringList const&)),
    &autoConnector_, SLOT(onAutoConnectLogicalSignals(QStringList const&)), Qt::UniqueConnection);
```

---

## 관련 파일 목록

| 파일 | 역할 |
|------|------|
| [`BusInterfacePortMapTab.h/.cpp`](BusInterfacePortMapTab.cpp) | Port Maps 탭 UI, 버튼·시그널 연결 |
| [`PortMapAutoConnector.h/.cpp`](PortMapAutoConnector.cpp) | 자동 매칭·연결 오케스트레이션 |
| [`PortMapModel.h/.cpp`](PortMapModel.cpp) | Port Maps 테이블 모델, auto-connect 후 갱신 |
| [`PortMapView.h/.cpp`](PortMapView.cpp) | Port Maps 뷰, 선택 logical auto connect |
| [`JaroWinklerAlgorithm.h/.cpp`](JaroWinklerAlgorithm.cpp) | 이름 유사도 (Jaro-Winkler) |
| [`PortMapInterface.h/.cpp`](../../../KactusAPI/PortMapInterface.cpp) | IP-XACT port map CRUD, `connectPorts` |
| [`PhysicalPortMappingTableModel`](PhysicalPortMappingTableModel.cpp) | Physical port 목록 모델 |
| [`PortListSortProxyModel`](PortListSortProxyModel.cpp) | Physical port 필터·정렬 |

---

## 데이터 의존 관계

```
BusInterfacePortMapTab
  ├── portMapInterface_  (생성 시 주입, abstraction 변경 시 setupAbstraction()에서 재설정)
  ├── autoConnector_     (동일 portMapInterface_ 참조)
  ├── portMapModel_      (동일 portMapInterface_ 참조)
  └── physicalPortModel_ / physicalPortSorter_
```

`onAbstractionChanged()` → `setAbsType()` → `portMapInterface->setupAbstractionDefinition()` 등으로 **활성 Abstraction Definition** 이 바뀌면 logical/physical port 집합이 달라진다. Auto connect는 **현재 abstraction 컨텍스트**의 `PortMapInterface` 기준으로 동작한다.

---

## 요약

| 질문 | 답 |
|------|-----|
| 버튼 클릭 시 첫 진입점? | `autoConnectButton_::clicked` → `PortMapAutoConnector::onAutoConnect()` |
| 대상 logical port? | physical·tie-off 모두 비어 있는 **모든** port map 행 |
| 매칭 기준? | Direction → Width → `prefix + logicalName` Jaro-Winkler (≥ 0.75) |
| 모델 반영? | `PortMapInterface::connectPorts()` |
| UI 갱신? | `portMapsAutoConnected` → `PortMapModel::onAddAutoConnectedPortMaps()` |
| 부분 연결? | `PortMapView::onAutoConnect()` → `onAutoConnectLogicalSignals()` |

---

## 참고 (Kactus2 원본)

본 모듈은 Kactus2 Component Editor port maps (Mikko Teuho, 2016) 기반이며, AWorldMagic에서 `__AL_AWM_MODIFY__` 등 로컬 수정이 일부 포함되어 있다.
