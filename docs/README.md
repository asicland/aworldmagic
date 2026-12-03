# AWorldMagic User Manual (정적 HTML)

AWorldMagic 정적 HTML 사용자 매뉴얼 사이트입니다.

**SSOT 경로:** `doc/www/user-manual/aworldmagic/`

## 열기

### 로컬 (배포 URL 구조 재현)

```powershell
cd doc/www
py -3 -m http.server 8000
```

브라우저:

- 한글: `http://127.0.0.1:8000/user-manual/aworldmagic/index.html`
- 영문: `http://127.0.0.1:8000/user-manual/aworldmagic/index.en.html`

> `nav.json`을 수정한 뒤에는 반드시 `sync_nav_to_js.py`를 실행해 `nav.js`를 갱신하세요.

### JS 캐시 무력화

모든 HTML은 `assets/js/nav.js?v=<버전>` 형태로 로드합니다.

1. JS를 수정·배포할 때 [`_bootstrap/asset_version.py`](_bootstrap/asset_version.py)의 `MANUAL_JS_VERSION`을 올립니다.
2. `sync_nav_to_js.py`를 실행하면 `nav.js` 재생성과 함께 전체 HTML의 `?v=`가 동기화됩니다.

## 한/영 호환

| 언어 | 파일 | `html lang` |
|------|------|-------------|
| 한글 | `foo.html` | `ko` |
| 영문 | `foo.en.html` | `en` |

- 같은 토픽은 **형제 파일**입니다. 예: `getting-started/quick-start.html` ↔ `quick-start.en.html`
- 각 페이지에 `hreflang="ko"` / `hreflang="en"` alternate 링크가 있습니다.
- 사이드바 **KO | EN** 토글로 같은 토픽의 상대 언어 페이지로 이동합니다.
- `nav.json`의 `title`은 `{ "ko": "...", "en": "..." }` 객체입니다.

## 디렉터리 구조

| 경로 | 내용 |
|------|------|
| `getting-started/` | 설치 (Windows / Linux), Quick Start, 화면 구성 |
| `main-menu/` | File, Global Library, Project, View, Help |
| `trees/` | Project Design / Project Library / Project File / Global Library |
| `hw-design/` | 캔버스, 디자인 툴바, 탭 |
| `component-editor/` | General, File sets, Parameters, Views, Ports, Bus interfaces |
| `right-panel/` | Component Instance Details, Ad-hoc Port Editor, Design Configuration Details, Interface Editor, Connection Editor |
| `designer-shell/` | Console `project`, `settings` |
| `bottom-panel/` | Console `glib`, `componenteditor`, Log Window |
| `simulation/` | TestBench, Build, Regression, Break |
| `synthesis/` | Verilog List, SDC, Run, Break |
| `app-guide/validator/` | Double Click, AbstractionDef/GLib, PortMap/ProjectLib |
| `ip-xact/` | Q&A |
| `how-to-build-ubuntu-26/` | Ubuntu 26.04 소스 빌드 (Qt, Verilator, AWorldMagic) |
| `how-to-build-rocky8/` | Rocky 8 소스 빌드 (help2man 포함) |
| `license/` | Qt 6.9.3 모듈 라이선스 |
| `release-note/` | v1.4.0.12, v1.4.0.11, v1.4.0.8, v1.4.0.5 |
| `picture/` | 매뉴얼 스크린샷 |
| `assets/` | CSS, nav.js |
| `_bootstrap/` | 초기 생성·nav 동기화 스크립트 |

## Category (`nav.json`)

사이드바 목차는 [`nav.json`](nav.json) 단일 파일이 SSOT입니다. 섹션과 그룹은 접을 수 있고, 현재 페이지가 속한 가지만 펼칩니다.

- **시작하기** / Getting Started
- **메인 메뉴** / Main Menu
- **왼쪽 트리** / Left Trees
- **HW Design**
- **Component Editor**
- **오른쪽 패널** / Right Panel
- **아래 패널** / Bottom Panel (Console, Log Window)
- **Simulation**
- **Synthesis**
- **검증** / Validation
- **IP-XACT**
- **빌드** / Build — Ubuntu 26.04, Rocky 8 (영문 페이지는 준비 중)
- **라이센스** / License — Qt 6.9.3 모듈 라이선스
- **릴리스 노트** / Release Note

사이드바 잎은 본문이 있습니다. 빌드 섹션 영문과, 사이드바에서 뺀 `app-guide/usage-1`, `usage-2`, `configuration/reference-1`, `reference-2`는 샘플로 남아 있습니다.

개발자 매뉴얼(코드 플로우 등)은 [`doc/www/develop-manual/aworldmagic/`](../develop-manual/aworldmagic/)에 있습니다.

## 유지보수 규칙

