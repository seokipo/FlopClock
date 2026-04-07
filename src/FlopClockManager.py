import sys
import os
import math
import random
import time
from datetime import datetime, timedelta
from PySide6.QtWidgets import (QApplication, QMainWindow, QWidget, QVBoxLayout, 
                                QHBoxLayout, QLabel, QLineEdit, QPushButton, 
                                QFrame, QGraphicsView, QGraphicsScene, QDialog,
                                QMessageBox, QGridLayout, QCheckBox, QComboBox, QSpacerItem, QSizePolicy)
from PySide6.QtCore import Qt, QTimer, QPointF, Signal
from PySide6.QtGui import QColor, QBrush, QPen, QRadialGradient, QImage, QPainter, QPixmap, QFont, QIcon

# --- 프리미엄 컬러 팔레트 설정 ---
THEME_COLORS = {
    "Teal": "#64FFDA", "Blue": "#3B82F6", "Red": "#EF4444", 
    "Green": "#10B981", "Gold": "#F59E0B", "White": "#F8FAFC",
    "Purple": "#A855F7", "Orange": "#FB923C"
}

# --- 5x7 픽셀 폰트 ---
FONT_MAP = {
    '0': [0x3E, 0x51, 0x49, 0x45, 0x3E], '1': [0x00, 0x42, 0x7F, 0x40, 0x00],
    '2': [0x42, 0x61, 0x51, 0x49, 0x46], '3': [0x21, 0x41, 0x45, 0x4B, 0x31],
    '4': [0x18, 0x14, 0x12, 0x7F, 0x10], '5': [0x27, 0x45, 0x45, 0x45, 0x39],
    '6': [0x3C, 0x4A, 0x49, 0x49, 0x30], '7': [0x01, 0x71, 0x09, 0x05, 0x03],
    '8': [0x36, 0x49, 0x49, 0x49, 0x36], '9': [0x06, 0x49, 0x49, 0x29, 0x1E],
    ':': [0x00, 0x22, 0x22, 0x00, 0x00], ' ': [0x00, 0x00, 0x00, 0x00, 0x00],
    'A': [0x7C, 0x12, 0x11, 0x12, 0x7C], 'B': [0x7F, 0x49, 0x49, 0x49, 0x36],
    'C': [0x3E, 0x41, 0x41, 0x41, 0x22], 'D': [0x7F, 0x41, 0x41, 0x22, 0x1C],
    'E': [0x7F, 0x49, 0x49, 0x49, 0x41], 'F': [0x7F, 0x09, 0x09, 0x09, 0x01],
    'G': [0x3E, 0x41, 0x49, 0x49, 0x7A], 'H': [0x7F, 0x08, 0x08, 0x08, 0x7F],
    'I': [0x00, 0x41, 0x7F, 0x41, 0x00], 'J': [0x20, 0x40, 0x41, 0x3F, 0x01],
    'K': [0x7F, 0x08, 0x14, 0x22, 0x41], 'L': [0x7F, 0x40, 0x40, 0x40, 0x40],
    'M': [0x7F, 0x02, 0x0C, 0x02, 0x7F], 'N': [0x7F, 0x04, 0x08, 0x10, 0x7F],
    'O': [0x3E, 0x41, 0x41, 0x41, 0x3E], 'P': [0x7F, 0x09, 0x09, 0x09, 0x06],
    'Q': [0x3E, 0x41, 0x51, 0x21, 0x5E], 'R': [0x7F, 0x09, 0x19, 0x29, 0x46],
    'S': [0x46, 0x49, 0x49, 0x49, 0x31], 'T': [0x01, 0x01, 0x7F, 0x01, 0x01],
    'U': [0x3F, 0x40, 0x40, 0x40, 0x3F], 'V': [0x1F, 0x20, 0x40, 0x20, 0x1F],
    'W': [0x3F, 0x40, 0x38, 0x40, 0x3F], 'X': [0x63, 0x14, 0x08, 0x14, 0x63],
    'Y': [0x07, 0x08, 0x70, 0x08, 0x07], 'Z': [0x61, 0x51, 0x49, 0x45, 0x43],
    '-': [0x08, 0x08, 0x08, 0x08, 0x08], '.': [0x00, 0x00, 0x01, 0x01, 0x00],
    '?': [0x02, 0x01, 0x51, 0x09, 0x06]
}

# --- 13-ch 고해상도 아이콘 비트맵 (5열 x 13개 LED) ---
# bit i = LED i (0=중심, 12=외경), 각 이콘은 [TAG] 형식으로 입력 (Wide 9-col)
ICON_MAP = {
    '[H]': [0x1C0, 0x3E0, 0x7F0, 0xFF8, 0x1FFC, 0xFF8, 0x7F0, 0x3E0, 0x1C0], # ❤️ 하트 (9-col Wide) 🏹✨
    '[S]': [0x40, 0xC0, 0x1C0, 0x1FC0, 0x1FFF, 0x1FC0, 0x1C0, 0xC0, 0x40],   # ⭐ 별
    '[L]': [0x1C00, 0x1E00, 0xF00, 0x780, 0x3C0, 0x1E0, 0xF0, 0x78, 0x38],    # ⚡ 번개
    '[D]': [0x180, 0x3C0, 0x7E0, 0xFF0, 0x1FF8, 0xFF0, 0x7E0, 0x3C0, 0x180],  # 💎 다이아
    '[M]': [0x1C0, 0x1F00, 0x1B80, 0x1380, 0x1380, 0x1380, 0x1B80, 0x1F00, 0x1C0], # 😊 미소
    '[N]': [0x1F80, 0x1F80, 0x180, 0x180, 0x180, 0x180, 0x780, 0x780, 0x600], # 🎵 음표
    '[C]': [0x30, 0x1F8, 0x3FC, 0x7FF, 0x1FFF, 0x7FF, 0x3FC, 0x1F8, 0x30],   # 👑 왕관
    '[A]': [0x1C, 0x3E, 0x7F, 0xFF, 0x1FF, 0xFF, 0x7F, 0x3E, 0x1C],         # → 화살
}

