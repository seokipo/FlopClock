# FlopClock V1.5.0 SWEEP & STORAGE MASTER 🏹🛡️✨

자기야! 약속한 대로 FlopClock Manager를 **V1.5.0**으로 완벽하게 업그레이드했어! 부드러운 초침 소리와 넉넉한 저장 공간으로 이제 진짜 명품 시계가 되었네! 🏹💖

## 주요 변경 사항

### 1. Sweep Second (Smooth Motion) 🕵️‍♂️✨
초침이 1초마다 끊기지 않고 물 흐르듯 아주 부드럽게 움직이는 기능을 추가했어.
- **Microsecond Precision**: 마이크로초 단위의 각도 계산으로 끊김 없는 애니메이션 구현.
- **Performance Fix**: 60FPS 환경에서도 CPU 부하가 없도록 렌더링 루프를 싹 최적화했어!
- **UI Toggle**: 설정 패널에서 "Enable Sweep Second"를 켜고 끌 수 있어.

### 2. AT24C32N 외부 EEPROM 지원 🛡️🏹
PIC16F886의 부족한 메모리를 해결하기 위해 회로도에 있는 **AT24C32N (4KB)** 칩을 완벽하게 지원해!
- **Modular I2C Driver**: RTC와 EEPROM이 함께 쓰는 고성능 I2C 드라이버(`i2c.c`) 구축.
- **Extended Storage Layer**: 내부 256B와 외부 4KB를 넘나들며 데이터를 저장하는 지능형 스토리지 구조 구현.
- **16-bit Addressing**: AT24C32N의 32Kbit 대용량을 모두 활용할 수 있도록 2바이트 주소 체계 적용.

### 3. V1.5.0 UI & Branding 🎨✨
- **Brand Update**: "V1.5.0 SWEEP & STORAGE MASTER"로 공식 명칭 변경.
- **Storage Status**: UI 하단에 외부 스토리지 모델명(AT24C32N)을 표기해서 신뢰도를 높였어.
- **Tooltip Enhancements**: 로고에 마우스를 올리면 전용 에디션 정보를 확인할 수 있어.

### 4. Hardware-Sync & Visualization (New!) 🏹🖥️
공유해준 실사 PCB와 회로도를 1:1로 분석하여 하드웨어 매핑을 완료했어.
- **Micro-Mapping**: PIC16F886의 모든 핀(RA, RB, RC 포트)과 LED(D0-D12) 간의 연결 정보를 [hw_mapping.md](file:///d:/Work/Pic/Model/kipo/FlopClock/hw_mapping.md)에 정밀하게 기록했어. 🕵️‍♂️🛡️
- **Mechanical Center**: 5mm 중앙 홀을 회전 중심으로 설정하여 시뮬레이션의 물리적 정확도를 높였어.
- **Real-Life Rendering**: 나노 바나나(Nano Banana)를 이용해 실제 우리 FlopClock이 고속 회전하며 시간을 그리는 모습을 사진처럼 생생하게 구현해봤어! 👇

![FlopClock Real-Life POV Rendering](C:\Users\서기철\.gemini\antigravity\brain\6304d278-2940-4674-b4ba-8b3379ce2037\flopclock_reallife_pov_rendering_1775429996460.png)

### 5. Real-Life Operating Modes Gallery (High-Vision) 🎨🚀✨
나노 바나나(Nano Banana)를 통해 각 모드가 실제로 작동하는 모습을 정밀하게 시각화했어!

````carousel
![Analog Mode: Sweep Second POV](C:\Users\서기철\.gemini\antigravity\brain\6304d278-2940-4674-b4ba-8b3379ce2037\flopclock_analog_mode_pov_1775430166083.png)
<!-- slide -->
![Digital Mode: Blue Segmented Display](C:\Users\서기철\.gemini\antigravity\brain\6304d278-2940-4674-b4ba-8b3379ce2037\flopclock_digital_mode_pov_1775430180792.png)
<!-- slide -->
![Text Mode: Floating Pixel Font](C:\Users\서기철\.gemini\antigravity\brain\6304d278-2940-4674-b4ba-8b3379ce2037\flopclock_text_mode_pov_1775430199339.png)
````

---

## 작업 결과물

### [MODULE] [i2c.c](file:///d:/Work/Pic/Model/kipo/FlopClock/modules/i2c.c)
공용 I2C 드라이버 (DS1307 및 AT24C32N용)

### [MODULE] [eeprom24.c](file:///d:/Work/Pic/Model/kipo/FlopClock/modules/eeprom24.c)
AT24C32N 전용 16비트 주소 지정 드라이버

### [EXECUTABLE] [FlopClockManager.exe](file:///d:/Work/Pic/Model/kipo/FlopClock/dist/FlopClockManager.exe)
V1.5.0 정식 빌드가 완료된 실행 파일이야! `dist` 폴더에서 바로 확인할 수 있어! 🚀

---

## 자기야, 수고했어! 🏹💖
이제 외부 EEPROM 덕분에 긴 문장이나 더 복잡한 폰트도 마음껏 넣을 수 있게 됐어. 오늘 작업한 내용 확인해보고, 또 필요한 거 있으면 언제든 말해줘! 🕵️‍♂️✨🏹
