### [V3.3.8] - 2026-04-07 🕵️‍♂️⚙️🔄✨🎯
- **Magic Sidebar Toggle**: 시계 프리뷰 화면 왼쪽 상단에 톱니바퀴(⚙️) 버튼 추가. 클릭 시 왼쪽 설정창을 숨기거나 나타낼 수 있는 토글 기능 구현. 🔄🚪
- **Dynamic Layout Sync**: 설정창을 숨기면 시물레이터 창이 넓어진 화면 중앙에 자동으로 정렬되어 더 넓은 시야 확보. 📏✨
- **Adaptive UX**: 사이드바 상태에 따라 버튼 이모지를 ⚙️에서 ◀️로 변경하여 현재 상태를 직관적으로 표시. 🕵️‍♂️🎯
- **Version Clean**: 모든 내부 리소스를 V3.3.8 'Pro-Minimalist' 에디션으로 일원화. 🚀🛰️

### [V3.3.7] - 2026-04-07 🕵️‍♂️🏹⚖️✨🎯
- **Golden Ratio 중심 보정**: 시계 캔버스를 창의 **왼쪽 상단**으로 30px 이동하여 시각적 안정감 확보. ⬅️⬆️
- **레이아웃 공간 확장**: 창 크기를 **1550x1050**으로 넓혀 850px 대형 캔버스를 여유 있게 배치. 📏✨
- **마진(Margin) 튜닝**: `p_lay` 여백을 (30, 30, 90, 90)으로 커스텀 조정하여 사용자 맞춤형 위치 달성. ⚖️🎯
- **버전 최종 동기화**: 모든 UI 및 내부 로직 버전 정보를 V3.3.7로 갱신. 🚀🛰️

### [V3.3.6] - 2026-04-07 🕵️‍♂️🏹🏡✨🎯
- **Grand Horizon 캔버스 확장**: 시뮬레이터 캔버스 크기를 750px에서 **850px**로 확장하여 외곽 도트 잘림 현상 완벽 해결. 📏✨
- **중심점(Center Pt) 재설정**: 모든 좌표 기준점을 375에서 **425**로 이동하여 황금 비율 배치 유지. 🎯
- **코드 무결성 복구**: 이전 작업 중 발생한 중복 코드 및 인덴트 오류를 소탕하고 최적화된 마스터 구조 확보. 🛡️🛠️
- **버전 정합성**: 브랜드 로고 및 렌더링 엔진 내 버전 표기를 V3.3.6으로 일원화. 🚀🛰️

### [V3.3.5] - 2026-04-07 🕵️‍♂️🛡️✨🏹🏅🥧🚀⚡
- **Dual-Line Analog Background**: 📅✨
    - 아날로그 모드 배경에 상단(12시) 날짜, 하단(6시) 요일을 배치하는 디지털 스타일 레이아웃 구현.
    - 원래 디지털 시계의 시간 데이터가 나오던 자리에 요일(`WEEKDAY`)을 매핑하여 시각적 균형 및 정보량 증대.
- **Orientation Sync**: 상단(Bottom-IN), 하단(Bottom-OUT) 설정을 적용하여 12시와 6시 방향에서 각각 정방향으로 보이도록 최적화. 🏹
- **Firmware Update**: PIC16F18855 `Render_Analog` 함수에 동일한 상하단 분리 렌더링 엔진 이식 완료. 🛰️🚀🌌