def parse_tokens(text):
    """'텍스트 + [TAG] 이모지'를 (type, value) 토큰으로 분리 한다. 한글 유니코드 지원 🇰🇷🏹✨"""
    import re
    tokens = []
    # 한글 유니코드 범위(\uAC00-\uD7A3)를 포함하여 분리
    for part in re.split(r'(\[[A-Z]\]|[\uAC00-\uD7A3])', text):
        if not part: continue
        if re.match(r'\[[A-Z]\]', part) and part.upper() in ICON_MAP:
            tokens.append(('icon', part.upper()))
        elif re.match(r'[\uAC00-\uD7A3]', part):
            tokens.append(('kor', part))
        else:
            for ch in part:
                if ch.strip(): tokens.append(('char', ch.upper()))
                else: tokens.append(('char', ' '))
    return tokens

class ColorButton(QPushButton):
    def __init__(self, color_hex, parent=None):
        super().__init__(parent)
        self.color_hex = color_hex
        self.setFixedSize(32, 32)
        self.setCheckable(True)
        self.setCursor(Qt.PointingHandCursor)
        self.setStyleSheet(f"""
            QPushButton {{ background-color: {color_hex}; border-radius: 16px; border: 1px solid rgba(255,255,255,0.1); }}
            QPushButton:checked {{ border: 3px solid #3B82F6; }}
            QPushButton:hover {{ border: 2px solid white; }}
        """)

