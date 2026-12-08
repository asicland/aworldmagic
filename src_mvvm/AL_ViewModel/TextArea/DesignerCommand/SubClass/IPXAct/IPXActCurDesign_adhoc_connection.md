# ipxact curdesign adhoc_connection

포커스된 design 탭에서 IP-XACT `adHocConnection`을 조회·변경하는 Designer Shell 명령입니다.

## 전제 조건

- **DesignTab**에 포커스된 탭이 있어야 합니다.
- 지원 탭: **DesignWidget**(설계 다이어그램) 또는 design configuration이 있는 **ComponentEditor**

## `show` 명령 형식

인자는 `compInst`만 쓰거나 `compInst/port` 형식으로 포트까지 지정할 수 있습니다.  
슬래시(`/`)는 **첫 번째** 문자만 구분자로 사용합니다 (`<compInst>/<port>`).

### 전체 목록

```text
ipxact curdesign adhoc_connection show all
```

### 한 component instance

```text
ipxact curdesign adhoc_connection show <compInst>
```

- 해당 instance를 **internal port reference**에 포함하는 ad hoc connection만 표시합니다.

**예시**

```text
ipxact curdesign adhoc_connection show u_CORTEXM3INTEGRATION_cm3
```

### 두 component instance 사이

```text
ipxact curdesign adhoc_connection show <compInst0> <compInst1>
```

- internal reference에 **두 instance가 모두** 포함된 connection만 표시합니다.
- 두 instance 이름은 달라야 합니다.

**예시**

```text
ipxact curdesign adhoc_connection show u_CORTEXM3INTEGRATION_cm3 u_bus
```

### 한 포트 또는 bus interface

```text
ipxact curdesign adhoc_connection show <compInst>/<suffix>
```

**구분 규칙 (bus 우선)**

1. component에 `suffix` 이름의 **bus interface**가 있으면 → **bus**
2. 없으면 → **physical port** (`portRef`)

#### physical port (`suffix` = port 이름)

- `componentRef`와 `portRef`가 일치하는 internal reference를 가진 connection만 표시합니다.

**예시**

```text
ipxact curdesign adhoc_connection show u_CORTEXM3INTEGRATION_cm3/HADDRD
```

#### bus interface (`suffix` = bus 이름)

1. 해당 bus의 **portMap** 조회
2. portMap의 **physical port** 이름 목록 수집
3. 각 physical port에 연결된 ad hoc connection을 합쳐 표시 (중복 제거)

출력에 bus interface 이름과 펼쳐진 physical port 목록이 포함됩니다.

**예시**

```text
ipxact curdesign adhoc_connection show u_CORTEXM3INTEGRATION_cm3/AHBLite
```

### 두 포트 사이

```text
ipxact curdesign adhoc_connection show <compInst0>/<port0> <compInst1>/<port1>
```

- **두 포트 reference가 모두** 포함된 connection만 표시합니다.
- 두 인자 모두 `compInst/port` 형식이어야 합니다 (bus suffix는 **단일 인자** `show`만 지원).

**예시**

```text
ipxact curdesign adhoc_connection show u_CORTEXM3INTEGRATION_cm3/HADDRD u_bus/HADDR_m_cm3_data
```

## `delete` — 포트·bus 관련 연결 삭제

인자는 `show`와 같이 `compInst/port` 또는 `compInst/<suffix>` 형식입니다.  
슬래시 뒤 `suffix`에 대해서도 **bus interface 이름 우선** 규칙이 적용됩니다.

### 한 포트 또는 bus interface

```text
ipxact curdesign adhoc_connection delete <compInst>/<suffix>
```

**구분 규칙 (bus 우선)** — `show <compInst>/<suffix>`와 동일

1. component에 `suffix` 이름의 **bus interface**가 있으면 → **bus**
2. 없으면 → **physical port** (`portRef`)

#### physical port (`suffix` = port 이름)

- `show <compInst>/<port>`와 **동일한 조건**으로, 해당 포트를 참조하는 **모든** `adHocConnection`을 제거합니다.
- design 파일을 저장합니다.
- component의 `adHocVisible`은 변경하지 **않습니다**.

