# AWorldMagic Develop Manual (정적 HTML)

AWorldMagic **개발자용** 정적 HTML 매뉴얼 사이트입니다. **한글만** 제공합니다.

**SSOT 경로:** `doc/www/develop-manual/aworldmagic/`

## 열기

```powershell
cd doc/www
py -3 -m http.server 8000
```

브라우저: `http://127.0.0.1:8000/develop-manual/aworldmagic/index.html`

> `nav.json`을 수정한 뒤에는 `sync_nav_to_js.py`를 실행해 `nav.js`를 갱신하세요.

## 디렉터리 구조

| 경로 | 내용 |
|------|------|
| `global-library/` | Global Library 개발 문서 (IP 추가 등) |
| `project-library/` | Project Library 개발 문서 (IP 추가, IO 추가) |
| `project-design/` | Project Design (문서 준비 중) |
| `right-toolbar/` | 우측 툴바. Design Configuration Detail › Overview, class AL_UI::ConfigurationEditor, class AL_UI::ActiveViewEditor, class AL_UI::ActiveViewDelegate |
| `text-editor/` | TextEditor. class AL_UI::TextEditorFindOverlay |
| `tests/` | 테스터용 수동 체크리스트 (Component Editor) |
| `cursor-ai/` | Cursor 작업 방식 (Working Flow, Code Review) |
| `assets/` | CSS, nav.js |
| `_bootstrap/` | nav 동기화 스크립트 |

## Category (`nav.json`)

사이드바는 접이식 트리다. `children`만 있고 `href`가 없는 노드는 폴더다.

- **코드 플로우** — Global Library, Project Library, Project Design, 우측 툴바, Component Editor, TextEditor
- **Tests**
- **QXlsx**
- **Cursor.AI** — Working Flow, Code Review

## 유지보수

```powershell
py -3 doc/www/develop-manual/aworldmagic/_bootstrap/sync_nav_to_js.py
```

## 변경 이력

| 날짜 | 내용 |
|------|------|
| 2026-11-10 | 코드 플로우 › TextEditor › class AL_UI::TextEditorFindOverlay. Ctrl+F 오버레이 클래스 |
| 2026-10-15 | class AL_UI::ActiveViewDelegate 페이지에 Views 콤보 후보가 컴포넌트 view 이름에서 오는 경로 추가 |
| 2026-10-15 | Design Configuration Detail › class AL_UI::ActiveViewDelegate. Active view 열 QComboBox 델리게이트 |
| 2026-10-15 | Design Configuration Detail › class AL_UI::ActiveViewEditor. View Configuration 표와 ActiveViewModel·Delegate |
| 2026-10-15 | class AL_UI::ConfigurationEditor 페이지에 화면 캡처와 멤버 화살표 추가 |
| 2026-10-15 | Design Configuration Detail을 폴더로 두고 Overview로 옮김. class AL_UI::ConfigurationEditor 페이지 추가 |
| 2026-10-15 | 코드 플로우 › 우측 툴바 › Design Configuration Detail. HW Design 1개 Open 시 독 내용 갱신 |
| 2026-10-14 | 빌드(Ubuntu 26.04, Rocky 8)와 그림 5장을 사용자 매뉴얼로 이동 |
| 2026-10-14 | Cursor.AI를 빌드 다음 최상위로 옮기고 Code Review 페이지 추가 |
| 2026-10-14 | 빌드 › Cursor.AI › Working Flow. Plan·검토·실행·git commit 순서 |
| 2026-10-14 | 사이드바를 접이식 트리로 변경. 코드 플로우 / Tests / QXlsx / 빌드 |
| 2026-10-05 | Tests › Component Editor 수동 체크리스트 |
| 2026-09-03 | Component Editor › Ports/Wire Export Code Flow (CSV + Excel stub) |
| 2026-08-26 | Project-Library › IP 추가: Component Wizard 연동 반영 |
| 2026-08-26 | Project-Library › IP 추가 / IO 추가 (코드 플로우) |
| 2026-08-26 | 사이트 신설, Global-Library › IP 추가 (user-manual Develop에서 이전) |