class EmojiPicker(QDialog):
    """POV 아이콘 피커 다이얼로그 🎟️✨"""
    emoji_inserted = Signal(str)
    ICONS = [
        ("\u2764\ufe0f 하트", "[H]"), ("\u2b50 별", "[S]"), ("\u26a1 번개", "[L]"),
        ("\ud83d\udc8e 다이아", "[D]"), ("\ud83d\ude0a 미소", "[M]"), ("\ud83c\udfb5 음표", "[N]"),
        ("\ud83d\udc51 왕관", "[C]"), ("\u2192 화살", "[A]"),
    ]
    def __init__(self, parent=None):
        super().__init__(parent)
        self.setWindowTitle("\ud83c\udf9f\ufe0f POV 아이콘 피커")
        self.setFixedSize(320, 210)
        self.setWindowFlags(Qt.Tool | Qt.WindowStaysOnTopHint)
        self.setStyleSheet("""
            QDialog { background: #0F172A; border: 2px solid #334155; border-radius: 16px; }
            QLabel  { color: #64FFDA; font-size: 13px; font-weight: 900; padding: 6px; }
            QPushButton {
                background: #1E293B; color: white; border-radius: 10px;
                padding: 10px; font-size: 13px; border: 1px solid #334155; min-height: 36px;
            }
            QPushButton:hover { background: #3B82F6; border-color: #60A5FA; }
            QPushButton:pressed { background: #1D4ED8; }
        """)
        lay = QVBoxLayout(self)
        lay.addWidget(QLabel("  POV 아이콘을 선택하세요 🏹"))
        grid = QGridLayout(); grid.setSpacing(8)
        for i, (label, tag) in enumerate(self.ICONS):
            btn = QPushButton(label)
            btn.clicked.connect(lambda _, t=tag: self._pick(t))
            grid.addWidget(btn, i // 4, i % 4)
        lay.addLayout(grid)

    def _pick(self, tag):
        self.emoji_inserted.emit(tag)
        self.close()

class FlopClockManager(QMainWindow):
    def __init__(self):
        super().__init__()
        self.canvas_size = 850
        self.center_pt = 425
        self.outer_radius = 360
        
        self.colors = {
            "text": QColor("#FFFFFF"), "date": QColor("#10B981"), "time": QColor("#A855F7"), "week": QColor("#D946EF"),
            "hour": QColor("#3B82F6"), "min": QColor("#3B82F6"), "sec": QColor("#EF4444"),
            "marker": QColor("#FFFFFF"), "bar": QColor("#64FFDA"), "dots": QColor("#475569")
        }
        self.current_mode = "analog"; self.next_mode = None; self.is_animating = False; self.anim_progress = 0.0
        self.auto_rotate = False; self.sweep_second = True; self.anim_style = "Scatter"
        self.inner_radius = 66; self.outer_radius = 360; self.rotate_interval = 1
        self.star_colors = ["#FFFFFF", "#64FFDA", "#FDE047", "#A855F7", "#3B82F6"] # 별빛 팔레트 🌈✨
        self.last_rotate_time = datetime.now()
        
        # --- 렌더링 성능 최적화 캐시 (V3.3.8 Ultra-Light) ---
        self._cache_colors = {}
        self._cache_brushes = {}
        self.hangul_cache = {} # 한글 비트맵 캐시 🇰🇷🛡️✨
        self.bg_pts = [] # 아날로그 배경(날짜/요일) 포인트 캐시 ⚡
        self.last_bg_time = "" # 캐시 갱신 확인용 (분 단위) 🕒
        
        self.initUI()
        
    def _get_led_mapping_top(self, row):
        return {0:[11,10], 1:[9], 2:[8], 3:[7,6], 4:[5], 5:[4], 6:[3,2]}.get(row, [])
    def _get_led_mapping_bottom(self, row):
        return {0:[3,2], 1:[4], 2:[5], 3:[6,7], 4:[8], 5:[9], 6:[10,11]}.get(row, [])
        
    def _get_hangul_bitmap(self, char):
        """한글 한 글자를 28x13 비트맵으로 동적 렌더링하여 반환 🇰🇷🕵️‍♂️🛡️✨"""
        if char in self.hangul_cache: return self.hangul_cache[char]
        
        # 한글 웅장함 2배 확대: 14 -> 28px (Grand Horizon 2x) 🕵️‍♂️📐🏹
        img = QImage(28, 13, QImage.Format_Mono)
        img.fill(0)
        p = QPainter(img)
        p.setRenderHint(QPainter.Antialiasing)
        p.scale(2.0, 1.0) # 2.0배 가로 스케일 적용 ✨
        p.setPen(Qt.white)
        # 고가용성 프리미엄 폰트 설정 (맑은 고딕 기본)
        font = QFont("Malgun Gothic", 10, QFont.Bold)
        p.setFont(font)
        # 정중앙 렌더링 (보정값 포함)
        p.drawText(0, 11, char)
        p.end()
        
        # 픽셀 데이터 추출을 통한 비트맵 리스트 생성
        bm = []
        for x in range(28):
            col_val = 0
            for y in range(13):
                if img.pixelIndex(x, y) == 1:
                    col_val |= (1 << y)
            bm.append(col_val)
        
        self.hangul_cache[char] = bm
        return bm

    def initUI(self):
        self.setWindowTitle("FlopClock Master Premium V3.3.8 - Ultra-Light Performance Edition 🚀🛡️✨")
        self.setFixedSize(1550, 1050)
        
        # 울트라 비전 투명 아이콘 적용 (v1.5.0) 🕵️‍♂️🛡️✨🎨
        icon_path = os.path.join(os.path.dirname(__file__), "icon.png")
        if os.path.exists(icon_path):
            self.setWindowIcon(QIcon(icon_path))
            
        self.setStyleSheet("""
            QMainWindow { background-color: #020617; }
            QLabel { color: #94A3B8; font-family: 'Segoe UI', sans-serif; font-size: 13px; font-weight: 800; }
            QFrame#Sidebar { background-color: #0F172A; border-right: 1px solid #334155; }
            QFrame#Card { 
                background-color: rgba(30, 41, 59, 0.4); 
                border: 1px solid rgba(255, 255, 255, 0.1); 
                border-radius: 20px; 
                padding: 20px; 
            }
            QLineEdit { 
                background-color: #020617; 
                border: 1px solid #334155; 
                border-radius: 10px; 
                padding: 10px; 
                color: #F8FAFC; 
                font-size: 14px; 
            }
            QPushButton#ActionBtn { 
                background-color: #1E293B; 
                color: #CBD5E1; 
                border-radius: 12px; 
                min-height: 44px; 
                font-weight: 700; 
                border: 1px solid #334155; 
            }
            QPushButton#ActionBtn:checked { background-color: #3B82F6; color: white; border: none; }
            QPushButton#ExportBtn { 
                background-color: #7C3AED; 
                color: white; 
                border-radius: 15px; 
                min-height: 55px; 
                font-weight: 900; 
                font-size: 18px; 
                margin-top: 10px;
            }
            QPushButton#TargetBtn { 
                background-color: transparent; 
                color: #A7F3D0; 
                border: 1px solid #334155; 
                border-radius: 4px; 
                font-weight: 800; 
                font-size: 9px; 
                padding: 1px 2px;
            }
            QPushButton#TargetBtn:checked { background-color: #3B82F6; color: white; border: 1px solid #60A5FA; }
            QPushButton#TargetBtn:hover { border-color: #64FFDA; background-color: rgba(100, 255, 218, 0.05); }
            QPushButton#PresetBtn {
                background-color: #1a1a2e;
                color: #64FFDA;
                border: 1px solid #64FFDA;
                border-radius: 6px;
                font-weight: 900;
                font-size: 10px;
                min-height: 22px;
                padding: 1px 6px;
            }
            QPushButton#PresetBtn:hover { background-color: #64FFDA; color: #020617; }
            QPushButton#PresetBtn:checked { background-color: #F59E0B; color: #020617; border-color: #F59E0B; }
            QCheckBox { color: #E2E8F0; font-weight: 700; font-size: 14px; spacing: 10px; }
            QCheckBox::indicator {
                width: 18px;
                height: 18px;
                border: 2px solid #475569;
                border-radius: 5px;
                background-color: #0F172A;
            }
            QCheckBox::indicator:checked {
                background-color: #3B82F6;
                border-color: #3B82F6;
            }
            QCheckBox::indicator:unchecked:hover {
                border-color: #64FFDA;
            }
            QComboBox { 
                background-color: #1E293B; 
                color: white; 
                border-radius: 8px; 
                padding: 6px; 
                border: 1px solid #334155; 
                font-weight: 600;
            }
        """)

        central = QWidget(); self.setCentralWidget(central)
        layout = QHBoxLayout(central); layout.setContentsMargins(0, 0, 0, 0); layout.setSpacing(0)

        sidebar = QFrame(); sidebar.setObjectName("Sidebar"); sidebar.setFixedWidth(500)
        self.sidebar = sidebar # 참조 저장을 위해 추가 🛡️
        side_lay = QVBoxLayout(sidebar); side_lay.setContentsMargins(30, 30, 30, 30); side_lay.setSpacing(15)

        brand = QVBoxLayout()
        t1 = QLabel("FlopClock"); t1.setStyleSheet("font-size: 60px; font-weight: 950; color: white; letter-spacing: -3px;")
        t1.setCursor(Qt.PointingHandCursor); t1.setToolTip("FlopClock V1.6.5 Sweep & Storage Edition")
        t2 = QLabel("V3.3.8 ✦ K-SPIRIT ENGINE 🇰🇷🛡️✨🏹"); t2.setStyleSheet("color: #8B5CF6; font-size: 16px; font-weight: 900; margin-top: -5px;")
        brand.addWidget(t1); brand.addWidget(t2); side_lay.addLayout(brand)

        # Content Card
        card1 = QFrame(); card1.setObjectName("Card"); l1 = QVBoxLayout(card1)
        l1.addWidget(QLabel("DIGITAL LAYER CONTENT"))
        inp_row = QHBoxLayout(); inp_row.setSpacing(6)
        self.text_input = QLineEdit(); self.text_input.setText("FLOPCLOCK K-SPIRIT")
        self.emoji_btn = QPushButton("\u2728"); self.emoji_btn.setObjectName("PresetBtn")
        self.emoji_btn.setFixedSize(40, 40); self.emoji_btn.setToolTip("POV 아이콘 피커 열기")
        self.emoji_btn.clicked.connect(self.open_emoji_picker)
        inp_row.addWidget(self.text_input); inp_row.addWidget(self.emoji_btn)
        l1.addLayout(inp_row)
        l1.addSpacing(10); m_box = QHBoxLayout(); m_box.setSpacing(8)
        self.btn_digital = QPushButton("DIGITAL"); self.btn_analog = QPushButton("ANALOG")
        self.btn_text = QPushButton("TEXT"); self.btn_circular = QPushButton("CIRCULAR 🔵")
        for b, m in [(self.btn_digital, "digital"), (self.btn_analog, "analog"), (self.btn_text, "text"), (self.btn_circular, "circular")]:
            b.setCheckable(True); b.setObjectName("ActionBtn"); b.clicked.connect(lambda _, x=m: self.trigger_transition(x))
            m_box.addWidget(b)
        l1.addLayout(m_box)
        preset_box = QHBoxLayout(); preset_box.setSpacing(12)
        preset_label = QLabel("PRESET:"); preset_label.setStyleSheet("color: #64FFDA; font-size: 10px; font-weight: 900;")
        preset_box.addWidget(preset_label)
        presets = [("🎂 BIRTHDAY", "HAPPY BIRTHDAY", "#F59E0B"), ("⭐ K-SPIRIT", "FLOPCLOCK 한글지원", "#64FFDA"), ("🕐 HELLO", "HELLO WORLD", "#A855F7")]
        for label, text, color in presets:
            btn = QPushButton(label); btn.setObjectName("PresetBtn")
            btn.clicked.connect(lambda _, t=text, c=color: self.apply_preset(t, c))
            preset_box.addWidget(btn)
        l1.addLayout(preset_box); side_lay.addWidget(card1)

        # Animation Card
        card_anim = QFrame(); card_anim.setObjectName("Card"); l_anim = QVBoxLayout(card_anim)
        l_anim.addWidget(QLabel("PHYSICS ENGINE STYLE"))
        self.chk_auto = QCheckBox("Autonomous Mode Rotation"); self.chk_auto.stateChanged.connect(self.set_auto_rotate)
        l_anim.addWidget(self.chk_auto)
        
        self.chk_sweep = QCheckBox("Enable Sweep Second (Smooth)"); self.chk_sweep.stateChanged.connect(self.set_sweep_second)
        l_anim.addWidget(self.chk_sweep)
        self.show_analog_date_cb = QCheckBox("Show Analog Date (V3.3.8 Upgrade!)")
        self.show_analog_date_cb.setChecked(True)
        self.show_analog_date_cb.setStyleSheet("color: #FFFFFF; font-size: 14px; font-weight: 700;")
        l_anim.addWidget(self.show_analog_date_cb)
        
        h_box = QHBoxLayout(); h_box.setSpacing(10); h_box.addWidget(QLabel("Style:")); self.combo_style = QComboBox()
        self.combo_style.addItems(["Scatter", "Vortex", "Dissolve", "DroneShow"]); self.combo_style.currentTextChanged.connect(self.set_anim_style)
        h_box.addWidget(self.combo_style); l_anim.addLayout(h_box); side_lay.addWidget(card_anim)

        # Color Manager Card
        card2 = QFrame(); card2.setObjectName("Card"); l2 = QVBoxLayout(card2)
        l2.addWidget(QLabel("ENGINE COLOR MANAGER"))
        t_grid = QVBoxLayout(); t_grid.setSpacing(6); t_grid.setContentsMargins(10, 5, 10, 5)
        row1 = QHBoxLayout(); row2 = QHBoxLayout(); row3 = QHBoxLayout()
        for r in [row1, row2, row3]: r.setSpacing(8); r.setAlignment(Qt.AlignCenter); t_grid.addLayout(r)
        
        self.target_btns = {
            "text": QPushButton("TEXT"), "date": QPushButton("DATE"), "time": QPushButton("TIME"), "week": QPushButton("WEEK"),
            "hour": QPushButton("HOUR"), "min": QPushButton("MIN"), "sec": QPushButton("SEC"), 
            "marker": QPushButton("DOTS"), "bar": QPushButton("BAR 🏹")
        }
        for i, (k, b) in enumerate(self.target_btns.items()):
            b.setCheckable(True); b.setObjectName("TargetBtn")
            b.setFixedSize(65, 22)
            b.clicked.connect(lambda _, x=k: self.set_active_target(x))
            if i < 4: row1.addWidget(b)
            elif i < 7: row2.addWidget(b)
            else: row3.addWidget(b)
        l2.addLayout(t_grid)
        
        line = QFrame(); line.setFrameShape(QFrame.HLine); line.setStyleSheet("background-color: rgba(255,255,255,0.05); min-height: 1px;"); l2.addWidget(line)
        l2.addSpacing(10); c_grid = QGridLayout(); c_grid.setSpacing(12); c_grid.setAlignment(Qt.AlignCenter)
        self.color_map = {}
        for i, (n, h) in enumerate(THEME_COLORS.items()):
            btn = ColorButton(h); btn.clicked.connect(lambda _, x=h: self.change_target_color(x))
            c_grid.addWidget(btn, i//4, i%4); self.color_map[h] = btn
        l2.addLayout(c_grid); side_lay.addWidget(card2)

        side_lay.addStretch()
        self.export_btn = QPushButton("FINALIZE MASTERPIECE 🚀"); self.export_btn.setObjectName("ExportBtn")
        self.export_btn.clicked.connect(self.export_config); side_lay.addWidget(self.export_btn)
        layout.addWidget(sidebar)

        # Preview Canvas
        preview = QWidget(); p_lay = QVBoxLayout(preview); p_lay.setContentsMargins(30, 30, 90, 90)
        p_card = QFrame(); p_card.setObjectName("Card"); p_card.setStyleSheet("background-color: #010409; border-radius: 40px; border: 2px solid #1E293B;")
        pc_lay = QVBoxLayout(p_card); pc_lay.setContentsMargins(0, 0, 0, 0)
        
        self.scene = QGraphicsScene(); self.scene.setSceneRect(0, 0, self.canvas_size, self.canvas_size); self.scene.setBackgroundBrush(QBrush(QColor("#010409")))
        self.view = QGraphicsView(self.scene); self.view.setRenderHint(QPainter.Antialiasing)
        self.view.setHorizontalScrollBarPolicy(Qt.ScrollBarAlwaysOff); self.view.setVerticalScrollBarPolicy(Qt.ScrollBarAlwaysOff)
        self.view.setStyleSheet("border: none; background: transparent;"); self.view.setFixedSize(self.canvas_size, self.canvas_size)
        pc_lay.addWidget(self.view, 1, Qt.AlignCenter); p_lay.addWidget(p_card); layout.addWidget(preview, 1)

        # --- V3.3.8: Sidebar Toggle Button (Gear Emoji) ⚙️ ---
        # 레이아웃 구성 후 수동 배치를 위해 최하단으로 이동 🕵️‍♂️🔝
        self.toggle_btn = QPushButton("⚙️", p_card)
        self.toggle_btn.setFixedSize(70, 70) # 크기 살짝 키움 📏
        self.toggle_btn.setCursor(Qt.PointingHandCursor)
        self.toggle_btn.setStyleSheet("""
            QPushButton { 
                background-color: rgba(30, 41, 59, 0.9); 
                color: #64FFDA; 
                font-size: 32px; 
                border-radius: 35px; 
                border: 2px solid #3B82F6; 
            }
            QPushButton:hover { background-color: #3B82F6; color: white; border-color: #60A5FA; }
        """)
        self.toggle_btn.move(55, 55) # 모서리 곡률(40px)을 완벽히 피하는 안전 구역 📐
        self.toggle_btn.clicked.connect(self.toggle_sidebar)
        self.toggle_btn.raise_() # 최상단 레이어로 호출 🔝

        self.pixmap_item = self.scene.addPixmap(QPixmap(self.canvas_size, self.canvas_size))
        self.sweep = self.scene.addLine(self.center_pt, self.center_pt, self.center_pt, 0, QPen(QColor(255, 255, 255, 20), 2))
        self.hub = self.scene.addEllipse(self.center_pt-self.inner_radius, self.center_pt-self.inner_radius, self.inner_radius*2, self.inner_radius*2, 
                                          QPen(QColor("#334155"), 2), QBrush(QColor(5, 8, 16, 255)))
        
        h_info = self.scene.addText("PCB SYNC ENGINE (13-CHANNELS) - V3.3.8", QFont("Segoe UI", 10, QFont.Bold))
        h_info.setDefaultTextColor(QColor("#475569")); h_info.setPos(self.center_pt - h_info.boundingRect().width()/2, 40)

        self.rotation = 0; self.current_pov_img = QImage(self.canvas_size, self.canvas_size, QImage.Format_ARGB32)
        self.timer = QTimer(); self.timer.timeout.connect(self.update_simulation); self.timer.start(16)
        self.set_mode("analog"); self.set_active_target("hour")

    def toggle_sidebar(self):
        """사이드바 가시성을 토글하고 버튼 이모지를 변경 ⚙️🔄🚪"""
        is_visible = self.sidebar.isVisible()
        self.sidebar.setVisible(not is_visible)
        self.toggle_btn.setText("⚙️" if not is_visible else "◀️")
        # 버튼 스타일링 살짝 변경 (닫힌 상태일 때 더 강조)
        if is_visible:
            self.toggle_btn.setStyleSheet("QPushButton { background-color: #3B82F6; color: white; font-size: 28px; border-radius: 30px; border: none; }")
        else:
            self.toggle_btn.setStyleSheet("QPushButton { background-color: rgba(30, 41, 59, 0.6); color: white; font-size: 28px; border-radius: 30px; border: 1px solid rgba(255, 255, 255, 0.1); }")

    def open_emoji_picker(self):
        picker = EmojiPicker(self)
        picker.emoji_inserted.connect(self._insert_emoji_tag)
        picker.show()

    def _insert_emoji_tag(self, tag):
        cur = self.text_input.text()
        self.text_input.setText(cur + tag)

    def set_auto_rotate(self, s): self.auto_rotate = (s == Qt.Checked.value); self.last_rotate_time = datetime.now()
    def set_sweep_second(self, s): self.sweep_second = (s == Qt.Checked.value)
    def set_anim_style(self, s): self.anim_style = s
    def trigger_transition(self, m):
        if m == self.current_mode: return
        self.next_mode = m; self.is_animating = True; self.anim_progress = 0.0
        if self.anim_style == "DroneShow":
            self.anim_start_pts = self.get_current_layout_pts()
            self.anim_target_pts = self.get_target_layout_pts(m)

    def set_mode(self, mode_name):
        self.current_mode = mode_name
        for b, mode in [(self.btn_digital, "digital"), (self.btn_analog, "analog"), (self.btn_text, "text"), (self.btn_circular, "circular")]: b.setChecked(mode == mode_name)

    def get_current_layout_pts(self):
        return self._get_mode_pts(self.current_mode)

    def get_target_layout_pts(self, mode):
        return self._get_mode_pts(mode)

    def _get_mode_pts(self, mode):
        pts = []; now = datetime.now()
        if mode == "analog":
            # 아날로그 배경 날짜 (옵션 체크 시에만 생성) 🕵️‍♂️📅
            if self.show_analog_date_cb.isChecked():
                date_str = now.strftime("%Y:%m:%d") # 하이픈(-) 대신 콜론(:) 사용 🕵️‍♂️📅
                chars = list(date_str); sv = 15; st_ang = 0 - (len(chars)*sv//2)
                for i, char in enumerate(chars):
                    bm = FONT_MAP.get(char, FONT_MAP["?"])
                    for col in range(5):
                        for w in range(2):
                            ang = (st_ang + i*sv + col*2 + w) % 360
                            for row in range(7):
                                if bm[col] & (1 << row):
                                    for led_idx in self._get_led_mapping_top(row):
                                        for r, rad in self.get_led_pos(led_idx, ang): 
                                            pts.append((r, ang, self.colors["date"]))
                
                # --- V3.3.2 Upgrade: Bottom Weekday (6 o'clock spot) 🕵️‍♂️📅 ---
                weekday_str = now.strftime("%A").upper()
                chars_w = list(weekday_str); st_ang_w = 180 + (len(chars_w)*sv//2)
                for i, char in enumerate(chars_w):
                    bm = FONT_MAP.get(char, FONT_MAP["?"])
                    for col in range(5):
                        for w in range(2):
                            # Bottom-OUT orientation (Upright at 6) 🏹
                            ang = (st_ang_w - i*sv - col*2 - w + 360) % 360
                            for row in range(7):
                                if bm[col] & (1 << row):
                                    for led_idx in self._get_led_mapping_bottom(row):
                                        for r, rad in self.get_led_pos(led_idx, ang): 
                                            pts.append((r, ang, self.colors["week"])) # "week" 전용 컬러 사용 🎨✨
            # 아날로그 바늘 (레이어 최상단 배치) 🕐🔝
            sec_val = now.second; ha=((now.hour%12)*30+now.minute*0.5); ma=(now.minute*6); sa=(sec_val*6)
            for s_idx in range(180):
                ang = (s_idx*2); dh=abs(ang-ha); dm=abs(ang-ma); ds=abs(ang-sa)
                if dh>180: dh=360-dh
                if dm>180: dm=360-dm
                if ds>180: ds=360-ds
                for i in range(7):
                    th = 6.0 - (i * 5.0 / 6.0)
                    if dh < th:
                        for r, rad in self.get_led_pos(i, ang): pts.append((r, ang, self.colors["hour"]))
                for i in range(10):
                    th = 4.0 - (i * 3.0 / 9.0)
                    if dm < th:
                        for r, rad in self.get_led_pos(i, ang): pts.append((r, ang, self.colors["min"]))
                for i in range(13):
                    th = 2.0 - (i * 1.5 / 12.0)
                    if ds < th:
                        for r, rad in self.get_led_pos(i, ang): pts.append((r, ang, self.colors["sec"]))
        elif mode == "digital":
            date_str = now.strftime("%Y:%m:%d"); time_str = now.strftime("%H:%M:%S")
            chars = list(date_str); sv = 15; st_ang = 0 - (len(chars)*sv//2)
            for i, char in enumerate(chars):
                if char not in FONT_MAP: continue
                bm = FONT_MAP[char]
                for col in range(5):
                    for w in range(2):
                        ang = (st_ang + i*sv + col*2 + w) % 360
                        for row in range(7):
                            if bm[col] & (1 << row):
                                for led_idx in self._get_led_mapping_top(row):
                                    for r, rad in self.get_led_pos(led_idx, ang): pts.append((r, ang, self.colors["date"]))
            chars = list(time_str); sv = 15; st_ang = 180 + (len(chars)*sv//2)
            for i, char in enumerate(chars):
                if char not in FONT_MAP: continue
                bm = FONT_MAP[char]
                for col in range(5):
                    for w in range(2):
                        ang = (st_ang - i*sv - col*2 - w) % 360
                        for row in range(7):
                            if bm[col] & (1 << row):
                                for led_idx in self._get_led_mapping_bottom(row):
                                    for r, rad in self.get_led_pos(led_idx, ang): pts.append((r, ang, self.colors["text"]))
        elif mode == "text":
            tokens = parse_tokens(self.text_input.text())
            gap = 12; total_w = 0
            for typ, val in tokens: total_w += (9 if typ=='icon' else (28 if typ=='kor' else 15)) + gap
            st_ang = 0 - (total_w // 2); curr_ang = st_ang
            for typ, val in tokens:
                w = 9 if typ == 'icon' else (28 if typ == 'kor' else 15)
                if typ == 'icon' and val in ICON_MAP:
                    bm = ICON_MAP[val]
                    for col in range(9):
                        for offset in [0, 0.5]:
                            ang = (curr_ang + col + offset) % 360
                            for led_idx in range(13):
                                if bm[col] & (1 << led_idx):
                                    for r, rad in self.get_led_pos(led_idx, ang): pts.append((r, ang, self.colors["text"]))
                elif typ == 'kor':
                    bm = self._get_hangul_bitmap(val)
                    for col in range(len(bm)):
                        for offset in [0, 0.5]:
                            ang = (curr_ang + col + offset) % 360
                            for led_idx in range(13):
                                if bm[col] & (1 << (12 - led_idx)):
                                    for r, rad in self.get_led_pos(led_idx, ang): pts.append((r, ang, self.colors["text"]))
                elif typ == 'char' and val in FONT_MAP:
                    bm = FONT_MAP[val]
                    for col in range(15):
                        for offset in [0, 0.5]:
                            ang = (curr_ang + col + offset) % 360
                            bm_col = col // 3
                            for led_idx in range(2, 13):
                                row = (12 - led_idx) * 7 // 10
                                if bm[bm_col] & (1 << row):
                                    for r, rad in self.get_led_pos(led_idx, ang): pts.append((r, ang, self.colors["text"]))
                curr_ang += w + gap
        elif mode == "circular":
            txt = self.text_input.text().upper()
            chars = list(txt); tc = len(chars); sd = 360.0 / max(tc, 1); cd = sd / 6.0
            base_color = QColor(self.colors["text"]); h, s, v, _ = base_color.getHsv()
            for i, char in enumerate(chars):
                if char not in FONT_MAP: continue
                bm = FONT_MAP[char]
                char_hue = (h + i * (360 // max(tc, 1))) % 360
                char_color = QColor.fromHsv(char_hue, s, v).name()
                char_base_ang = (270 + i * sd) % 360
                for col in range(5):
                    ang = (char_base_ang + col * cd) % 360
                    for row in range(8):
                        if bm[col] & (1 << row):
                            led_idx = 4 + (7 - row)
                            for r, rad in self.get_led_pos(led_idx, ang):
                                pts.append((r, ang, char_color))
        return pts

    def set_active_target(self, t):
        self.active_color_target = t
        for k, b in self.target_btns.items(): b.setChecked(k == t)
        h = self.colors.get(t, "#FFFFFF")
        for hex_code, b in self.color_map.items(): b.setChecked(hex_code == h)

    def change_target_color(self, h): 
        self.colors[self.active_color_target] = h
        self.set_active_target(self.active_color_target)
        self.last_bg_time = "" # 색상 변경 시 배경 캐시 즉시 초기화 🎨⚡🛡️

    def apply_preset(self, text, color):
        self.text_input.setText(text)
        self.colors["text"] = color
        self.set_active_target("text")
        self.trigger_transition("circular")

    def get_led_pos(self, idx, angle):
        rad = math.radians(angle - 90)
        if idx < 12:
            r1 = self.inner_radius + (idx * (self.outer_radius - self.inner_radius) / 12)
            r2 = r1 + (self.outer_radius - self.inner_radius) / 24
            return [(r1, rad), (r2, rad)]
        return [(self.outer_radius, rad)]

    def draw_led(self, p, r, ang, color_hex, size=8, is_target=True, progress=0.0):
        col = QColor(color_hex)
        if self.is_animating:
            if self.anim_style == "DroneShow":
                pulse = (math.sin(time.time() * 15 + r + ang) + 1) / 2
                opacity = 0.4 + 0.6 * pulse
                p.setOpacity(opacity)
                if random.random() < 0.15: col = QColor(random.choice(self.star_colors))
                if random.random() < 0.05: size *= 1.8 
            elif self.anim_style == "Scatter":
                off = (1.0 - progress) * 50 if is_target else progress * 50
                r += random.uniform(-off, off); ang += random.uniform(-off, off)
            elif self.anim_style == "Vortex":
                rot = (1.0 - progress) * 180 if is_target else progress * 180
                ang += rot
            if self.anim_style != "DroneShow":
                p.setOpacity(progress if is_target else 1.0 - progress)
        else:
            p.setOpacity(1.0)
        rad = math.radians(ang - 90); cx = self.center_pt + r * math.cos(rad); cy = self.center_pt + r * math.sin(rad)
        p.setBrush(col); p.drawEllipse(QPointF(cx, cy), size/2, size/2)
        p.setOpacity(1.0)

    def _update_bg_pts(self, now):
        """아날로그 배경(날짜/요일) 포인트를 1초/1분 단위로 미리 계산하여 캐싱 🕵️‍♂️📅⚡"""
        t_str = now.strftime("%Y-%m-%d %H:%M")
        if t_str == self.last_bg_time and self.bg_pts: return
        self.last_bg_time = t_str; self.bg_pts = []
        
        # 1. Top Date (0 deg) 🏹
        date_str = now.strftime("%Y:%m:%d") # 가시성 확보를 위해 콜론(:) 사용 🕵️‍♂️📅✨
        chars = list(date_str); sv = 15; st_ang = 0 - (len(chars)*sv//2)
        for i, char in enumerate(chars):
            bm = FONT_MAP.get(char, FONT_MAP["?"])
            for col in range(5):
                for w in range(2):
                    ang = (st_ang + i*sv + col*2 + w) % 360
                    for row in range(7):
                        if bm[col] & (1 << row):
                            for led_idx in self._get_led_mapping_top(row):
                                for r, rad in self.get_led_pos(led_idx, ang):
                                    self.bg_pts.append((r, ang, self.colors["date"]))
        
        # 2. Bottom Weekday (180 deg) 🕵️‍♂️📅
        # 로케일 상관없이 영어 요일 강제 추출
        days = ["MONDAY", "TUESDAY", "WEDNESDAY", "THURSDAY", "FRIDAY", "SATURDAY", "SUNDAY"]
        weekday_str = days[now.weekday()]
        chars_w = list(weekday_str); sv_w = 14
        st_ang_w = (180 + (len(chars_w)*sv_w//2)) % 360
        for i, char in enumerate(chars_w):
            bm = FONT_MAP.get(char, FONT_MAP["?"])
            for col in range(5):
                for w in range(2):
                    ang = (st_ang_w - i*sv_w - col*2 - w + 360) % 360
                    for row in range(7):
                        if bm[col] & (1 << row):
                            for led_idx in self._get_led_mapping_bottom(row):
                                for r, rad in self.get_led_pos(led_idx, ang):
                                    self.bg_pts.append((r, ang, self.colors["week"])) # 요일 전용 컬러 반영

    def update_simulation(self):
        try:
            if self.auto_rotate and not self.is_animating:
                if datetime.now() > self.last_rotate_time + timedelta(minutes=self.rotate_interval):
                    self.last_rotate_time = datetime.now()
                    modes = ["analog", "digital", "text"]
                    self.trigger_transition(modes[(modes.index(self.current_mode) + 1) % 3])
            if self.is_animating:
                step = 0.0033 if self.anim_style == "DroneShow" else 0.04
                self.anim_progress += step
                if self.anim_progress >= 1.0:
                    self.set_mode(self.next_mode)
                    self.is_animating = False
                    self.anim_progress = 0.0
                    self.next_mode = None
            self.rotation = (self.rotation + 23) % 360
            rad_sweep = math.radians(self.rotation - 90)
            self.sweep.setLine(425, 425, 425 + 400 * math.cos(rad_sweep), 425 + 400 * math.sin(rad_sweep))
            self.current_pov_img.fill(Qt.transparent)
            p = QPainter(self.current_pov_img); p.setRenderHint(QPainter.Antialiasing); p.setPen(Qt.NoPen)
            now = datetime.now()
            m_col = QColor(self.colors["marker"]); b_col = QColor(self.colors["bar"])
            for i in range(12):
                ang = i * 30; r_ang = math.radians(ang - 90); cos_a = math.cos(r_ang); sin_a = math.sin(r_ang)
                mx, my = 425 + (self.outer_radius + 25) * cos_a, 425 + (self.outer_radius + 25) * sin_a
                p.setBrush(m_col); p.drawEllipse(mx-12, my-12, 24, 24) # 도트 크기 1.5배 확대 (24px) ⚪🔍✨
            if self.is_animating and self.anim_style == "DroneShow":
                prog = self.anim_progress; targets = self.anim_target_pts; starts = self.anim_start_pts
                num_drones = max(len(starts), len(targets)); stagger_delay = 0.3
                for i in range(num_drones):
                    p_delay = (i * 0.0007) % stagger_delay
                    p_prog = max(0.0, min(1.0, (prog - p_delay) / (1.0 - stagger_delay)))
                    pr1, pa1, pc1 = starts[i % len(starts)] if starts else (0, 0, self.colors["text"])
                    pr2, pa2, pc2 = targets[i % len(targets)] if targets else (360, i * 2, self.colors["text"])
                    p_spread = math.sin(p_prog * math.pi) * 320 # 원 안에서 여유 있게 확산 🏹✨
                    curr_r = pr1 * (1.0 - p_prog) + pr2 * p_prog + (random.uniform(-1, 1) * p_spread)
                    curr_r = max(0, min(self.outer_radius, curr_r)) # 시계 원 안으로 철저히 구속 🛡️✨
                    curr_a = pa1 * (1.0 - p_prog) + pa2 * p_prog + (random.uniform(-1, 1) * p_spread)
                    self.draw_led(p, curr_r, curr_a, pc2, 10, True, p_prog)
                p.end(); self.pixmap_item.setPixmap(QPixmap.fromImage(self.current_pov_img))
                return 
            modes_to_draw = [(self.current_mode, True)] 
            if self.is_animating:
                 active = self.next_mode if self.anim_progress > 0.5 else self.current_mode
                 modes_to_draw = [(active, self.anim_progress > 0.5)]
            for m, is_target in modes_to_draw:
                if m == "analog":
                    # 아날로그 배경 날짜/요일 시뮬레이션 출력 (V3.3.2 캐싱 엔진 안정화) 🛡️📅⚡
                    if self.show_analog_date_cb.isChecked():
                        self._update_bg_pts(now)
                        for r, ang, col in self.bg_pts:
                            self.draw_led(p, r, ang, col, 10, is_target, self.anim_progress)
                    # 아날로그 시계 바늘 출력 (레이어 최상단 배치) 🕐🔝
                    sec_v = now.second + (now.microsecond / 1000000.0) if self.sweep_second else now.second
                    ha = ((now.hour % 12) * 30 + now.minute * 0.5); ma = (now.minute * 6); sa = (sec_v * 6)
                    for s_idx in range(180):
                        ang = (s_idx * 2); dh = abs(ang-ha); dm = abs(ang-ma); ds = abs(ang-sa)
                        if dh > 180: dh = 360 - dh
                        if dm > 180: dm = 360 - dm
                        if ds > 180: ds = 360 - ds
                        for i in range(7):
                            th = 6.0 - (i * 5.0 / 6.0)
                            if dh < th:
                                for r, rad in self.get_led_pos(i, ang):
                                    self.draw_led(p, r, math.degrees(rad) + 90, self.colors["hour"], 10, is_target, self.anim_progress)
                        for i in range(10):
                            th = 4.0 - (i * 3.0 / 9.0)
                            if dm < th:
                                for r, rad in self.get_led_pos(i, ang):
                                    self.draw_led(p, r, math.degrees(rad) + 90, self.colors["min"], 10, is_target, self.anim_progress)
                        for i in range(13):
                            th = 2.0 - (i * 1.5 / 12.0)
                            if ds < th:
                                for r, rad in self.get_led_pos(i, ang):
                                    self.draw_led(p, r, math.degrees(rad) + 90, self.colors["sec"], 10, is_target, self.anim_progress)
                elif m == "digital" or m == "text":
                    if m == "digital":
                        date_str = now.strftime("%Y:%m:%d"); time_str = now.strftime("%H:%M:%S")
                        chars = list(date_str); sv = 15; st_ang = 0 - (len(chars)*sv//2)
                        for i, char in enumerate(chars):
                            if char not in FONT_MAP: continue
                            bm = FONT_MAP[char]
                            for col in range(5):
                                for w in range(2):
                                    ang = (st_ang + i*sv + col*2 + w) % 360
                                    for row in range(7):
                                        if bm[col] & (1 << row):
                                            for led_idx in self._get_led_mapping_top(row):
                                                for r, rad in self.get_led_pos(led_idx, ang):
                                                    self.draw_led(p, r, ang, self.colors["date"], 10, is_target, self.anim_progress)
                        chars = list(time_str); sv = 15; st_ang = 180 + (len(chars)*sv//2)
                        for i, char in enumerate(chars):
                            if char not in FONT_MAP: continue
                            bm = FONT_MAP[char]
                            for col in range(5):
                                for w in range(2):
                                    ang = (st_ang - i*sv - col*2 - w) % 360
                                    for row in range(7):
                                        if bm[col] & (1 << row):
                                            for led_idx in self._get_led_mapping_bottom(row):
                                                for r, rad in self.get_led_pos(led_idx, ang):
                                                    self.draw_led(p, r, ang, self.colors["time"], 10, is_target, self.anim_progress)
                    else:
                        tokens = parse_tokens(self.text_input.text())
                        gap = 12; total_w = 0
                        for typ, val in tokens: total_w += (9 if typ=='icon' else (28 if typ=='kor' else 15)) + gap
                        st_ang = 0 - (total_w // 2); curr_ang = st_ang
                        for typ, val in tokens:
                            w = 9 if typ == 'icon' else (28 if typ == 'kor' else 15)
                            if typ == 'icon' and val in ICON_MAP:
                                bm = ICON_MAP[val]
                                for col in range(9):
                                    for offset in [0, 0.5]:
                                        ang = (curr_ang + col + offset) % 360
                                        for led_idx in range(13):
                                            if bm[col] & (1 << led_idx):
                                                for r, rad in self.get_led_pos(led_idx, ang):
                                                    self.draw_led(p, r, ang, self.colors["text"], 10, is_target, self.anim_progress)
                            elif typ == 'kor':
                                bm = self._get_hangul_bitmap(val)
                                for col in range(len(bm)):
                                    for offset in [0, 0.5]:
                                        ang = (curr_ang + col + offset) % 360
                                        for led_idx in range(13):
                                            if bm[col] & (1 << (12 - led_idx)):
                                                for r, rad in self.get_led_pos(led_idx, ang):
                                                    self.draw_led(p, r, ang, self.colors["text"], 10, is_target, self.anim_progress)
                            elif typ == 'char' and val in FONT_MAP:
                                bm = FONT_MAP[val]
                                for col in range(15):
                                    for offset in [0, 0.5]:
                                        ang = (curr_ang + col + offset) % 360
                                        bm_col = col // 3
                                        for led_idx in range(2, 13):
                                            row = (12 - led_idx) * 7 // 10
                                            if bm[bm_col] & (1 << row):
                                                for r, rad in self.get_led_pos(led_idx, ang):
                                                    self.draw_led(p, r, ang, self.colors["text"], 10, is_target, self.anim_progress)
                            curr_ang += w + gap
                elif m == "circular":
                    txt = self.text_input.text().upper()
                    chars = list(txt); tc = len(chars); sd = 360.0 / max(tc, 1); cd = sd / 6.0
                    base_color = QColor(self.colors["text"]); h, s, v, _ = base_color.getHsv()
                    for i, char in enumerate(chars):
                        if char not in FONT_MAP: continue
                        bm = FONT_MAP[char]
                        char_hue = (h + i * (360 // max(tc, 1))) % 360
                        char_color = QColor.fromHsv(char_hue, s, v).name()
                        char_base_ang = (270 + i * sd) % 360
                        for col in range(5):
                            ang = (char_base_ang + col * cd) % 360
                            for row in range(8):
                                if bm[col] & (1 << row):
                                    led_idx = 4 + (7 - row)
                                    for r, rad in self.get_led_pos(led_idx, ang):
                                        self.draw_led(p, r, ang, char_color, 7 + (led_idx * 0.3), is_target, self.anim_progress)
            p.end(); self.pixmap_item.setPixmap(QPixmap.fromImage(self.current_pov_img))
        except Exception as e:
            print(f"Simulation Error (V3.3.8 Guard): {str(e)}")
            if 'p' in locals() and p.isActive(): p.end()

    def export_config(self):
        try:
            path = os.path.join(os.getcwd(), "custom_data.h")
            with open(path, "w", encoding="utf-8") as f:
                f.write(f"// FlopClock Master v3.2.3 (K-Spirit Edition) 🇰🇷🛡️✨\n")
                f.write(f"const char POV_TEXT[] = \"{self.text_input.text()}\";\n")
                f.write(f"const char POV_MODE[] = \"{self.current_mode}\";\n")
                for k, v in self.colors.items(): f.write(f"const uint32_t COL_{k.upper()} = 0x{v[1:]};\n")
                f.write(f"const bool SWEEP_ENABLED = {'true' if self.sweep_second else 'false'};\n")
            QMessageBox.information(self, "SUCCESS", f"Masterpiece data exported! 🇰🇷🛡️✨\nK-Spirit Engine V3.1.6 applied.")
        except Exception as e: QMessageBox.critical(self, "ERROR", f"Export failed: {str(e)}")

if __name__ == "__main__":
    app = QApplication(sys.argv); win = FlopClockManager(); win.show(); sys.exit(app.exec())
