<div align="center">

<img src="../pics/icon.png" width="96" alt="sniplite 圖示">

# sniplite

**極度輕量的截圖貼圖工具，核心用組合語言開發**

[![English](https://img.shields.io/badge/English-eaeef2?style=flat-square)](README.en.md) [![简体中文](https://img.shields.io/badge/%E7%AE%80%E4%BD%93%E4%B8%AD%E6%96%87-eaeef2?style=flat-square)](../README.md) [![繁體中文](https://img.shields.io/badge/%E7%B9%81%E9%AB%94%E4%B8%AD%E6%96%87-1677e5?style=flat-square)](README.zh-TW.md) [![日本語](https://img.shields.io/badge/%E6%97%A5%E6%9C%AC%E8%AA%9E-eaeef2?style=flat-square)](README.ja.md) [![한국어](https://img.shields.io/badge/%ED%95%9C%EA%B5%AD%EC%96%B4-eaeef2?style=flat-square)](README.ko.md) [![Français](https://img.shields.io/badge/Fran%C3%A7ais-eaeef2?style=flat-square)](README.fr.md) [![Deutsch](https://img.shields.io/badge/Deutsch-eaeef2?style=flat-square)](README.de.md) [![Español](https://img.shields.io/badge/Espa%C3%B1ol-eaeef2?style=flat-square)](README.es.md)

[![版本](https://img.shields.io/github/v/tag/dark-hxx/sniplite?sort=date&label=%E7%89%88%E6%9C%AC&style=flat-square&color=1677e5)](https://github.com/dark-hxx/sniplite/releases) [![系統](https://img.shields.io/badge/%E7%B3%BB%E7%B5%B1-Windows%2010%20%2F%2011-3b82f6?style=flat-square)](#下載) [![授權](https://img.shields.io/badge/%E6%8E%88%E6%AC%8A-MIT-3b82f6?style=flat-square)](../LICENSE)

[**下載**](#下載) | [預設快速鍵](#預設快速鍵) | [常見問題](#常見問題)

<img src="../pics/zh/demo-edit.png" alt="框選一塊區域，直接在上面畫圈、箭頭、文字和序號" width="66%">
<br>
<img src="../pics/zh/demo-select.png" alt="截圖前自動辨識滑鼠下的視窗和控制項，放大鏡能看清像素和顏色" width="32.5%"> <img src="../pics/zh/demo-pin.png" alt="把截圖或文字釘在螢幕最上層，滾輪縮放" width="32.5%">
<br>
<img src="../pics/zh/demo-ocr.png" alt="辨識選取範圍裡的文字，表格保持分欄" width="66%">
<br>
<img src="../pics/zh/demo-long.png" alt="捲動頁面，自動拼成一張長截圖" width="66%">

</div>

## 特色

- **快**：按 F1 截圖，速度領先 99% 的截圖軟體
- **輕**：本體約 500 KB，不用安裝任何執行環境，截圖和繪圖的核心程式碼用組合語言撰寫
- **能貼圖**：把截圖釘在螢幕最上層，切到別的視窗也擋不住，對照著看很方便
- **曲線箭頭**　選取箭頭並拖曳兩個內側控制點，即可用三次貝茲曲線繞開程式碼或文字。按兩下曲線可恢復直線，在屬性列可切換實線與虛線。箭頭和直線共用「漸層線條」開關，每一筆從起點到終點依序經過青、藍、紫粉、珊瑚紅與橙色。
- **夠用**：功能齊全，截圖、貼圖、箭頭、文字、馬賽克、聚光燈、放大鏡樣樣都有
- **能量尺寸**：螢幕標尺拖兩點就能量出距離、尺寸和角度；按住 Shift 吸附 0°/45°/90°，按住 Alt 從中心量，Enter 複製讀數；邊緣刻度尺可以常駐螢幕頂端和左側，細十字準線會跟隨滑鼠，滑鼠停下時顯示座標框
- **能辨識文字**：截圖裡的文字和表格都能辨識出來，模組可選，全部在本機完成
- **長截圖**：向下捲動以拼接，往回捲動即可裁掉多截的部分
- **能錄影**：框選區域按 Ctrl+Shift+R 錄成 MP4（H.264），按 Ctrl+Shift+G（或工具列「更多」選單中的 GIF 按鈕）直接錄製 GIF，可隨時暫停；從托盤選單或在偏好設定的“快速鍵”分頁設定的快速鍵開始，選區後直接開錄
- **乾淨**：沒有廣告，開源，無記錄檔，不收集資料
- **多語言**：內建 8 種語言，預設跟隨系統，也可以自己選

## 下載

到 [Releases](https://github.com/dark-hxx/sniplite/releases/latest) 下載最新版安裝。

也有兩個免安裝版：`sniplite_<版本>_portable_x64.exe`，以及內含文字辨識模組的 `sniplite_<版本>_portable_with_OCR_x64.exe`。

> [!TIP]
> 圖示在工作列右下角，沒看到的話點一下那裡的小箭頭。想讓它一直顯示，在 Windows 設定裡搜尋“其他系統匣圖示”，把 sniplite 打開。

## 預設快速鍵

| 按鍵 | 功能 |
| --- | --- |
| **F1** | 截圖 |
| **Shift+F1** | 快速截圖：滑鼠所在的螢幕直接存成檔案（儲存位置在偏好設定裡設定） |
| **F2** | 取色器：單擊複製顏色並繼續取色；Shift 切換 HEX / RGB；Esc 或右鍵退出 |
| **R**（取色器或標尺裡） | 在取色器和螢幕標尺之間切換 |
| **C**（截圖時） | 複製游標下的顏色 |
| **F3** | 把複製的圖片或文字貼到螢幕上 |
| **Shift+F3** | 隱藏 / 顯示所有貼圖 |
| **F4** | 截圖並辨識文字（需要文字辨識模組） |
| **Shift+F4** | 截圖並直接複製文字 |
| **Enter** | 複製截圖 |
| **Ctrl+S** | 儲存截圖 |
| **Ctrl+T** | 把截圖貼到螢幕上 |
| **滑鼠中鍵** | 把截圖貼到螢幕上 |
| **Ctrl+O** | 辨識選取範圍裡的文字 |
| **Ctrl+Shift+O** | 隱私截圖 |
| **Ctrl+Shift+C** | 直接複製選取範圍裡的文字 |
| **Ctrl+L** | 長截圖，手動捲動頁面並即時拼接 |
| **Ctrl+R** | 輸入選取範圍的位置和大小，或選一個預設尺寸 |
| **Ctrl+Shift+G** | 把選區錄成 GIF 動圖，按停止按鈕或 Esc 結束 |
| **Ctrl+Shift+R** | 把選區錄成 MP4 影片，按停止按鈕或 Esc 結束 |
| **暫停按鈕** | 暫停或繼續錄影，暫停的時間不會算進影片 |
| **Esc** | 取消截圖 |
| **方向鍵**、**W A S D** | 把滑鼠或選取範圍移動一個像素，同時按住 Shift 移動十個 |
| **滾輪** | 截圖時換視窗範圍，標註時連續調整線條/文字粗細（帶上下限），貼圖時縮放 |
| **點兩下** | 關閉貼圖 |

點選取範圍上方顯示尺寸的標籤也能開啟它：位置和大小以像素為單位，和 `sniplite capture --rect` 用的一樣，也可以選 1920 × 1080 等預設尺寸。

不選工具時，截圖上畫的東西都可以拖到別處；選著文字工具時，點一下文字是編輯，拖曳是移動。

選擇馬賽克（Ctrl+7），在屬性列切換至**高斯模糊**，拖曳出要模糊的區域。將游標移入模糊區域，向上滾動增強模糊，向下滾動減弱，無須先點選。Ctrl+Z 可復原強度調整。

使用矩形或橢圓時，可在繪製前或選取既有圖形後，從屬性列選擇「漸層外框」。

用矩形工具拖曳可畫矩形，按住 Shift 拖曳可畫正方形。選取圖形後，拖曳外側控制點調整大小，將右上角內側的圓點往左拖可加大圓角，往右拖可恢復直角。在聚光燈屬性列選擇**區域螢光筆**，選好顏色後拖過文字即可疊加半透明色塊。色塊也可移動、縮放及調整圓角。

輸入文字時，方向鍵、Home、End 和點擊可以移動游標；按住 Shift 或拖曳可以選取，輸入的內容會取代選取的部分。

“截圖並自動複製”預設沒有快速鍵，可以在偏好設定的“快速鍵”分頁設定：用它截圖時，框選放開滑鼠就直接複製，不再停在工具列。“取色器”同樣預設沒有快速鍵，可以在那裡設定；通知區域選單裡也能開啟，命令列用 `sniplite pick`。按一下複製游標下的顏色（#RRGGBB），按 Shift 在它和 R, G, B 之間切換，按 Esc 或右鍵結束。

## 常見問題

**軟體有多大？**

極其輕量，不到 1 MB。

**為什麼這麼快？**

截圖、畫面合成、繪製和截圖介面這些要快的部分用 x86-64 組合語言撰寫，其餘部分用 C，整個程式不依賴 C 執行階段程式庫。截圖直接從顯示卡讀取螢幕畫面，交給系統在顯示卡上合成顯示，比 Windows 常用的截圖方法快很多。

**和其他截圖軟體比怎麼樣？**

| 軟體 | 下載大小 | 閒置時記憶體 | 按下快速鍵到可以截圖 |
| --- | --- | --- | --- |
| **sniplite** | 0.4 MB | 11 MB | 12 毫秒 |
| Snipaste 2.11.3 | 19 MB | 50 MB | 121 毫秒 |
| PixPin 3.6.6 | 66 MB | 31 MB | 142 毫秒 |
| Greenshot 1.3.328 | 4 MB | 16 MB | 252 毫秒 |
| Flameshot 15.0.0 | 18 MB | 6 MB | 沒測成 |
| ShareX 22.4.0 | 139 MB | 58 MB | 沒測成 |

<sub>這是一次不嚴謹的測試，僅供參考。</sub>

**怎麼把截圖裡的文字取出來？**

框選一塊區域，按辨識文字按鈕（Ctrl+O），文字會出現在選取範圍旁邊的面板裡，可以選取、修改和複製。表格會保持分欄，貼到 Excel 裡直接分格，也可以切換成 Markdown 格式。Ctrl+Shift+C 可以直接複製文字。這需要文字辨識模組（12 MB，模型是 PaddleOCR PP-OCRv6，執行庫是 ONNX Runtime，全部在本機執行）：可以在偏好設定的文字辨識分頁安裝，安裝時勾選，或者直接用帶 OCR 的免安裝版。沒裝模組時不顯示文字按鈕。按 F4 或 Shift+F4 可以直接開始截圖並辨識或複製文字。

從系統匣選擇「隱私截圖」，或框選聊天記錄後按 Ctrl+Shift+O。需安裝本機 OCR 模組。支援微信和 QQ 的好友對話與群聊。工具會遮蔽頭像及群組暱稱，內文預設只遮蔽手機號碼、@ 提及、自我介紹中的姓名等關鍵字。HTTP(S) 連結本身不會觸發遮蔽。可在「偏好設定 → 截圖 → 隱私截圖」改為遮蔽整行。複製、儲存或釘選前可逐一復原或手動補上馬賽克。

**怎麼取色？**

按 F2（或執行 `sniplite pick`），螢幕上會出現帶放大鏡的取色器。單擊複製顏色並繼續取色；Shift 在 `#RRGGBB` 和 `R, G, B` 之間切換；Esc 或右鍵退出。普通截圖時按 C 也能複製游標下的顏色。

**怎麼量螢幕上的尺寸？**

點托盤圖示選「螢幕標尺」，或者執行 `sniplite ruler`。從一個點拖到另一個點，讀數會顯示寬 × 高、像素距離和角度。按住 Shift 吸附到 0°/45°/90°，按住 Alt 以按下的位置為中心向兩邊量；方向鍵微調終點一個像素，同時按住 Shift 微調十個。按 Enter 或 C 複製讀數，按 R 切換到取色器，Esc 退出。想讓刻度一直留在螢幕上，執行 `sniplite ruler --edge`（或點托盤選單裡的「邊緣刻度尺」）：滑鼠所在螢幕的頂端和左側會出現刻度，依該螢幕的 DPI 縮放；它不會搶焦點、不擋滑鼠，也不會進入截圖。細十字準線會跟著滑鼠，滑鼠離開這塊螢幕時自動收起；滑鼠停下後，旁邊的小框會顯示目前像素座標，下方彈出帶網格和中心像素標記的像素放大鏡。十字準線可以在托盤選單裡單獨開關。準線和座標框的顏色可以在 `sniplite.ini` 的 `[sniplite]` 段裡用 `cross_color=RRGGBB` 設定（預設 `00D6F5`），重新啟動 sniplite 後生效。執行 `sniplite ruler --edge --hide`（或選「隱藏邊緣刻度尺」）就能關閉。

**怎麼截長圖？**

框選區域，按 Ctrl+L，自己捲動頁面即可，sniplite 會把捲動過的內容即時拼起來。旁邊的預覽條顯示已經拼好的部分。按 Enter 複製，按 Esc 取消，也可以儲存、貼圖或辨識其中的文字。

**怎麼錄影？**

框選區域按 Ctrl+Shift+R（或工具列按鈕）錄製 MP4，按 Ctrl+Shift+G（或「更多」選單中的 GIF 按鈕）錄製 GIF；會出現與截圖工具列風格一致的控制條，可調整格式/影格率/音訊/游標/倒數與開始錄製；開始後顯示計時、暫停與停止按鈕，按停止或 Esc 結束，檔案會存到設定的儲存位置並顯示提示。按暫停（或按 Ctrl+Shift+P）可以暫停，暫停的時間不會算進影片；滑鼠游標也會錄進去。錄影使用顯卡（DXGI 桌面複製 + Media Foundation），需要 Windows 10/11，一次錄一個螢幕；受硬體保護的內容（部分播放器、DRM 影片）會錄成黑畫面。錄影條本身不會出現在影片裡。

**截圖存在哪裡？**

按 Ctrl+S 時，儲存對話方塊會開在上次儲存的資料夾；第一次儲存，或那個資料夾不在了，就開在你改過的預設儲存位置，沒改過就開在“下載\sniplite\Screenshots”資料夾。快速截圖（Shift+F1）直接存到預設儲存位置，沒改過就是“下載\sniplite\Screenshots”，可以在偏好設定的“截圖”分頁變更；錄影沒有另設位置時存到“下載\sniplite\Recordings”，資料夾不存在會自動建立。在那裡勾選“截圖時同時儲存檔案”，複製或貼圖的截圖也會同時存一份到這個資料夾。同一分頁的“檔案名稱格式”可以選檔案怎麼命名，有幾種日期時間格式。勾選下面的“檔案名稱前加上:”，檔案名稱前面會加上所截視窗的程式名稱，例如 `Obsidian_sniplite_2026-12-03_10-15-00.png`，也可以在它下方的清單裡改成視窗標題。

**快速鍵和遊戲衝突怎麼辦？**

在偏好設定的“快速鍵”分頁勾選“全螢幕程式（如遊戲）在前景時讓出快速鍵”後，只要佔滿螢幕的程式在前景，sniplite 就會暫時放開快速鍵，按鍵直接交給那個程式，切走後再拿回來。不是全螢幕執行的程式，可以加到“讓出快速鍵的程式”裡：輸入程式檔名（例如 `game.exe`），多個程式以 `|` 分隔，再按“套用”。也可以在通知區域選單裡選“停用快速鍵”：所有快速鍵都會放開，再選一次才拿回來。

**佔多少記憶體？**

平時大約 50 MB，主要是顯示卡驅動程式佔的，剛截完圖會短暫多佔一些。想更省的話，可以在偏好設定的“截圖”分頁選“省記憶體”，只佔 2 MB 左右，代價是截圖會慢一點。

**能像 QQ 截圖那樣，開啟就截圖、截完就結束嗎？**

在偏好設定的「一般」頁勾選「開啟即截圖，截完結束」。之後開啟 sniplite 就直接進入截圖，截完（貼圖也都關閉後）自動結束。開機啟動的 sniplite 仍然常駐系統匣；按住 Shift 開啟 sniplite 進入偏好設定。命令列用 `sniplite capture --once` 也一樣。

**會在電腦上留下什麼？**

不需要系統管理員權限，不改登錄檔。改過設定，或用儲存對話方塊存過檔案（它會記住資料夾）後，會多一個設定檔，刪掉它就還原預設值。

**怎麼換語言？**

預設跟隨 Windows 的語言。想換的話，從系統匣圖示開啟偏好設定，在語言一欄選擇。

**怎麼更新？**

軟體每天會到 GitHub 看一眼有沒有新版本，有的話右下角會提示，點一下就能更新。只查版本號，不上傳任何資料，不想要可以在偏好設定裡關掉。免安裝版不檢查更新，需要新版本時到 [Releases](https://github.com/dark-hxx/sniplite/releases/latest) 重新下載。免安裝版也可以在偏好設定的“一般”分頁開啟“開機啟動”，會在“啟動”資料夾裡建立指向目前 EXE 的捷徑；搬移 EXE 後重新開啟一次即可。

**怎麼解除安裝？**

在開始功能表的 sniplite 資料夾裡點“解除安裝 sniplite”，程式、設定和捷徑都會刪掉。

**能用命令列嗎？**

能，執行 `sniplite help` 就能看到用法。


## 線上翻譯

從通知區域選單開啟「翻譯」，輸入或貼上原文；也可在截圖或貼圖的 OCR 面板點擊「翻譯」，對照原文與譯文並複製結果。純文字翻譯不需要 OCR 模組。

在「偏好設定 → 翻譯」管理內建 Google 免費服務與自訂 Chat Completions / HTTP JSON 服務。填寫位址、模型與驗證，儲存、測試後設為預設。原文僅在手動提交時傳送，失敗不自動換服務；金鑰以目前 Windows 使用者加密儲存在 `translate.ini`，換機後需重新輸入。截圖翻譯、工具列「文/A」與 OCR 面板的「翻譯」不再關閉截圖：譯圖直接覆蓋在選取範圍上，旁邊的浮動卡片可切換語言與服務、切換原圖/譯圖，並複製譯文、複製圖片、貼圖或儲存；移動或縮放選取範圍後自動重新翻譯。依文字框取色遮蓋與縮放排版；放不下時保留文字並提示，不截斷匯出。選擇「離線翻譯（Bergamot）」，指定來源/目標語言，再按「安裝所需離線包」。模型按需下載，不隨基礎安裝包附帶；離線請求不回退至線上服務。

原圖翻譯使用 line2para 在本機分段。含 OCR 的可攜版已內建模型，其餘版本首次線上譯圖時按需下載約 3 MB；離線前可將模型放入 `ocr/`。[模型與離線準備](line2para.md)

截圖框選後，可在工具列「更多」選單中選擇「翻譯目前選取範圍」；未安裝 OCR 時會開啟模組安裝設定。

第二階段支援系統匣「翻譯剪貼簿」「截圖翻譯」，以及控制頁中三個預設未綁定的翻譯快速鍵。CLI：`sniplite translate --text "Hello" --to zh-TW --json`；亦支援 `--clipboard`、UTF-8 `--stdin`、`--image`（需 OCR）、`--list` 與 Ctrl+C 取消。`--window` / `--capture` 僅啟動介面。

[配置示例与接口说明](translation.md)。

## 偏好設定

預設主工具列依序顯示矩形、橢圓、直線、箭頭、畫筆、螢光筆、馬賽克、文字，以及復原、貼圖、文字辨識（需 OCR 模組）、長截圖、錄影、更多、儲存、取消、複製。重做及次要工具、功能收在「更多」中；儲存固定在取消左側，複製使用雙頁圖示。關閉「摺疊工具列」可展開全部已啟用項目，包括重做。既有自訂版面會保留，可還原截圖頁預設值以套用新的預設顯示項目。

在「偏好設定 → 截圖 → 標註工具列」選取矩形、橢圓等工具，用「上移」「下移」調整順序，或關閉「啟用所選工具」。設定會在下次截圖時生效。調整順序會保留原快速鍵，關閉工具也會停用它的快速鍵。

偏好設定改用左側導覽，分為一般、截圖、貼圖、錄影、取色器、文字辨識、翻譯、快速鍵、更新和關於十頁，支援淺色、深色及跟隨系統主題。錄影頁可設定 MP4/GIF、影格率、音訊、倒數、游標和點擊高亮。通知區域選單只在有貼圖時顯示貼圖子選單，錄影中可暫停、繼續或結束；標尺、邊緣刻度尺和十字線集中在標尺子選單。更新和關於位於偏好設定。`sniplite settings record` 可直接開啟錄影頁，也支援 `capture`、`pin`、`picker`、`hotkeys`、`ocr`、`translate`、`update`、`about`。

## 自己編譯

裝好 [w64devkit](https://github.com/skeeto/w64devkit)（或其他 MinGW-w64），把它的 `bin` 資料夾加進 PATH，然後執行 `build.bat`，程式會產生在 `build` 資料夾裡。原始碼在 `src` 裡：要快的部分是組合語言檔案（`.S`），由 gcc 呼叫 GNU 組譯器組譯，其餘是 C 檔案（`.c`）。不連結 C 執行階段程式庫，只用到 Windows 內建的系統程式庫。

## 授權

[MIT](../LICENSE)

## 第三方開源元件

sniplite 本身只用到 Windows 內建的系統程式庫。選用的文字辨識模組是他人的成果，原樣提供，並附帶它們的授權條款或其連結（在模組的 `ocr` 資料夾裡，也在[模組的發布頁](https://github.com/MrTangLuyao/sniplite/releases/tag/ocr-2)）：

- [ONNX Runtime](https://github.com/microsoft/onnxruntime) 1.26.0，Copyright (c) Microsoft Corporation，MIT 授權
- ONNX Runtime 需要的 [Microsoft Visual C++](https://learn.microsoft.com/cpp/windows/redistributing-visual-cpp-files) 執行階段程式庫 14.51.36247（`msvcp140.dll`、`msvcp140_1.dll`、`vcruntime140.dll`、`vcruntime140_1.dll`），Copyright (c) Microsoft Corporation，不是開源軟體，依 Microsoft 的[授權條款](https://visualstudio.microsoft.com/license-terms/)轉散發
- [PaddleOCR](https://github.com/PaddlePaddle/PaddleOCR) 的 PP-OCRv6 模型，Copyright (c) PaddlePaddle Authors，Apache 2.0 授權
- 模型的 ONNX 格式來自 [RapidOCR](https://github.com/RapidAI/RapidOCR)，Apache 2.0 授權
