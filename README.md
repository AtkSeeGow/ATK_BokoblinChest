# ATK Bokoblin Chest

一個以《薩爾達傳說》波克布林寶箱為靈感的互動式 3D 列印作品。打開寶箱時，磁簧開關會喚醒 Arduino，播放隨機音效並啟動 WS2812B 燈效；關閉後則停止播放並進入低功耗待機。

<p align="center">
  <img src="assets/IMG20260809233412.jpg" alt="完成上色並點亮的波克布林寶箱" width="820">
</p>

## 成品示範

點擊下方縮圖觀看 YouTube 影片：

<p align="center">
  <a href="https://www.youtube.com/watch?v=oMtCUTtdt_E">
    <img src="https://img.youtube.com/vi/oMtCUTtdt_E/maxresdefault.jpg" alt="薩爾達傳說波克布林寶箱 DIY 示範影片" width="720">
  </a>
</p>

> [薩爾達傳說波克布林寶箱 #DIY #3DPrinting](https://www.youtube.com/watch?v=oMtCUTtdt_E)

## 功能特色

- 開蓋時自動播放 7 首音效中的其中一首，且不會連續播放相同音軌
- 4 顆 WS2812B LED 彩虹燈效
- 磁簧開關偵測箱蓋開關，內建 50 ms 軟體防彈跳
- 關蓋後讓 DFPlayer Mini 休眠，Arduino 進入 `POWER-DOWN` 省電模式
- 支援 ATmega32U4 與 ATmega328P AVR 開發板
- 透過序列埠輸出初始化、音軌與 DFPlayer 狀態，方便除錯

## 硬體需求

| 元件 | 數量 | 備註 |
| --- | ---: | --- |
| Arduino 相容開發板 | 1 | ATmega32U4 或 ATmega328P |
| DFPlayer Mini | 1 | 搭配 microSD 卡 |
| WS2812B LED | 4 | 可使用燈條或獨立燈珠 |
| 磁簧開關與磁鐵 | 1 組 | 用於偵測箱蓋狀態 |
| 喇叭 | 1 | 建議 4 Ω / 3 W |
| 1 kΩ 電阻 | 1 | 串接於 Arduino TX 與 DFPlayer RX 之間 |
| 5 V 電源 | 1 | 建議至少 1 A，所有模組需共地 |
| 1000 µF 電解電容 | 1 | 建議跨接 5 V 與 GND，降低音效與燈效造成的電源波動 |
| 3D 列印外殼 | 1 組 | 模型檔請由 MakerWorld 下載 |

## 3D 列印模型

外殼模型來源：[The Legend of Zelda — Bokoblin Treasure Chest](https://makerworld.com/zh-tw/models/3152298-the-legend-of-zelda-bokoblin-treasure-chest#profileId-3561017)（MakerWorld）。本儲存庫未重新散布模型檔；下載、列印及再利用時，請遵循模型頁面標示的授權條款。

## 接線

以下腳位與目前韌體設定一致：

| Arduino | 連接元件 | 說明 |
| --- | --- | --- |
| D8 | DFPlayer TX | Arduino 軟體序列埠 RX |
| D9 | DFPlayer RX | Arduino 軟體序列埠 TX，串接 1 kΩ 電阻 |
| D14 | 磁簧開關 | 另一端接 GND；使用內建上拉電阻 |
| A3 | WS2812B DIN | LED 資料輸入 |
| 5 V | DFPlayer VCC、WS2812B 5 V | 共用 5 V 電源 |
| GND | DFPlayer、WS2812B、磁簧開關、電源 | 所有裝置必須共地 |
| DFPlayer SPK1 / SPK2 | 喇叭 | 直接連接喇叭兩端 |

<p align="center">
  <a href="docs/wiring-diagram.svg">
    <img src="docs/wiring-diagram.svg" alt="波克布林寶箱電子模組接線圖" width="900">
  </a>
</p>

點擊圖片可開啟完整尺寸的[接線圖](docs/wiring-diagram.svg)。圖中的腳位、4 顆 LED 與目前韌體設定一致。

## microSD 音效準備

1. 將 microSD 卡格式化為 FAT16 或 FAT32。
2. 在卡片根目錄建立 `mp3` 資料夾。
3. 放入 7 個音效檔，依序命名為：

   ```text
   /mp3/0001.mp3
   /mp3/0002.mp3
   /mp3/0003.mp3
   /mp3/0004.mp3
   /mp3/0005.mp3
   /mp3/0006.mp3
   /mp3/0007.mp3
   ```

若要調整音軌數量，請同步修改主程式中的 `kTrackCount`。

## 韌體安裝

### 1. 安裝工具與函式庫

使用 Arduino IDE，並透過 Library Manager 安裝：

- [FastLED](https://github.com/FastLED/FastLED)
- [DFRobotDFPlayerMini](https://github.com/DFRobot/DFRobotDFPlayerMini)

`SoftwareSerial`、AVR 睡眠功能與板卡核心會隨 Arduino AVR 支援套件提供。

### 2. 燒錄程式

1. 開啟 [`src/BokoblinChest.Arduino/BokoblinChest.Arduino.ino`](src/BokoblinChest.Arduino/BokoblinChest.Arduino.ino)。
2. 在 Arduino IDE 選擇正確的 AVR 板卡與連接埠。
3. 編譯並上傳韌體。
4. 如需除錯，以 `9600 baud` 開啟序列監控視窗。

### 3. 測試

1. 上電後確認 DFPlayer 能正常初始化。
2. 讓磁鐵靠近磁簧開關，模擬寶箱關閉。
3. 移開磁鐵，確認 LED 開始變化且喇叭播放隨機音效。
4. 再次靠近磁鐵，確認音效停止並進入待機。

## 可調整參數

主要設定位於 [`BokoblinChest.Arduino.ino`](src/BokoblinChest.Arduino/BokoblinChest.Arduino.ino)：

| 參數 | 預設值 | 用途 |
| --- | ---: | --- |
| `kVolume` | 25 | DFPlayer 音量，範圍 0–30 |
| `kTrackCount` | 7 | `mp3` 資料夾中的音軌數量 |
| `kMinimumBrightness` | 200 | LED 最低亮度 |
| `kMaximumBrightness` | 200 | LED 最高亮度 |
| `kMaximumLedCurrentMilliamps` | 240 mA | FastLED 電流限制 |
| `kDebounceMs` | 50 ms | 磁簧開關防彈跳時間 |
| `kLedUpdateIntervalMs` | 20 ms | 燈效更新間隔 |

目前最低與最高亮度同為 `200`，因此燈效會變換色彩但不會產生明顯呼吸亮度變化。若需要呼吸效果，可將最低亮度調低。

## 運作流程

| 狀態 | 燈光 | 音效 | 電源管理 |
| --- | --- | --- | --- |
| 寶箱開啟 | 彩虹動畫 | 隨機播放一首 | Arduino 保持喚醒 |
| 音效播畢 | 彩虹動畫繼續 | DFPlayer 休眠 | Arduino 保持喚醒 |
| 寶箱關閉 | 顯示待機燈色 | 停止並休眠 | Arduino 進入 `POWER-DOWN` |
| DFPlayer 初始化失敗 | 顯示待機燈色 | 無 | 等待磁簧開關喚醒並輸出診斷訊息 |

## 專案結構

```text
ATK_BokoblinChest/
├── assets/                         # 成品與組裝照片
├── docs/
│   └── wiring-diagram.svg          # 電子模組接線圖
└── src/
    └── BokoblinChest.Arduino/      # Arduino 韌體
```

## 製作紀錄

<table>
  <tr>
    <td width="50%"><img src="assets/IMG20260809233452.jpg" alt="未上色的寶箱外殼與內部燈光"></td>
    <td width="50%"><img src="assets/IMG_20260809_230949.jpg" alt="箱蓋內側的磁簧開關與磁鐵配置"></td>
  </tr>
  <tr>
    <td align="center">燈光與外殼測試</td>
    <td align="center">磁簧開關安裝</td>
  </tr>
  <tr>
    <td><img src="assets/IMG_20260809_230904.jpg" alt="Arduino、DFPlayer、LED 與喇叭模組"></td>
    <td><img src="assets/IMG_20260809_231145.jpg" alt="安裝於寶箱內部的電子模組"></td>
  </tr>
  <tr>
    <td align="center">電子模組測試</td>
    <td align="center">內部組裝完成</td>
  </tr>
</table>

## 注意事項

- DFPlayer Mini、LED 與 Arduino 必須共地，否則容易發生通訊失敗或燈效異常。
- WS2812B 與喇叭瞬間電流較高，請勿只依賴開發板的小電流穩壓輸出。
- 電解電容有極性，接反可能損壞元件。
- 本專案為非官方同人 DIY 作品，與 Nintendo 無關；相關角色與作品名稱的權利歸原權利人所有。