**예시**

```text
ipxact curdesign adhoc_connection delete u_CORTEXM3INTEGRATION_cm3/HADDRD
```

#### bus interface (`suffix` = bus 이름)

1. 해당 bus의 **portMap**에서 **physical port** 이름 목록 수집
2. 각 physical port에 연결된 ad hoc connection을 design에서 **모두** 삭제 (connRef·`kactus2:route` 포함)
3. **bus에 속한 모든 physical port**에 대해, component IP-XACT 모델에서 `kactus2:adHocVisible`이 켜져 있으면(**true**) **false**로 강제 설정  
   - 연결이 실제로 삭제되었는지와 무관하게, portMap에 나열된 physical port 전체를 대상으로 합니다.
   - component는 **ProjectLibraryHandler** 경로로 저장합니다 (XML 파일 직접 편집 없음).
4. design 파일을 저장합니다.

**예시**

```text
ipxact curdesign adhoc_connection delete u_CORTEXM3INTEGRATION_cm3/AHB_System
```

- `u_CORTEXM3INTEGRATION_cm3`이 가리키는 component(예: `arm.com` / `cpu` / `CORTEXM3INTEGRATION` / `roa`)의 `AHB_System` bus portMap physical port들에 대해 위 2·3단계가 수행됩니다.

### 두 포트 사이

```text
ipxact curdesign adhoc_connection delete <compInst0>/<port0> <compInst1>/<port1>
```

- `show ... <port0> <port1>`와 **동일한 조건**으로 매칭되는 **모든** `adHocConnection`을 design에서 제거합니다.
- 연결 이름(connRef)이 여러 개면 **전부** 삭제됩니다 (예: `HADDR_m_cm3_data`와 긴 이름 connection 둘 다).
- 해당 connRef의 `kactus2:route`도 함께 제거합니다.
- **bus suffix는 지원하지 않습니다** (`delete <compInst>/<bus>`는 단일 인자만 사용).
- 변경 후 design 파일을 저장합니다.

**예시**

```text
ipxact curdesign adhoc_connection delete u_CORTEXM3INTEGRATION_cm3/HADDRD u_bus/HADDR_m_cm3_data
```

## `route offpage` (요약)

```text
ipxact curdesign adhoc_connection route offpage <true|false> <connectionName>
ipxact curdesign adhoc_connection route offpage <true|false> all
ipxact curdesign adhoc_connection route offpage <true|false> all -recurse
```

## 출력 형식

- `show`: `[connRef], compInst/port, ...` (기존 `show all`과 동일)
- `delete` (physical port): 삭제된 connRef 목록, `saved design: ...`
- `delete` (bus): 삭제된 connRef 목록, `adHocVisible updated: N port(s)` 및 `true -> false`로 바뀐 physical port 이름, `saved design: ...`

## 오류

| 상황 | 메시지 |
|------|--------|
| component instance 없음 | `Instance error` — `Component instance not found: "..."` |
| 두 instance가 동일 (instance/instance) | `Argument error` — instances must be different |
| 한쪽만 `compInst`, 한쪽만 `compInst/port` | `Argument error` — both must use same form |
| `compInst/port` 형식 오류 (빈 이름 등) | `Argument error` — invalid compInst/port format |
| `show all`에 추가 인자 | `Argument error` |
| `delete` 두 인자에 bus suffix | `Argument error` — bus는 단일 인자 `delete <compInst>/<bus>`만 지원 |
| bus 삭제 후 component `adHocVisible` 저장 실패 | `Save error` — component port adHocVisible 갱신 실패 |
| 인자 개수 오류 | `help ipxact curdesign adhoc_connection` 참조 |

## 관련 소스

- [`IPXActCurDesign_adhoc_connection.cpp`](IPXActCurDesign_adhoc_connection.cpp)
- [`AL_Behavior/IPXActModels/Design.cpp`](../../../../AL_Behavior/IPXActModels/Design.cpp)
