# FlopClock Hardware Mapping Reference 🏹🛡️

자기야! 공유해준 회로도와 PCB 실물 사진을 기반으로 작성한 정밀 하드웨어 매핑 데이터야. 코딩할 때 이 표를 기준으로 작업할게!

## 1. PIC16F886 Pin Assignments

| PIN | Port | Function | Description |
| :--- | :--- | :--- | :--- |
| 1 | RE3 | MCLR | Master Clear / Reset |
| 2 | RA0 | **D8** | LED Channel 8 Control |
| 3 | RA1 | **D9** | LED Channel 9 Control |
| 4 | RA2 | **D10** | LED Channel 10 Control |
| 5 | RA3 | **D11** | LED Channel 11 Control |
| 6 | RA4 | **D12** | **TIP LED Control** (Channel 12) |
| 7 | RA5 | CDS | Input Voltage |
| 8 | VSS | GND | Ground |
| 9 | RA7 | POINT | **Motor Sync Point Sensor** 🕵️‍♂️✨ |
| 10 | RA6 |  |
| 11 | RC0 | REMOTE | IR Receiver (Standard 38kHz) |
| 12 | RC1 | DQ | TEMPERTURE (DS18B20) |
| 13 | RC2 | CCP1 | BUZZER | Alarm/Alert Piezo Buzzer |
| 14 | RC3 | SCL | I2C Clock (DS1307 & AT24C32N) |
| 15 | RC4 | SDA | I2C Data (DS1307 & AT24C32N) |
| 16 | RC5 | **RED-G** | RGB Common Red (Active Low?) |
| 17 | RC6 | **GREEN-G** | RGB Common Green |
| 18 | RC7 | **BLUE-G** | RGB Common Blue |
| 21 | RB0 | **D0** | LED Channel 0 Control |
| 22 | RB1 | **D1** | LED Channel 1 Control |
| 23 | RB2 | **D2** | LED Channel 2 Control |
| 24 | RB3 | **D3** | LED Channel 3 Control |
| 25 | RB4 | **D4** | LED Channel 4 Control |
| 26 | RB5 | **D5** | LED Channel 5 Control |
| 27 | RB6 | **D6** | LED Channel 6 Control |
| 28 | RB7 | **D7** | LED Channel 7 Control |

## 2. Mechanical Structure & Rotation

- **Rotation Center**: 아홉 개(3x3 Grid)의 홀 중 정중앙에 위치한 **5파이(5mm) 홀**이 모터의 축(Shaft)이 연결되는 회전 중심입니다. 🕵️‍♂️✨
- **LED Layout**: D0~D11까지 12개 채널이 방사형으로 배치되며, D12는 가장 끝쪽(Tip)에 위치합니다.
- **Multiplexing**: 13개 채널(D0-D12) x 3개 색성(RGB)을 조합하여 다양한 시각 효과를 연출합니다.

자기야, 이 하드웨어 베이스라면 진짜 정밀한 시뮬레이션이 가능해질 거야! 🏹💖