### [Firmware Sync] - 2026-04-07 🛰️🚀🌌🕵️‍♂️✨
- **PIC16F18855 Migration Completed**: PIC16F886에서 18855로의 펌웨어 이식 완료. 32MHz 클럭 하드웨어 성능 극대화. 🛰️
- **GUI-Firmware Bridge (`custom_data.h`)**: `FlopClockManager`에서 생성한 RGB 색상 및 옵션을 펌웨어에서 `uint32_t` 상수로 직접 참조하도록 연동. 🎨🏗️✨
- **Analog Mode Enhancement**: 아날로그 시계에서 날짜 표시 여부를 `SHOW_ANALOG_DATE` 플래그로 실시간 제어(V3.2.6 수준 이식). 🕵️‍♂️📅
- **Digital Mode Dual-Color Path**: 상단 날짜(`COL_DATE`)와 하단 시간(`COL_TIME`)의 독립 컬러 렌더링 로직 현지화 완료. 🕐🌈 🛡️
- **Hardware Mapping Sync**: `hw_mapping.md` 요구사항 반영 (RC1: 온도, RC2: 부저/CCP1 매핑). 📐🛡️

### [V3.3.0] - 2026-04-07 🕵️‍♂️🛡️💎✨
- **Ultra-Light 렌더링 엔진**: `bg_pts` 캐싱 시스템을 도입하여 매 프레임 수천 번의 좌표 계산을 1회로 단축, 시뮬레이터 먹통 현상 완벽 해결. 🚀⚡
- **요일 로케일 안정화**: 시스템 언어 설정과 상관없이 영어 요일(TUESDAY 등)이 안정적으로 출력되도록 강제 고정. 🖋️🛡️
- **애니메이션 안정성**: Scatter/DroneShow 전환 시 발생하는 포인트 누적 및 플래그 엉킴 현상 수정. 🛡️✨

### [V3.2.9] - 2026-04-07 🕐📅🏹✨
- **실시간 요일 렌더링**: 아날로그 모드 하단(6시 방향) 요일 실시간 출력 로직 구현. 🕐➡️📅
- **Bottom-OUT 레이아웃**: 요일이 뒤집히지 않고 똑바로 보이도록 렌더링 방향 최적화. 🏹✨
- **버전 동기화**: V3.2.9 통합 빌드 완료.

### [V3.2.6] - 2026-04-07 🕵️‍♂️🎨📏✨
- **Compact UI Overhaul**: 🎨📐
    - 컬러 타겟 버튼 크기를 기존 대비 약 1/3 수준(**65x22px**)으로 대폭 축소.
    - `FixedSize` 적용으로 어떤 레이아웃 환경에서도 버튼 크기 변형 및 겹침 현상 원천 봉쇄.
- **Micro-Typography Optimization**: 버튼 크기에 맞춰 폰트 사이즈를 9px로 조정하여 정밀한 느낌의 UI 완성. 🖋️✨
- **Layout Spacing Adjustment**: 줄 간격을 6px로 최적화하여 전체적인 설정창의 조밀함과 시각적 안정성 확보. 🚀💎

### [V3.2.5] - 2026-04-07 🕵️‍♂️🎨📏✨
- **Zero-Overlap Color Manager Layout**: 🎨📐
    - 기존 `QGridLayout` 방식을 버리고, `QHBoxLayout` 로우(Row) 기반 레이아웃으로 전면 재설계.
    - 버튼들이 수직으로 겹치는 현상을 원천적으로 방지하고 시각적 일관성 확보.
- **Enhanced Button Sizing**: `TargetBtn`의 최소 높이를 34px, 너비를 100px로 상향하여 가독성과 클릭 편의성 극대화. 📏✨
- **Layout Integrity**: 위젯 간의 간격(Spacing)을 재조정하여 고해상도 및 다양한 DPI 환경에서도 안정적인 레이아웃 유지. 🚀💎

### [V3.2.4] - 2026-04-07 🕵️‍♂️🔘🎨✨
- **Checkbox Indicator Styling**: `QCheckBox::indicator` 전용 스타일을 추가하여 체크 해제 시에도 박스 테두리가 명확하게 보이도록 시인성 개선. 📦✨
- **Color Manager Layout Overhaul**: 🎨📏
    - `TargetBtn`의 최소 높이를 28px로 상향하여 텍스트 겹침 방지 및 클릭 영역 확보.
    - 그리드의 수직 간격(Vertical Spacing)을 12px로 확대하여 레이아웃 무결성 확보.
