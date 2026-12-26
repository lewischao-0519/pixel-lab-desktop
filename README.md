# Pixel Lab Desktop

像素風的互動桌布，用純 C 和 Win32 寫成，沒有使用任何遊戲引擎或外部函式庫。桌面圖示會收進打開的櫃子裡，其他地方是可以點來玩的實驗室。

*An interactive pixel-art wallpaper for Windows 11, written in plain C and Win32. All art is drawn by code; there are no image assets.*

![高能物理實驗室](docs/lab.png)

## 四個場景

| | |
|---|---|
| ![高能物理實驗室](docs/lab.png) **高能物理實驗室**：點偵測器觸發對撞，累積數據直到 5 sigma | ![望遠鏡控制中心](docs/tele.png) **望遠鏡控制中心**：點天空轉動天線陣列，Sky Map 會畫出星座 |
| ![超級電腦機房](docs/super.png) **超級電腦機房**：牛頓擺、丟紙團、咖啡機、OVERCLOCK | ![核電廠控制室](docs/nuke.png) **核電廠控制室**：俯瞰發出契忍可夫藍光的水池，可以脈衝爐心或 SCRAM |

每個場景都能關燈。關燈後的望遠鏡控制中心：

![夜空與星座](docs/sky.png)

## 使用方式

到 [Releases](https://github.com/lewischao-0519/pixel-lab-desktop/releases/latest) 下載 `PlasmaLab.exe`，放到固定的資料夾後執行，不用安裝。程式沒有數位簽章，第一次開啟時 Windows 可能會跳出警告。

執行後右下角系統匣會出現圖示，點一下就能：

- 切換場景、開關燈、暫停動畫
- **把圖示收進櫃子**：會移動桌面圖示的位置，原位置會先備份，可用「還原圖示原本位置」復原
- 設定開機時自動啟動（預設不會啟用）

程式不會更改你的桌布設定，結束後原本的桌布就會回來。

## 資源用量

在開發用的電腦上量到的數字，僅供參考：

| 狀態 | CPU（佔整顆處理器） | 私有記憶體 |
|---|---|---|
| 動畫播放中 | 約 0.04% 到 0.06% | 約 2.1 MB |
| 桌面被視窗蓋住 | 約 0.004% | 約 2.1 MB |

作法：640×400 的 8 位元索引畫布、只重畫有變動的 16×16 區塊、用調色盤做燈光變化，桌面被蓋住時停止繪圖。

## 編譯

需要 Visual Studio Build Tools（C++ 工作負載）、Windows 11 SDK 和 Git Bash：

```sh
bash build.sh
```

每次推送也會由 [GitHub Actions](.github/workflows/build.yml) 從原始碼自動編譯。

不用安裝到桌面也能輸出預覽圖，參數依序是檔名、場景編號、影格數：

```sh
bash tools/t.sh "preview 0 60"
```

## 程式結構

| 檔案 | 內容 |
|---|---|
| `src/main.c` | 視窗、系統匣、桌面圖示、排程 |
| `src/engine.c` | 共用引擎：櫃子、貓、粒子、滑鼠互動 |
| `src/gfx.c` | 像素繪圖與調色盤 |
| `src/app.rc` | 產品名稱與版本 |
| `src/lab.c` `src/tele.c` `src/super.c` `src/nuke.c` | 四個場景 |
| `tools/` | 預覽、量測與除錯小工具 |
| `attic/` | 舊版的電漿實驗室場景，未編入程式 |

## 限制

只在一台 Windows 11、2560×1600、縮放 150% 的電腦上測試過。櫃子的格子會依圖示間距計算，但其他解析度、多螢幕或不同圖示數量可能需要調整。

## 移除

1. 在系統匣選單按「還原圖示原本位置」，圖示會回到收納前的地方。
2. 如果開過「開機時自動啟動」，再按一次取消勾選。
3. 按「結束」，然後刪除 `PlasmaLab.exe` 和同一個資料夾裡的 `icon_positions_backup.txt`。
4. 程式會在登錄檔記住上次的場景，想清乾淨可以刪除 `HKEY_CURRENT_USER\Software\PlasmaLab`。

*To uninstall: restore the icons and turn off autostart from the tray menu, quit, then delete the exe, `icon_positions_backup.txt` and the registry key above.*

## 隱私 / Privacy

程式沒有連網功能，不會收集或傳送任何資料。圖示位置的備份只存在你自己的電腦上，裡面會有桌面圖示的名稱，請不要隨意分享那個檔案。

This program will not transfer any information to other networked systems unless specifically requested by the user or the person installing or operating it.

## 簽章政策 / Code signing policy

目前發布的執行檔**還沒有數位簽章**，正準備向 [SignPath Foundation](https://signpath.org/) 申請。

*Releases are not signed yet. We are preparing an application to SignPath Foundation; the policy below will apply to signed releases.*

- Planned provider: free code signing provided by [SignPath.io](https://signpath.io/), certificate by [SignPath Foundation](https://signpath.org/)
- Committers and reviewers: [lewischao-0519](https://github.com/lewischao-0519)
- Approvers: [lewischao-0519](https://github.com/lewischao-0519)
- Signed binaries will be built only by [GitHub Actions](.github/workflows/build.yml) from the source in this repository, and every release will be approved manually.

## 授權

[MIT](LICENSE)