1. **목차 SSOT:** 페이지 추가·이름 변경 시 `nav.json`을 수정한 뒤 `sync_nav_to_js.py`로 `nav.js`에 반영합니다.
2. **HTML 직접 편집:** 일상적으로는 해당 `.html` / `.en.html` 파일을 직접 수정합니다.
3. **대량 재생성 (선택):** 샘플 골격을 다시 뽑을 때만 `_bootstrap/generate_pages.py` 실행. **기존 본문을 덮어씁니다.**

```powershell
py -3 doc/www/user-manual/aworldmagic/_bootstrap/sync_nav_to_js.py
py -3 doc/www/user-manual/aworldmagic/_bootstrap/generate_pages.py
```

## 변경 이력

| 날짜 | 내용 |
|------|------|
| 2026-12-03 | 한글 페이지 전체 문장 다듬기 — 번역투·끊어진 문장을 자연스러운 한국어로 수정 (사실·UI 이름·코드·링크는 그대로) |
| 2026-12-02 | 사이드바 상단에 Asicland 로고 추가 (`picture/asicland_logo.png`, 클릭 시 Home) |
| 2026-12-02 | Home — 카드 그리드를 nav.json 중첩 목차로 교체 (한/영) |
| 2026-12-02 | Getting Started › Install on Windows — 설치 파일을 asicland-aworldmagic-github-setup.zip / asicland-aworldmagic-github-setup.exe 로 변경 (한/영) |
| 2026-12-02 | Getting Started › Overview — 제품 소개, 사용 흐름, 다른 설계 도구와 다른 점, 활용 효과 (한글) |
| 2026-10-15 | 샘플 잎 본문 작성 (메인 메뉴, 왼쪽 트리, HW Design, Simulation, Synthesis, Bus interfaces). Instantiations, G-Lib Import Excel, Prj-Lib·G-Lib Open Containing Folder, Console design/system/hdl/ipxact/texteditor 추가 |
| 2026-10-15 | 아래 패널 › Log Window (한/영, 로그 줄·우클릭·더블 클릭). Output 페이지 이름 변경 |
| 2026-10-15 | 오른쪽 패널 › Ad-hoc Port Editor (한/영, 포트 목록·Ad-hoc 체크·Tied value) |
| 2026-10-15 | 오른쪽 패널 › Component Instance Details, Interface Editor, Connection Editor (한/영, 캡처) |
| 2026-10-15 | 오른쪽 패널 › Design Configuration Details (한/영, Select configuration·Add·VLNV·View Configuration) |
| 2026-10-14 | 라이센스 › Qt — AWM 사용 열 추가. build/vs2026 QtModules 기준 O/X |
| 2026-10-14 | 라이센스 › Qt — Qt 6.9.3 모듈 라이선스 표 (한/영). Qt Quick 3D는 GPLv3 전용 |
| 2026-10-14 | 빌드 섹션을 개발자 매뉴얼에서 이전 (Ubuntu 26.04, Rocky 8, 그림 5장). 영문은 TBD |
| 2026-10-12 | Global Library Excel — Component 리프 Export All Data to Excel (한/영, 메뉴·완료 메시지·Export.xlsx) |
| 2026-10-12 | Global Library New IP — 메인 메뉴·G-Lib 빈 공간 (한/영, 대화상자·생성 화면) |
| 2026-10-08 | 릴리스 노트 — v1.4.0.11, v1.4.0.12 (한/영) |
| 2026-10-08 | 왼쪽 트리 Open XML — Prj-Design, Prj-Lib, G-Lib (한/영, 우클릭 스크린샷) |
| 2026-10-08 | 사이드바를 메인 창 영역 기준 접이식 트리로 재배치. 없는 잎은 샘플 페이지 |
| 2026-10-05 | 릴리스 노트 카테고리 — v1.4.0.5, v1.4.0.8 (한/영) |
| 2026-10-02 | Designer Shell › Project — project 명령군·component wizard 문서 (한/영) |
| 2026-09-02 | Component Editor › Parameters — Export CSV 상세(세미콜론 형식, 15열, Parameter id·expression uuid 예) |
| 2026-08-28 | Component Editor › General 페이지 추가 (6 GUI 그룹 설명, 스크린샷) |
| 2026-08-26 | IP-XACT Develop 카테고리 제거 → develop-manual로 분리 |
| 2026-08-26 | IP-XACT › Develop › Global-Library › IP 추가 (코드 플로우) — 이후 develop-manual로 이전 |
| 2026-08-25 | IP-XACT › Q&A 페이지 추가 (Q1 Component view) |
| 2026-08-24 | Validator › PortMap/ProjectLib 페이지 추가 (E2001 tie-off sized hex, cmsdk HBURST) |
| 2026-08-20 | Validator › Double Click 페이지 추가 (로그 더블클릭 → AbstractionDefinition) |
| 2026-08-20 | Validator › AbstractionDef/GLib 페이지 추가 (Authentication:r0p0_0 사례) |
| 2026-08-20 | 초기 HTML 사이트 생성 (한/영 샘플 페이지, KO/EN 전환) |