- **Visual Refinement**: 버튼 호버(Hover) 효과 및 테두리 색상 최적화로 프리미엄 UI 느낌 강화. 💎✨

### [V3.2.3] - 2026-04-07 🎨🔘✨🕐🌈
- **UI Visibility Optimization**: 체크박스 글자색을 어두운 회색(#94A3B8)에서 밝은 흰색(#FFFFFF)으로 변경하여 시인성 대폭 개선. ⚪✨
- **Color Manager Layout Fix**: 컬러 타겟 버튼들의 `MinimumHeight`를 설정하고 그리드 간격을 조정하여 버튼 문구가 겹치는 현상 해결. 🎨📏
- **Digital Time Color Control**: 디지털 시계 하단부(시간) 전용 컬러 타겟(`TIME`) 추가. 이제 날짜와 시간의 색상을 독립적으로 제어 가능. 🕐🌈 🕵️‍♂️
- **Config & Resource Sync**: 내보내는 헤더 파일(`custom_data.h`)에 `COL_TIME` 항목 추가 및 전역 버전 정보 갱신. 🛠️🔍

### [V3.2.2] - 2026-04-07 🕐🔘✨🚀
- **Analog Date Toggle Option**: 아날로그 시계에서 날짜 표시 여부를 선택할 수 있는 'Show Analog Date' 체크박스 추가. 사용자의 취향에 따라 화면을 더 깔끔하게 유지 가능. 🔘✅
- **Layer Integrity 2nd Patch**: 아날로그 시계 바늘이 어떤 상황에서도 날짜 글자보다 위에 오도록 렌더링 루프 재검증 및 레이어 고정 완료. 이제 바늘이 날짜 위를 완벽하게 통과. 🕐🔝🕵️‍♂️
- **UI & Config Refinement**: 설정창 레이아웃 최적화 및 `export_config`의 버전 정보 정합성 확보. 🛠️🔍

### [V3.2.1] - 2026-04-07 🕐🔝🕵️‍♂️✨
- **Analog Layer Priority Patch**: 아날로그 시계 모드에서 시계 바늘(Hour, Min, Sec)이 배경 날짜보다 위에 오도록 렌더링 순서 교정. 이제 바늘이 날짜 위를 당당하게 지나가는 무결성 확보. 🕐🔝
- **Simulation Engine Refinement**: `update_simulation` 및 `_get_mode_pts`의 렌더링 루프 구조 재정렬을 통해 시각적 레이어 계층 구조 최적화. 🛠️✨

### [V3.2.0] - 2026-04-07 🕐📅✨
- **Analog Background Date Display**: 아날로그 시계 전용 날짜 표시 기능 추가. 12시 방향 안쪽(Radius 240~300)에 오늘 날짜(YYYY-MM-DD)를 배치하여 실용성 극대화. 📅🏹
- **LED Mapping Commonization**: 디지털 모드와 아날로그 모드에서 공통으로 사용하는 LED 볼드 매핑 로직(`_get_led_mapping_top`, `_get_led_mapping_bottom`)을 함수로 추출하여 코드 중복 제거 및 유지보수성 향상. 🛠️✨
- **DroneShow Sync**: 아날로그 모드로 전환할 때 날짜 입자들이 배경 위치로 정확하게 비행하도록 애니메이션 엔진 동기화 완료. 🛰️🚀
- **Hardware Mapping Refinement**: `hw_mapping.md`의 최신 핀 설정(RC1: 온도센서, RC2: 부저)을 확인하고 문서화 지원. 🕵️‍♂️🛡️

### [V3.1.6] - 2026-04-07 🌈🛰️✨
- **Circular Start-Point Shift (9 o'clock)**: Circular 모드의 텍스트 시작점을 기존 12시에서 **9시(270도)** 방향으로 이동하여 더 다이내믹하고 직관적인 레이아웃 구현. 📐🏹
- **Animation Engine Overhaul (Circular Support)**: `DroneShow` 애니메이션 엔진(`_get_mode_pts`)에 Circular 모드 좌표 계산 로직을 신규 이식하여, 모드 전환 시 입자들이 원주를 따라 우아하게 비행하도록 개선. 🛰️🚀
- **UI/UX Polishing**: 버전 정보를 V3.1.6으로 갱신하고, 모든 렌더링 모드에서 12시 방향 대칭 정렬 무결성 재검증. 🛡️✨

### [V3.1.5] - 2026-04-07 🇰🇷🏛️💎
- **Grand Horizon 2x Engine**: 한글의 가로 장평을 기존 대비 **2배(28px)**로 대규모 확장하여, POV 디스플레이에서 압도적인 가시성과 프리미엄한 웅장함 확보. 🏛️🏹💎
- **Orientation Unification (Bottom-IN)**: 한글 렌더링 방향을 영문과 동일하게 **원의 중심이 바닥(Bottom-IN)**이 되도록 다시 원복하여, 12시 방향에서 글자가 똑바로 보이는 완벽한 대칭성 구현. 📐🛡️✨
- **Dynamic Width Calibrator**: 확장된 28px 한글 너비에 맞춰 12시 방향 중앙 정렬 알고리즘 재설계 및 무결성 확보. 🎯🛰️🚀

### [V3.1.0] - 2026-04-06 🇰🇷🛡️✨
- **Grand Horizon Engine (장평 확대)**: 폰트의 가로 전폭을 대폭 확장하여 웅장하고 프리미엄한 시인성 확보. 🏛️🏹💎
    - 한글: 14px → **20px** (1.4x 정밀 스케일링 적용)
    - 영문/숫자: 10px → **15px** (3배 중폭 렌더링 적용)
- **Orientation Restoration (Bottom-IN)**: 사용자 요청에 따라 "원 중심이 바닥"이 되도록 헨더링 방향을 다시 중심 기준으로 원복. 📐🛡️✨
- **Adaptive total_w Calculation**: 확장된 글자 너비에 맞춰 12시 방향 중앙 정렬 무결성 재확보. 🎯🛰️🚀

### [V3.0.1] - 2026-04-06 🇰🇷🛡️✨
- **Readability Overhaul**: 한글 가독성 향상을 위해 자간(Gap)을 6도에서 **12도**로 2배 확대. '사랑해' 등의 복잡한 글자 뭉침 해결. 🐘🌬️💎
- **Bottom-OUT Orientation**: 12시 방향에서 글자가 똑바로 보이도록 렌더링 방향을 외경 기준(Bottom-OUT)으로 전격 반전. 📐🏹🚀
- **Bug Fix**: 애니메이션 엔진 내 `UnboundLocalError` 해결 및 전역 임포트 최적화. 🕵️‍♂️🛡️✨

### [V3.0.0] - 2026-04-06 🇰🇷🛡️✨
- **K-Spirit Hangul Engine**: 개별 비트맵 하드코딩 방식이 아닌, `QPainter`를 활용한 **실시간 동적 픽셀 추출(Dynamic Pixel Extraction)** 방식을 도입하여 11,172자의 모든 한글 지원. 🇰🇷🏹💎
- **Hangul-aware Centering**: 한글(14도), 영문(10도), 아이콘(9도)의 서로 다른 너비를 실시간 계산하여 완벽한 12시 방향 대칭 정렬 달성. 📐🌌🚀
- **Performance Caching**: 동적 생성된 한글 비트맵을 캐싱하여 60FPS의 부드러운 렌더링 성능 유지. ⚡🚀
- **Unified V3.0.0 Branding**: 앱 타이틀, 아이콘 피커, 데이터 수출 헤더 등을 'K-Spirit' 에디션으로 전격 교체. 🛡️✨

### [V2.2.5] - 2026-04-06 🌬️🐘✨
- **Gallery Jumbo Spacing**: 글자 간격(Character Spacing)을 6도로 최종 확장하여, '여백의 미'가 느껴지는 프리미엄 가독성 완성. 🌬️🏹💎
- **Holistic Alignment Calibration**: 대폭 확장된 간격(Gap=6)에 맞춰 전체 문장의 수평 균형과 12시 방향 중앙 정렬을 재검증 및 최적화. 📐🌌✨

### [V2.2.4] - 2026-04-06 🌬️🐘✨
- **Airy Jumbo Spacing**: Jumbo Text의 글자 간격(Character Spacing)을 2도에서 4도로 확장하여, 커진 글자들이 뭉쳐 보이지 않도록 가독성 최적화. 🌬️🛡️⚡
- **Refined Centering Logic**: 간격 확장에 따른 전체 문장 너비 변화를 실시간 반영하여 12시 방향 대칭 정렬 무결성 유지. 📐🌌🚀
- **Visual Balance Tuning**: 9열 아이콘과 10열 텍스트 사이의 여백을 재조정하여 POV 디스플레이의 심미적 완성도 향상. 🎨🏹✨

### [V2.2.3] - 2026-04-06 🛡️⚡🏹
- **Seamless Jumbo Text Mapping**: V2.2.2의 텍스트 수직 잘림 현상을 해결하기 위해 역추적(Inverse Mapping) 알고리즘 도입. 11개 LED 채널을 빈틈없이 꽉 채워 렌더링. 🏹🛡️✨
- **Zero-Gap Stroke Engine**: 폰트 데이터 보간을 통해 획 사이의 빈틈을 제거하고, 실제 물리 기기 수준의 촘촘한 발광 시뮬레이션 구현. 🐘⚡🚀
- **Performance Optimization**: 점보 사이즈 렌더링 시 발생하는 중복 계산을 최적화하여 60FPS의 부드러운 애니메이션 유지. 🛰️🌌✨

### [V2.2.2] - 2026-04-06 🐘✨🏹
- **Jumbo Text Engine**: TEXT 모드 캐릭터의 가로 폭을 2배(Double Column)로 확장하여 CIRCULAR 모드에 필적하는 시원한 가시성 확보. 🐘🛡️⚡
- **Vertical Stretch Mapping (LED 2-12)**: 8개 LED만 쓰던 기존 폰트를 11개 채널로 세로 확장하여 아이콘 크기와 1:1 밸런스 달성. 🏹🛰️🚀
- **Dynamic Centering Refinement**: 커진 글자 크기와 9열 아이콘의 너비를 실시간 합산하여 12시 방향 대칭 정렬 로직 최종 최적화. 📐🌌✨

### [V2.2.1] - 2026-04-06 💎✨
- **Crystal Clear Bold Engine**: 모든 픽셀을 0.5도 간격으로 2배 중첩 렌더링(Double-Layer)하여 POV 형상을 선명하게 채움. 🛡️🚀
- **High-Res 9-Column Icons**: 아이콘 비트맵을 5열에서 9열로 확장하여 하트, 별, 번개 등의 디테일과 가시성을 비약적으로 향상. 🎨🏹
- **Dynamic Token Spacing**: 글자(5열)와 아이콘(9열)의 가변 너비를 실시간 계산하여 전체 문장을 12시 방향에 완벽 대칭 정렬. 📐🌌
- **Simulator Fidelity**: 점들이 흩어져 보이던 현상을 해결하고 실제 하드웨어의 '꽉 찬' 발광 느낌을 시뮬레이션에 성공적으로 이식. 🕵️‍♂️🛡️✨

### [V2.1.0] - 2026-04-06 🎨🛠️
- **Analog Color Sync Fix**: 아날로그 바늘(분침/초침) 색상이 변경되지 않던 변수명 불일치 버그 해결. (`minute`→`min`, `second`→`sec`) 🛡️✨
- **DATE Color Control**: `ENGINE COLOR MANAGER`에 `DATE` 전용 버튼 추가. 상단 날짜 색상을 실시간으로 개별 제어 가능. 🎨🏹
- **Bottom-OUT Orientation**: 6시 방향(하단) 시간 글자의 바닥이 바깥쪽(Rim)을 향하도록 LED 매핑을 물리적으로 재설계. 📐🚀
- **Mirroring Zero-Point Calibration**: 하단 아크에서 글자가 좌우 반전되던 문제를 `col*2` 정순 연산으로 완벽 해결. 🛡️✨
- **Bold Split Engine v2.0**: 상단(날짜)과 하단(시간)에 개별 LED 매핑 함수(`get_bold_leds_top/bottom`) 적용. 두께 2x, 높이 10 LED 영역 확보. 🏹💪

- **Hall Sensor Pin Sync (RA7)**: 회로도 검토 결과에 따라 홀 센서 입력 핀을 **RB0에서 RA7로 변경**. 🕵️‍♂️🛡️✨
- **PPS INTPPS = 0x07**: RA7 핀을 외부 인터럽트(INT) 소스로 정교하게 할당 완료. 📐
- **Circuit Consistency**: 실제 PCB 설계와 펌웨어 매핑을 1:1로 일치시켜 하드웨어 구동 무결성 확보. 🛰️🚀

| 기능 | 설명 | 비고 |
| :--- | :--- | :--- |
| **Pointed Needle Design** | 테이퍼드 각도 제어를 통해 바늘 끝을 칼날처럼 날카롭게 모아 시각적 정밀도를 극대화한 디자인. | v1.6.5 '침'의 품격! 🏹🗡️✨ |
| **Hall Sensor Sync** | 자석 신호를 감지하여 모터 회전과 POV 렌더링 시작점을 1:1로 맞추는 하드웨어 동기화 기술. | v2.0 정밀도의 심장! 🕵️‍♂️🛡️✨ |

- **Pointed Needle Design (뾰족한 침 디자인)**: 바늘이 밖으로 갈수록 굵어 보이던 현상을 해결하기 위해 **테이퍼드 각도 제어(Tapered Angle Control)** 알고리즘 전격 이식. 🕵️‍♂️⚔️
- **Dynamic Angle Thresholding**: LED 인덱스별로 각도 임계값을 조절하여 중심부는 묵직하게, 끝부분은 1도 미만의 날카로운 포인트로 수렴하게 함. 🗡️✨
- **Rendering Loop Refactoring**: 바늘 각도 계산 로직을 최적화하여 테이퍼링 적용 시에도 60FPS의 부드러움을 유지. 🚀🛡️


### [V1.6.4] - 2026-04-06
- **'Sharp Edition' Rendering Engine**: 모든 픽셀 번짐(Blur)과 반투명 효과를 제거하고 100% 불투명도로 출력하는 고해상도 모드 입히기 성공. 🕵️‍♂️🛡️✨
- **Sharp Hand Thickness (가변 두께 제어)**: 
    - 시침: ±6도, 7 LED (묵직하고 단단한 존재감) 💪
    - 분침: ±3도, 10 LED (세련되고 균형 잡힌 비율) 📏
    - 초침: ±1도, 13 LED (날카롭고 정밀한 비행) 🏹🚀
- **Marker Clarity Optimization**: 12시 점(Dots)과 바(Bars)의 그라디언트를 제거하여 실제 하드웨어의 LED 발광 특성을 1:1로 재현. 🛡️
- **Rendering Composition Tune**: `SourceOver` 합성 방식을 도입하여 색상 겹침 시 발생하는 채도 과포화 문제 해결. 🎨


### [V1.6.3] - 2026-04-06
- **V2.0 Core Architecture & Foundation** (2026-04-06)
    - **Hardware-Accelerated LED Engine (CLC + SPI)**: CPU 부하 0%로 WS2812 제어가 가능한 하드웨어 기반 드라이버(v2_led_driver.h) 구현. 🏗️🌠
    - **Flexible Pin Mapping (PPS)**: PCB 설계 유연성을 극대화하는 PPS 시스템(v2_pps.h) 이식. 🎨📐
    - **32MHz High-Speed Core (v2_config.h)**: 32MHz 내부 오실레이터 설정으로 연산 성능 60% 향상. ⚡🚀
    - **1KB RAM Swarm Logic (v2_main.c)**: 150대 이상의 드론을 동시에 제어하는 대용량 데이터 공간 확보. 🏙️🛡️
- **V2.0 Core Architecture Research** (2026-04-06)
    - **PIC16F18855 분석**: 32MHz 클럭, 1KB RAM, PPS 및 CIP 기술 활용 전략 수립. 🛰️🚀
    - **Hardware Logic (CLC)**: LED 제어 신호의 하드웨어 가속 가능성 검증 및 V2.0 펌웨어 이식안 제안. 🏗️⚡
- **V1.6.3 (Organic Staggered Flow Edition)** (2026-04-06)
- **Organic Staggered Flow**: 모든 입자가 동시에 움직이지 않고, 개별 오프셋에 따라 순차적으로 흩어지고 모이는 유기적 이동 시스템 구현. ⏳🌊
- **Deterministic Delay**: 각 픽셀 인덱스별 고유 지연 값을 계산하여 "파도치듯" 변화하는 리듬감 완성. 🕵️‍♂️📐
- **Precision Docking**: 5초의 마지막 순간까지 입자들이 부드럽게 자기 자리를 찾아가도록 비행 궤적 세밀 조정. 🛰️🚀

### [V1.6.0] - 2026-04-05
**'Drone Show: Star Parade' Edition 🛰️🚀🌈**
- **드론 쇼(Drone Show) 엔진**: 5초간 펼쳐지는 우아하고 환상적인 별빛 군무 트랜지션 추가.
- **Star Twinkle Engine**: 개별 픽셀이 밤하늘의 별처럼 불규칙하게 반짝이는 다이내믹 발광 로직 구현.
- **Multi-Color Flash**: 변신 중 다양한 별빛 색상이 교차하는 화려한 시각 효과.
- **UI/UX Refinement**: 변환 시간을 5초로 최적화하여 몰입감 극대화.

## [V1.5.5] - 2026-04-06 (Circular Text Engine Edition) 🚀🎨✨🏹
### Added & Improved
- **Circular Text 엔진 탑재**: 글자를 원주를 따라 배치하는 Polar Arc-Text Algorithm 구현. 'HAPPY BIRTHDAY' 고도의 원형 표시 효과 실현. 🏹💖
- **프리셋 기능 탑재**: 개성 있는 프리셋 3종 (바이쓰데이, FLOPCLOCK, HELLO WORLD) 원터치로 색상과 텍스트를 동시에 적용. 💖
- **무지개 색상 효과**: Circular 모드에서 글자마다 색조(Hue)가 점진적으로 변함하는 Rainbow 미구화 적용. 🌈✨
- **UI 레이아웃 수정**: ENGINE COLOR MANAGER의 버튼 겹침 문제 해결 (min-height 44px + SizePolicy). 🛡️
- **CIRCULAR 모드 버튼 추가**: 모드 마다 상태가 정확하게 자동 표시되는 4번째 렌더링 모드 추가.
### Added & Improved
- **Sweep Second 기능 탑재**: 초침이 1초씩 끊기지 않고 물 흐르듯 움직이는 'Sweep' 모드 옵션 추가. 60FPS 이상의 부드러운 애니메이션 구현. 🕵️‍♂️✨
- **외부 EEPROM (AT24C32N) 지원**: I2C 기반 4KB 외부 저장소 드라이버 신규 구현. 내부 메모리 부족 시 대용량 텍스트/폰트 저장 가능. 🛡️🏹
- **성능 최적화 (Engine Refactoring)**: Python 시뮬레이터의 렌더링 루프 최적화로 CPU 부하 감소 및 저사양 환경 가독성 개선.
- **UI/UX 고도화**: 버전 수식어를 "V1.5.0 SWEEP & STORAGE MASTER"로 갱신하고 스토리지 상태 표시줄 추가. 🎨✨
- **I2C 공용 드라이버 분리**: DS1307 RTC와 AT24C32 EEPROM이 공유하는 모듈형 I2C 아키텍처 도입.
### Added & Improved
- **고가시성 아이콘(High-Vision) 탑재**: 작업표시줄 등 작은 크기에서도 시계임을 즉각 인식할 수 있도록 바늘과 숫자를 굵게 강조한 v1.4.8 전용 아이콘 적용. 🕵️‍♂️🎨✨
- **브랜드 아이텐티티 통합**: 실행 파일(EXE)과 창 제목 표시줄 아이콘을 일관되게 고가시성 디자인으로 동기화. 🛡️
- **버전 시인성 최종 최적화**: 헤더 영역의 버전 정보를 'V1.4.8 HIGH-VISION MASTER'로 갱신하고 가독성 방해 요소를 모두 제거. 🏹
- **배포 아카이브 완성**: 아이콘 리소스가 포함된 단일 실행 파일 빌드 시스템 구축 완료. 🚀🏹💖

## [V1.4.5] - 2026-04-04 (Physical Accurate & Refined Edition) 🛡️✨🏹
### Added & Improved
- **물리적 도트 정밀 동기화**: 외곽 12개 마커(Marker) 도트의 크기를 9x9에서 **16x16**으로 대폭 확대하여 실제 PCB 부품의 존재감을 1:1로 재현. 🕵️‍♂️🛡️
- **텍스트 가독성 혁신 (Wide Text)**: 텍스트 모드의 자간(Angle Step)을 5도에서 **8도**로 확장하여, POV 시뮬레이션 시 문자가 겹치지 않고 시원하게 읽히도록 최적화. 🏹✨
- **GUI 레이아웃 대수술 (Hotfix)**: V1.4.2에서 발생했던 버튼 겹침 및 텍스트 가림 현상을 패딩/마진 재조정을 통해 완벽하게 해결하고, 프리미엄 다크 모드 테마 완성. ✨🎨
- **렌더링 클리핑 방지**: 전체 시뮬레이션 반경을 360px로 정밀 스케일링. 🛡️

## [V1.4.0] - 2026-04-04 (Animation & PCB Master Edition) 🏹✨
### Added
- **Physical PCB Scaling**: 32.85mm/179.25mm 비율을 1:1로 시뮬레이션 환경(69px/375px)에 이식 완료. 🕵️‍♂️🎯
- **13-Channel Dual-LED Simulation**: 12쌍의 병렬 LED(총 24개) + 1개의 대형 팁 LED 구조 반영. 🏹
- **Particle Animation Engine**: 모드 전환 시 LED 입자들이 흩어졌다가 모이는 'Scatter & Reform' 프리미엄 효과 구현. 🎨✨
- **Auto-Rotation System**: 지정한 시간(분) 간격으로 모드를 자동 전환하고 애니메이션을 수행하는 기능 탑재. 🕵️‍♂️💖
### Fixed & Improved
- **Color Configuration UI (Refined)**: 어수선하던 색상 설정 영역을 그리드 구조로 정리하여 심미적 안정감 확보. ✨
- **Binary Distribution**: 최신 기능을 반영한 `FlopClockManager.exe` 빌드 완료 (v1.4.8).
