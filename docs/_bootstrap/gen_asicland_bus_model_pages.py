#!/usr/bin/env python3
"""Write asicland-bus-model if_* guide pages (ko/en)."""
from __future__ import annotations

from pathlib import Path

OUT = Path(__file__).resolve().parent.parent / "asicland-bus-model"
VER = "2026120403"

PAGES = {
    "if-pad": {
        "title": "If_pad",
        "folder": "if_pad",
        "ko": {
            "toc": [
                ("#purpose", "용도"),
                ("#busdef", "busDef"),
                ("#absdef", "absDef 패턴"),
                ("#usage", "설계에서 쓰는 법"),
                ("#catalog", "카탈로그"),
            ],
            "purpose": """
        <code>if_pad</code>는 칩 바깥으로 나가는 <strong>패드·IO</strong> 신호를 IP-XACT 버스로 묶을 때 씁니다.
        GPIO, UART, QSPI, 디버그 핀처럼 방향이 정해진 패드 그룹을 absDef로 표현합니다.
      """,
            "busdef": """
        <p>대표 busDef는 다음과 같습니다.</p>
        <ul>
          <li><code>asicland:if_pad:pad:1.0</code> — 일반 패드 버스</li>
          <li><code>asicland:if_pad:qspi_dual:1.0</code> — QSPI dual용 패드 버스</li>
        </ul>
      """,
            "absdef": """
        <p>absDef는 IP·기능별로 나뉩니다. 예:</p>
        <table>
          <thead><tr><th>VLNV</th><th>Desc</th></tr></thead>
          <tbody>
            <tr><td><code>asicland:if_pad:gpio:1.0</code></td><td>GPIO 패드 그룹</td></tr>
            <tr><td><code>asicland:if_pad:uart:1.0</code></td><td>UART 패드 그룹</td></tr>
            <tr><td><code>asicland:if_pad:wire:in</code> / <code>out</code> / <code>inout</code></td><td>단방향·양방향 wire 패드</td></tr>
            <tr><td><code>asicland:if_pad:qspi_dual:1.0</code></td><td>QSPI dual 패드 absDef</td></tr>
            <tr><td><code>asicland:if_pad:absdef_cpu:1.0</code> 등</td><td>CPU/IP0–IP2용 공통 absDef</td></tr>
          </tbody>
        </table>
        <p>
          패드 버스를 나누거나 합칠 때는 같은 트리의 <code>ip_pad</code> combiner / splitter IP를 함께 쓸 수 있습니다.
        </p>
      """,
            "usage": """
        <p>
          Component의 bus interface에 위 absDef를 지정하고, 물리 포트를 logical에 portMap합니다.
          Design에서는 칩 top 패드와 주변 IP 사이를 같은 VLNV로 interconnection합니다.
          SoC마다 <code>uart_pad</code> 같은 새 busDef를 만들지 않는 것이 이 모델의 목적입니다.
        </p>
      """,
        },
        "en": {
            "toc": [
                ("#purpose", "Purpose"),
                ("#busdef", "busDef"),
                ("#absdef", "absDef pattern"),
                ("#usage", "How designs use it"),
                ("#catalog", "Catalog"),
            ],
            "purpose": """
        <code>if_pad</code> models <strong>chip pad / IO</strong> signals as IP-XACT buses.
        Pad groups such as GPIO, UART, QSPI, and debug pins are expressed as absDefs.
      """,
            "busdef": """
        <p>Primary busDefs:</p>
        <ul>
          <li><code>asicland:if_pad:pad:1.0</code> — general pad bus</li>
          <li><code>asicland:if_pad:qspi_dual:1.0</code> — QSPI dual pad bus</li>
        </ul>
      """,
            "absdef": """
        <p>absDefs are split by IP or function. Examples:</p>
        <table>
          <thead><tr><th>VLNV</th><th>Desc</th></tr></thead>
          <tbody>
            <tr><td><code>asicland:if_pad:gpio:1.0</code></td><td>GPIO pad group</td></tr>
            <tr><td><code>asicland:if_pad:uart:1.0</code></td><td>UART pad group</td></tr>
            <tr><td><code>asicland:if_pad:wire:in</code> / <code>out</code> / <code>inout</code></td><td>Unidirectional / bidirectional wire pads</td></tr>
            <tr><td><code>asicland:if_pad:qspi_dual:1.0</code></td><td>QSPI dual pad absDef</td></tr>
            <tr><td><code>asicland:if_pad:absdef_cpu:1.0</code> and similar</td><td>Shared absDefs for CPU / IP0–IP2</td></tr>
          </tbody>
        </table>
        <p>
          To fan out or merge pad buses, use <code>ip_pad</code> combiner / splitter IPs in the same tree.
        </p>
      """,
            "usage": """
        <p>
          Assign the absDef on the component bus interface and portMap physical ports to logicals.
          In the design, interconnect chip-top pads and peripheral IPs with the same VLNV.
          Avoid inventing a new busDef such as <code>uart_pad</code> for each SoC.
        </p>
      """,
        },
    },
    "if-reset": {
        "title": "If_reset",
        "folder": "if_reset",
        "ko": {
            "toc": [
                ("#purpose", "용도"),
                ("#busdef", "busDef"),
                ("#absdef", "absDef 패턴"),
                ("#usage", "설계에서 쓰는 법"),
                ("#catalog", "카탈로그"),
            ],
            "purpose": """
        <code>if_reset</code>은 <strong>리셋</strong> 연결용 공통 버스입니다.
        active-low 물리 핀이라도 logical 이름을 <code>rstn</code>으로 바꾸지 않고, 공통 logical을 유지하는 것이 규칙입니다.
      """,
            "busdef": """
        <p>공통 busDef: <code>asicland:if_reset:reset:1.0</code></p>
      """,
            "absdef": """
        <table>
          <thead><tr><th>VLNV</th><th>Desc</th></tr></thead>
          <tbody>
            <tr><td><code>asicland:if_reset:wire:hw</code></td><td>HW 리셋(<code>reset_hw</code>). 샘플 SoC에서 자주 사용</td></tr>
            <tr><td><code>asicland:if_reset:wire:sw</code></td><td>SW 리셋</td></tr>
            <tr><td><code>asicland:if_reset:wire:1ch</code></td><td>HW+SW가 함께 있는 1채널</td></tr>
            <tr><td><code>asicland:if_reset:wire:base</code></td><td>extend 기준 absDef</td></tr>
            <tr><td><code>asicland:if_reset:gpio:1.0</code> 등</td><td>블록별 absDef(gpio, uart, sram, …)</td></tr>
          </tbody>
        </table>
        <p>
          <code>wire:hw</code>는 <code>wire:base</code>를 extend하고, required logical은 <code>reset_hw</code>입니다.
          블록(IP) 쪽은 보통 slave입니다.
        </p>
      """,
            "usage": """
        <p>
          clock과 마찬가지로 SoC 전용 <code>riscv_rstn</code> busDef를 만들지 말고 이 VLNV를 재사용합니다.
          polarity(active-low 등)는 description에 적고 logical 이름은 유지합니다.
          ROA용 absDef(<code>roa_*</code> 등)는 해당 플랫폼에만 붙입니다.
        </p>
      """,
        },
        "en": {
            "toc": [
                ("#purpose", "Purpose"),
                ("#busdef", "busDef"),
                ("#absdef", "absDef pattern"),
                ("#usage", "How designs use it"),
                ("#catalog", "Catalog"),
            ],
            "purpose": """
        <code>if_reset</code> is the shared bus for <strong>reset</strong> connections.
        Even when the physical pin is active-low, keep the common logical name instead of renaming it to <code>rstn</code>.
      """,
            "busdef": """
        <p>Shared busDef: <code>asicland:if_reset:reset:1.0</code></p>
      """,
            "absdef": """
        <table>
          <thead><tr><th>VLNV</th><th>Desc</th></tr></thead>
          <tbody>
            <tr><td><code>asicland:if_reset:wire:hw</code></td><td>HW reset (<code>reset_hw</code>); common in the sample SoC</td></tr>
            <tr><td><code>asicland:if_reset:wire:sw</code></td><td>SW reset</td></tr>
            <tr><td><code>asicland:if_reset:wire:1ch</code></td><td>One channel with HW and SW</td></tr>
            <tr><td><code>asicland:if_reset:wire:base</code></td><td>Base absDef for extend</td></tr>
            <tr><td><code>asicland:if_reset:gpio:1.0</code> and similar</td><td>Per-block absDefs (gpio, uart, sram, …)</td></tr>
          </tbody>
        </table>
        <p>
          <code>wire:hw</code> extends <code>wire:base</code> and requires logical <code>reset_hw</code>.
          The IP block side is usually the slave.
        </p>
      """,
            "usage": """
        <p>
          Do not invent an SoC-only <code>riscv_rstn</code> busDef; reuse these VLNVs.
          Record polarity (for example active-low) in the description and keep logical names stable.
          Attach ROA absDefs (<code>roa_*</code> and similar) only on that platform.
        </p>
      """,
        },
    },
    "if-clock": {
        "title": "If_clock",
        "folder": "if_clock",
        "ko": {
            "toc": [
                ("#purpose", "용도"),
                ("#busdef", "busDef"),
                ("#absdef", "absDef 패턴"),
                ("#usage", "설계에서 쓰는 법"),
                ("#catalog", "카탈로그"),
            ],
            "purpose": """
        <code>if_clock</code>은 <strong>clock</strong> interconnection용 공통 버스입니다.
        샘플 SoC에서는 블록 clock을 이 버스로 묶고, enable 핀이 없으면 <code>clk_en</code>을 portMap하지 않습니다.
      """,
            "busdef": """
        <p>공통 busDef: <code>asicland:if_clock:clock:1.0</code></p>
      """,
            "absdef": """
        <table>
          <thead><tr><th>VLNV</th><th>Desc</th></tr></thead>
          <tbody>
            <tr><td><code>asicland:if_clock:wire_1ch:1.0</code></td><td>1채널. logical <code>clk</code>(master out), <code>clk_en</code>(master in)</td></tr>
            <tr><td><code>asicland:if_clock:gpio:1.0</code> 등</td><td>블록별 absDef</td></tr>
            <tr><td><code>asicland:if_clock:absdef_system:1.0</code> 등</td><td>시스템/CPU/IP용 공통 absDef</td></tr>
          </tbody>
        </table>
        <p>
          clock을 여러 갈래로 나누거나 합칠 때는 <code>ip_clock</code>의 combiner / splitter를 사용합니다.
        </p>
      """,
            "usage": """
        <p>
          블록 쪽은 보통 slave이고, clock 소스가 master입니다.
          RTL에 enable 포트가 없으면 <code>clk_en</code>용 포트를 만들지 말고, 연결하지 않은 사실을 component description에 남깁니다.
          <code>riscv_clk</code> 같은 새 busDef를 만들지 않습니다.
        </p>
      """,
        },
        "en": {
            "toc": [
                ("#purpose", "Purpose"),
                ("#busdef", "busDef"),
                ("#absdef", "absDef pattern"),
                ("#usage", "How designs use it"),
                ("#catalog", "Catalog"),
            ],
            "purpose": """
        <code>if_clock</code> is the shared bus for <strong>clock</strong> interconnections.
        In the sample SoC, block clocks use this bus; if there is no enable pin, do not portMap <code>clk_en</code>.
      """,
            "busdef": """
        <p>Shared busDef: <code>asicland:if_clock:clock:1.0</code></p>
      """,
            "absdef": """
        <table>
          <thead><tr><th>VLNV</th><th>Desc</th></tr></thead>
          <tbody>
            <tr><td><code>asicland:if_clock:wire_1ch:1.0</code></td><td>One channel. Logicals <code>clk</code> (master out), <code>clk_en</code> (master in)</td></tr>
            <tr><td><code>asicland:if_clock:gpio:1.0</code> and similar</td><td>Per-block absDefs</td></tr>
            <tr><td><code>asicland:if_clock:absdef_system:1.0</code> and similar</td><td>Shared system / CPU / IP absDefs</td></tr>
          </tbody>
        </table>
        <p>
          Use <code>ip_clock</code> combiner / splitter IPs to fan out or merge clocks.
        </p>
      """,
            "usage": """
        <p>
          The block side is usually the slave; the clock source is the master.
          If RTL has no enable port, do not invent a <code>clk_en</code> port; note the unmapped logical in the component description.
          Do not create a new busDef such as <code>riscv_clk</code>.
        </p>
      """,
        },
    },
    "if-intr": {
        "title": "If_intr",
        "folder": "if_intr",
        "ko": {
            "toc": [
                ("#purpose", "용도"),
                ("#busdef", "busDef"),
                ("#absdef", "absDef 패턴"),
                ("#usage", "설계에서 쓰는 법"),
                ("#catalog", "카탈로그"),
            ],
            "purpose": """
        <code>if_intr</code>은 <strong>인터럽트 소스</strong>를 버스로 표현합니다.
        인터럽트를 내는 쪽이 master이고, 받는 쪽(또는 집선 블록)이 slave입니다.
      """,
            "busdef": """
        <p>공통 busDef 성격의 항목: <code>asicland:if_intr:intr:1.0</code></p>
      """,
            "absdef": """
        <table>
          <thead><tr><th>VLNV</th><th>Desc</th></tr></thead>
          <tbody>
            <tr><td><code>asicland:if_intr:gpio:1.0</code></td><td>GPIO 인터럽트(예: <code>gpio0</code>)</td></tr>
            <tr><td><code>asicland:if_intr:uart:1.0</code></td><td>UART 인터럽트(예: <code>uart0</code>)</td></tr>
            <tr><td><code>asicland:if_intr:timer_4irq:1.0</code></td><td>타이머 4채널 IRQ</td></tr>
            <tr><td><code>asicland:if_intr:absdef_ip0:1.0</code> …</td><td>IP 슬롯용 absDef</td></tr>
          </tbody>
        </table>
      """,
            "usage": """
        <p>
          샘플 SoC에서 GPIO <code>interrupt</code>, UART 이벤트, 타이머 <code>irq_o</code>가 이 버스를 씁니다.
          CPU로 모으는 인코더나 32비트 벡터 합치는 로직은 glue/ad-hoc로 두고, 소스별 버스는 위 absDef를 유지합니다.
        </p>
      """,
        },
        "en": {
            "toc": [
                ("#purpose", "Purpose"),
                ("#busdef", "busDef"),
                ("#absdef", "absDef pattern"),
                ("#usage", "How designs use it"),
                ("#catalog", "Catalog"),
            ],
            "purpose": """
        <code>if_intr</code> models <strong>interrupt sources</strong> as buses.
        The side that raises the interrupt is the master; the sink (or aggregator) is the slave.
      """,
            "busdef": """
        <p>Shared bus-style entry: <code>asicland:if_intr:intr:1.0</code></p>
      """,
            "absdef": """
        <table>
          <thead><tr><th>VLNV</th><th>Desc</th></tr></thead>
          <tbody>
            <tr><td><code>asicland:if_intr:gpio:1.0</code></td><td>GPIO interrupt (for example <code>gpio0</code>)</td></tr>
            <tr><td><code>asicland:if_intr:uart:1.0</code></td><td>UART interrupt (for example <code>uart0</code>)</td></tr>
            <tr><td><code>asicland:if_intr:timer_4irq:1.0</code></td><td>Timer 4-channel IRQ</td></tr>
            <tr><td><code>asicland:if_intr:absdef_ip0:1.0</code> …</td><td>absDefs for IP slots</td></tr>
          </tbody>
        </table>
      """,
            "usage": """
        <p>
          In the sample SoC, GPIO <code>interrupt</code>, UART events, and timer <code>irq_o</code> use this bus.
          Keep per-source absDefs; treat CPU vector encoding or 32-bit aggregation as glue / ad-hoc.
        </p>
      """,
        },
    },
    "if-ahb": {
        "title": "If_ahb",
        "folder": "if_ahb",
        "ko": {
            "toc": [
                ("#purpose", "용도"),
                ("#busdef", "busDef"),
                ("#absdef", "absDef 패턴"),
                ("#usage", "설계에서 쓰는 법"),
                ("#catalog", "카탈로그"),
            ],
            "purpose": """
        <code>if_ahb</code>는 <strong>AHB3-Lite</strong> 연결을 위한 Asicland 버스 묶음입니다.
        전체 신호를 한 absDef에 몰아넣기보다, 기본 absDef에서 신호를 illegal로 두고 필요한 신호만 required로 여는 패턴을 씁니다.
      """,
            "busdef": """
        <p>busDef: <code>asicland:if_ahb:ahb3lite:1.0</code></p>
      """,
            "absdef": """
        <table>
          <thead><tr><th>VLNV</th><th>Desc</th></tr></thead>
          <tbody>
            <tr><td><code>asicland:if_ahb:ahb3lite_absdef:1.0</code></td><td>기준 absDef. 모든 logical presence가 illegal</td></tr>
            <tr><td><code>asicland:if_ahb:ahb3lite_rtl:all</code></td><td>전체 신호 required. 샘플 SoC AHB 인터페이스에 사용</td></tr>
            <tr><td><code>asicland:if_ahb:ahb3lite_rtl:haddr</code> 등</td><td>해당 logical만 required인 slice absDef</td></tr>
          </tbody>
        </table>
        <p>
          slice absDef는 <code>ahb3lite_absdef</code>를 extend합니다. version 이름이 logical 소문자인 항목이 그 신호 전용입니다.
        </p>
      """,
            "usage": """
        <p>
          일반 AHB 포트에는 <code>ahb3lite_rtl:all</code>을 씁니다.
          물리 포트가 없는 신호(예: 일부 블록의 <code>HMASTLOCK</code>)는 portMap에서 생략하고, absDef presence는 그대로 둡니다.
        </p>
      """,
        },
        "en": {
            "toc": [
                ("#purpose", "Purpose"),
                ("#busdef", "busDef"),
                ("#absdef", "absDef pattern"),
                ("#usage", "How designs use it"),
                ("#catalog", "Catalog"),
            ],
            "purpose": """
        <code>if_ahb</code> is Asicland’s <strong>AHB3-Lite</strong> bus set.
        Instead of one fixed absDef only, a base absDef marks every logical illegal, then fuller or single-signal absDefs open what you need.
      """,
            "busdef": """
        <p>busDef: <code>asicland:if_ahb:ahb3lite:1.0</code></p>
      """,
            "absdef": """
        <table>
          <thead><tr><th>VLNV</th><th>Desc</th></tr></thead>
          <tbody>
            <tr><td><code>asicland:if_ahb:ahb3lite_absdef:1.0</code></td><td>Base absDef; every logical presence is illegal</td></tr>
            <tr><td><code>asicland:if_ahb:ahb3lite_rtl:all</code></td><td>All signals required; used on sample SoC AHB interfaces</td></tr>
            <tr><td><code>asicland:if_ahb:ahb3lite_rtl:haddr</code> and similar</td><td>Slice absDef with only that logical required</td></tr>
          </tbody>
        </table>
        <p>
          Slice absDefs extend <code>ahb3lite_absdef</code>. Versions named with a lowercase logical are single-signal slices.
        </p>
      """,
            "usage": """
        <p>
          Use <code>ahb3lite_rtl:all</code> for a normal AHB port.
          If a physical port is missing (for example <code>HMASTLOCK</code> on some blocks), omit it from the portMap and leave absDef presence unchanged.
        </p>
      """,
        },
    },
    "if-apb": {
        "title": "If_apb",
        "folder": "if_apb",
        "ko": {
            "toc": [
                ("#purpose", "용도"),
                ("#busdef", "busDef"),
                ("#absdef", "absDef 패턴"),
                ("#usage", "설계에서 쓰는 법"),
                ("#catalog", "카탈로그"),
            ],
            "purpose": """
        <code>if_apb</code>는 <strong>APB4</strong> 및 decode용 버스 묶음입니다.
        AHB와 비슷하게 기준 absDef와 전체/신호 단위 rtl absDef, 디코드용 absDef를 함께 둡니다.
      """,
            "busdef": """
        <ul>
          <li><code>asicland:if_apb:apb4:1.0</code> — APB4 busDef(라이브러리 쪽)</li>
          <li><code>asicland:if_apb:apb4_decode:1.0</code> — 디코드 버스</li>
        </ul>
        <p>
          샘플 변환 문서에서는 일부 busDef vendor가 <code>aignacio</code>인 경우도 있습니다.
          asicland 트리의 VLNV와 design이 참조하는 VLNV를 맞춰 확인하세요.
        </p>
      """,
            "absdef": """
        <table>
          <thead><tr><th>VLNV</th><th>Desc</th></tr></thead>
          <tbody>
            <tr><td><code>asicland:if_apb:apb4_absdef:1.0</code></td><td>기준 absDef</td></tr>
            <tr><td><code>asicland:if_apb:apb4_absdef:0</code> … <code>9</code> / <code>last</code></td><td>슬롯·번호별 absDef</td></tr>
            <tr><td><code>asicland:if_apb:apb4_rtl:all</code></td><td>전체 APB 신호</td></tr>
            <tr><td><code>asicland:if_apb:apb4_rtl:psel</code> 등</td><td>신호 단위 slice</td></tr>
            <tr><td><code>asicland:if_apb:apb4_decode_rtl:1.0</code></td><td>디코드 RTL absDef</td></tr>
          </tbody>
        </table>
      """,
            "usage": """
        <p>
          APB slave/master 인터페이스에는 필요한 rtl absDef를 고르고 portMap합니다.
          디코더와 주변장치 사이는 decode 계열 VLNV로 연결합니다.
          전체 목록은 Bus(IO) 카탈로그의 <code>if_apb</code> 구간을 참고하세요.
        </p>
      """,
        },
        "en": {
            "toc": [
                ("#purpose", "Purpose"),
                ("#busdef", "busDef"),
                ("#absdef", "absDef pattern"),
                ("#usage", "How designs use it"),
                ("#catalog", "Catalog"),
            ],
            "purpose": """
        <code>if_apb</code> covers <strong>APB4</strong> and decode buses.
        Like AHB, it keeps a base absDef plus full / per-signal rtl absDefs and decode absDefs.
      """,
            "busdef": """
        <ul>
          <li><code>asicland:if_apb:apb4:1.0</code> — APB4 busDef in the library tree</li>
          <li><code>asicland:if_apb:apb4_decode:1.0</code> — decode bus</li>
        </ul>
        <p>
          Some conversion notes use vendor <code>aignacio</code> for a busDef.
          Match the VLNV that the design actually references against the asicland tree.
        </p>
      """,
            "absdef": """
        <table>
          <thead><tr><th>VLNV</th><th>Desc</th></tr></thead>
          <tbody>
            <tr><td><code>asicland:if_apb:apb4_absdef:1.0</code></td><td>Base absDef</td></tr>
            <tr><td><code>asicland:if_apb:apb4_absdef:0</code> … <code>9</code> / <code>last</code></td><td>Numbered / slot absDefs</td></tr>
            <tr><td><code>asicland:if_apb:apb4_rtl:all</code></td><td>Full APB signal set</td></tr>
            <tr><td><code>asicland:if_apb:apb4_rtl:psel</code> and similar</td><td>Per-signal slices</td></tr>
            <tr><td><code>asicland:if_apb:apb4_decode_rtl:1.0</code></td><td>Decode RTL absDef</td></tr>
          </tbody>
        </table>
      """,
            "usage": """
        <p>
          Pick the rtl absDef you need for APB master/slave interfaces and portMap the pins.
          Connect decoder and peripherals with decode-family VLNVs.
          See the <code>if_apb</code> block in the Bus(IO) catalog for the full list.
        </p>
      """,
        },
    },
}


def toc_html(items: list[tuple[str, str]]) -> str:
    return "\n        ".join(f'<a href="{h}">{t}</a>' for h, t in items)


def page(stem: str, lang: str) -> str:
    meta = PAGES[stem]
    title = meta["title"]
    folder = meta["folder"]
    body = meta[lang]
    if lang == "ko":
        home = "../index.html"
        catalog = "../global-library/ip-xact-bus-io.html"
        self_href = f"{stem}.html"
        other_href = f"{stem}.en.html"
        overview = "overview.html"
        catalog_label = "IP-XACT Bus(IO)"
        h_purpose = "용도"
        h_bus = "busDef"
        h_abs = "absDef 패턴"
        h_use = "설계에서 쓰는 법"
        h_cat = "카탈로그"
        cat_p = f"""전체 VLNV 목록은 <a href="{catalog}">{catalog_label}</a>의 <code>{folder}</code> 구간을 참고하세요.
        상위 개념은 <a href="{overview}">Overview</a>에 있습니다."""
        html_lang = "ko"
    else:
        home = "../index.en.html"
        catalog = "../global-library/ip-xact-bus-io.en.html"
        self_href = f"{stem}.en.html"
        other_href = f"{stem}.html"
        overview = "overview.en.html"
        catalog_label = "IP-XACT Bus(IO)"
        h_purpose = "Purpose"
        h_bus = "busDef"
        h_abs = "absDef pattern"
        h_use = "How designs use it"
        h_cat = "Catalog"
        cat_p = f"""For the full VLNV list, see the <code>{folder}</code> block in
        <a href="{catalog}">{catalog_label}</a>.
        For the overall model, see <a href="{overview}">Overview</a>."""
        html_lang = "en"

    return f"""<!DOCTYPE html>
<html lang="{html_lang}">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>{title} — Asicland Bus Model — AWorldMagic</title>
  <link rel="stylesheet" href="../assets/css/manual.css">
  <link rel="alternate" hreflang="ko" href="{stem}.html">
  <link rel="alternate" hreflang="en" href="{stem}.en.html">
</head>
<body>
  <aside id="sidebar"></aside>
  <main>
    <nav class="breadcrumb"><a href="{home}">Home</a> &rsaquo; Asicland Bus Model &rsaquo; {title}</nav>
    <article>
      <h1>{title}</h1>
      <p class="error-toc">
        {toc_html(body["toc"])}
      </p>

      <h2 id="purpose"><span class="section-num">1.</span> {h_purpose}</h2>
      <p>{body["purpose"].strip()}</p>

      <h2 id="busdef"><span class="section-num">2.</span> {h_bus}</h2>
{body["busdef"].rstrip()}

      <h2 id="absdef"><span class="section-num">3.</span> {h_abs}</h2>
{body["absdef"].rstrip()}

      <h2 id="usage"><span class="section-num">4.</span> {h_use}</h2>
{body["usage"].rstrip()}

      <h2 id="catalog"><span class="section-num">5.</span> {h_cat}</h2>
      <p>
        {cat_p}
      </p>

      <footer class="page-footer">AWorldMagic User Manual · 2026-12-04</footer>
    </article>
  </main>
  <script src="../assets/js/nav.js?v={VER}"></script>
</body>
</html>
"""


def main() -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    for stem in PAGES:
        (OUT / f"{stem}.html").write_text(page(stem, "ko"), encoding="utf-8", newline="\n")
        (OUT / f"{stem}.en.html").write_text(page(stem, "en"), encoding="utf-8", newline="\n")
        print("wrote", stem)
    print("done", OUT)


if __name__ == "__main__":
    main()
