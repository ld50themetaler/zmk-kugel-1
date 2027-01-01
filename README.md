# ZMK Config for Kugel-1 (BLE Micro Pro Dedicated)

Kugel-1 自作キーボード用の **BLE Micro Pro (BMP)** 専用 ZMK Firmware リポジトリです。  
Bluetooth Low Energy (BLE) および USB で動作し、**ZMK Studio** によるグラフィカルなキーマップ変更、**Prospector Scanner** による外付けステータス表示、単三乾電池のバッテリー残量監視、スマートな PCB LED インジケーター、トラックボールの10度刻み角度調整＆NVS永続化など、自作キーボードならではの高度な機能に完全対応しています。

キーマップは **ZMK Studio** / **DYA Studio** と **Keymap Editor** で編集できます。トラックボールの各種設定も DYA Studio から変更・同期できます。  
最新の安定版ファームウェアは [Releases](https://github.com/ld50themetaler/zmk-kugel-1/releases) からダウンロードできます。

**ブランチについて**: `main` が安定版、`dev` が検証版です。新しい機能はdevで確認してからmainへ統合します。

---

## 🚀 ハードウェア構成と主な特徴

- **MCU / ボード**: BLE Micro Pro (nRF52840 / BL654)
- **キーマトリックス (QMK 準拠の完全タイマー駆動・超堅牢スキャン)**:
  - 3個の MCP23S17（SPI接続 IO エキスパンダ、HAEN アドレス方式）による 43キーダイレクトスキャン
  - Kugel-1 専用 ZMK Kscan ドライバ (`zmk,kscan-kugel`) により、打鍵中 5ms / 待機時 50ms のポーリングで高速打鍵時も一切ハングしない安定動作を実現
- **ポインティングデバイス (トラックボール)**:
  - **PixArt PAW3204 (Bit Trade One ADTB7M)** 1U トラックボール（標準・動作確認済み）
  - **📐 動作方向（角度）10度刻み調整機能**:
    - キーボード中央のボールに右手を斜めに伸ばした際の自然な手の向きに合わせて、上下左右の軸を 10度刻みで左右に傾き補正可能
    - Adjust レイヤーのキー操作で調整・リセットでき、設定値はマイコン内蔵 Flash (NVS) に自動永続化
  - **直感的なマウス操作レイヤー**:
    - デフォルトレイヤーの `.` キー長押しで素早く `MOUSE` レイヤーに切り替え、右手ホームポジション周辺（`U`=左クリック、`O`=右クリック、`P`=中クリック）でシームレスに操作可能
  - **モーメンタリ・スクロール (`&tb TB_SCRL_MOM`)**:
    - `MOUSE` レイヤー中に Lower キーを押している間だけスクロールモードに移行し、離すと即座にポインター移動に戻る快適な操作感
  - **オートマウスレイヤー機能**: ボールを回すと自動的に `MOUSE` レイヤーへ遷移し、停止800msまたはタイピング再開で即時復帰
  - **スナイパーモード**: `SNIPE` レイヤー突入時に超低速（通常の3倍遅い精密除数）へ自動減速
  - **超高精度・極低速スムース追従（端数累積バッファ & 200Hz ポーリング）**:
    - **端数累積バッファ (Fractional Accumulator)**: 整数除算の切り捨てバグを解消し、小数の余りを次回ループへキャリーオーバー。0.6xなどの減速時や極低速エイム時でも1ドット単位で滑らかにリニア追従
    - **高速ポーリング & アイドル判定最適化**: 通常時 200Hz（5ms）のハイレートでサンプリングし、1秒間完全停止するまで 40Hz への省電力移行を防止
    - **BLE 高速接続インターバル**: Bluetooth 接続時も 7.5ms〜15ms（66〜133Hz）の高速通信で描画コマ落ちを防止
  - **ソフトスムージング（EMAフィルタ）＆ LED 点滅通知**:
    - ボールの微小な物理的ひっかかりを抑える指数移動平均フィルタを実装
    - Adjust レイヤーの `&tb_smooth_tog` でいつでも **ON（しっとり重厚感）⇄ OFF（キレとダイレクト感）** をトグル切り替え可能（初期値: OFF、NVS自動永続化）
    - 切り替え時に PCB LED が光って状態を即座に通知（**ON: 2回点滅「ピピッ」 / OFF: 1回短点滅「ピッ」**）
  - **ポインター加速度（Mouse Acceleration）**: 2次関数スムーズ加速の ON/OFF トグル対応
- **単三乾電池（1本）バッテリー残量管理**:
  - リポジトリ内の `drivers/sensor/non_lipo_battery/` に内製化したドライバで監視（外部モジュール依存なし）
  - QMK 純正設定に合わせた電圧測定レンジ（800mV = 0%、1300mV = 100%）により、単三アルカリ乾電池および NiMH（エネループ）の正確な残量を Windows / OS の Bluetooth Battery Service (BAS) へリアルタイム報告
  - USB 接続時は保護回路による電圧降下を検出し、100%（外部電源駆動）としてスマートにフォールバック表示
- **スマート PCB ステータス LED (D100 / P0.08)**:
  - 🔌 **USB接続時 / 電池駆動時**: 通常時は完全消灯（作業を邪魔しない静音・目に優しい仕様）
  - 🐭 **オートマウス（MOUSE レイヤー滞在時）LED 演出**:
    - ボールを回して MOUSE レイヤーに入っている間、設定したモードで美しく演出（退出すれば即座に消灯）
    - **Mode 0 (OFF)**: 消灯（完全省電力）
    - **Mode 1 (DIM)**: 10% デューティ比のほんのり優しい弱点灯（眩しくなく電池消費も実質ゼロ）
    - **Mode 2 (BREATHE)**: 蛍のように約2.4秒周期で「ふわ〜っ…ふわ〜っ…」と呼吸するように明滅する極上の癒やし演出（消灯フェーズも完全消灯せず、ごく微小な優しい光をキープ）
    - Adjust レイヤーの `&ind IND_AM_LED` で **OFF $\to$ DIM $\to$ BREATHE $\to$ OFF** を順番に切り替え可能（キー押下時に手元で即座に光り方をプレビュー確認、設定値は NVS に自動永続化）
  - 📊 **Adjustレイヤーによるオンデマンド表示**:
    - `&ind IND_BLE`: プロファイル番号（1〜5回短点滅）＋ 接続状態（接続中なら末尾に600ms長点灯）
    - `&ind IND_BAT`: 4段階バッテリー残量パルス表示（4回: 75%以上、3回: 50〜74%、2回: 25〜49%、1回長点滅: 25%未満）
    - `&ind IND_ALL`: BLE表示 $\to$ 800ms休止 $\to$ バッテリー表示を連続シーケンス表示
    - `&ind IND_AM_LED`: オートマウス LED モード切り替え ＆ プレビュー
  - 🔄 **BLEプロファイル切り替え連動**: `&bt BT_SEL 0`〜`4` 押下時にも、自動的に切り替え先スロット番号分 LED が点滅フィードバック
- **Prospector Scanner ステータス表示連携**:
  - `prospector-zmk-module` により、BLE Advertisement 経由で外付けディスプレイ端末（Prospector Scanner）へキーボード名、レイヤー、プロファイル、バッテリー残量、WPM などをリアルタイム配信
- **ZMK Studio / DYA Studio 完全対応**:
  - 実機のエルゴノミクス曲線を 1:1 で再現した物理キーレイアウト定義 (`key_physical_attrs`)
  - USB / BLE 双方でのリアルタイムかつグラフィカルなキーマップ変更に対応
  - **DYA Studio**（cormoran氏の `main+dya` フォーク＋各種モジュール）により、ランタイムコンボ／マクロ／タップダンス等の編集に対応
  - トラックボール設定9項目（速度・スクロール感度・加速ON/OFFと強さ・スムージング・角度・オートマウスON/OFFと持続時間・LEDモード）を `kugel_tb` カスタム設定として双方向同期（Adjustレイヤーでの変更もStudio側へ反映、NVS永続化）
- **Torabo-tsuki互換マウスクリックコンボ**:
  - 左右クリック／ホイールクリックのコンボ6個を初期登録（DYA Studioで変更可能）
- **ディープスリープ**:
  - 15分無操作でディープスリープへ移行（`CONFIG_ZMK_SLEEP=y`、PAW3204の電源極性修正とLED消灯処理込み）

---

## 📁 ディレクトリ構成

```
.
├── boards/arm/ble_micro_pro/       # BLE Micro Pro ボード定義一式 (HWMv2)
│   ├── board.cmake / board.yml / pre_dt_board.cmake
│   ├── ble_micro_pro.yml
│   ├── ble_micro_pro_nrf52840.dts  # UART0解放・AIN3単三電池・GPIOアサイン
│   ├── ble_micro_pro_nrf52840_defconfig
│   ├── Kconfig / Kconfig.ble_micro_pro / Kconfig.defconfig
│   └── arduino_pro_micro_pins.dtsi / ble_micro_pro-pinctrl.dtsi
├── drivers/
│   ├── kugel_dya_settings.c        # DYA Studio カスタム設定 (kugel_tb 9項目) 同期
│   ├── kscan/
│   │   └── kscan_kugel.c           # Kugel-1 MCP23S17 HAEN スキャンドライバ (完全タイマー駆動)
│   ├── indicator/
│   │   ├── kugel_indicator.c       # PCB LED 制御ドライバ (オートマウス演出/ステータス表示)
│   │   ├── kugel_indicator.h
│   │   └── behavior_indicator.c    # &ind カスタムビヘイビア実装
│   └── sensor/
│       ├── paw3204/                # PAW3204 ドライバ・角度調整・加速・Behavior一式
│       │   ├── paw3204.c / paw3204.h
│       │   ├── paw3204_control.c / paw3204_control.h
│       │   └── behavior_trackball.c
│       ├── non_lipo_battery/
│       │   └── non_lipo_battery.c  # 単三電池監視ドライバ (内製化)
│       └── adns7530/               # ADNS7530 ドライバ (現行ビルドでは未使用)
├── dts/bindings/
│   ├── kscan/
│   │   └── zmk,kscan-kugel.yaml    # Kscan DTS バインディング
│   ├── sensor/
│   │   ├── bto,paw3204.yaml        # PAW3204 DTS バインディング
│   │   ├── zmk,non-lipo-battery.yaml # 単三電池監視 DTS バインディング
│   │   └── adns,adns7530.yaml      # ADNS7530 DTS バインディング
│   └── behaviors/
│       ├── zmk,behavior-trackball.yaml # トラックボール制御 Behavior バインディング
│       └── zmk,behavior-indicator.yaml # LEDインジケータ Behavior バインディング
├── include/dt-bindings/zmk/
│   ├── trackball.h                 # トラックボール操作用コマンド定義ヘッダー
│   └── indicator.h                 # LEDインジケータ操作用コマンド定義ヘッダー
├── config/
│   ├── west.yml                    # 外部モジュール管理 (cormoran ZMK main+dya、DYA系モジュール、Prospector v2.2.3)
│   ├── kugel.keymap                # キーマップ定義（正本）
│   ├── info.json / kugel.json      # Keymap Editor 用レイアウト定義
│   └── boards/shields/kugel/
│       ├── Kconfig.shield / Kconfig.defconfig
│       ├── kugel.zmk.yml           # ZMK Studio レイアウト定義メタデータ
│       ├── kugel.dtsi              # 物理レイアウト・ハードウェア接続定義
│       ├── kugel.overlay           # ピンアサイン・SPIマッピング
│       └── kugel.conf              # Kconfig 設定 (BLE/Pointing/Studio/Battery/Prospector)
├── .github/workflows/
│   ├── build.yml                   # GitHub Actions 自動ビルドワークフロー
│   └── release.yml                 # タグ push でリリース作成
├── build-local.sh                  # ローカル WSL + Docker ビルドスクリプト（ポータブル）
├── build-local.bat                 # Windows 用ワンクリックビルドバッチ（汎用化済み）
├── build.yaml                      # ビルドマトリックス (ble_micro_pro)
├── CMakeLists.txt / Kconfig        # モジュールビルド設定
├── LICENSE                         # MIT License
└── zephyr/module.yml               # Zephyr モジュールエントリー
```

---

## ⌨️ レイヤー構成

- **Layer 0: Default**
  - 基本英字入力（Dvorak配列）
  - 右手親指キーでのマウスクリック（`LCLK`, `RCLK`）
  - `.` キー長押しで **Layer 4 (Mouse)** へクイック移行
  - `,` キー長押しで **Layer 5 (Snipe)** へクイック移行
  - `Q` / `V` キー長押しで **Layer 6 (Scroll)** へ移行（押している間トラックボールがスクロール）
- **Layer 1: Lower**
  - F1〜F12・カーソル移動・Home/End/PageUp/PageDown など
- **Layer 2: Raise**
  - 数字・記号入力
- **Layer 3: Adjust**
  - **BLE プロファイル切り替え**: `&bt BT_SEL 0`〜`4`（切り替え時に該当プロファイル番号をLED自動点滅フィードバック）
  - **LED ステータスインジケータ**:
    - `&ind IND_BLE`: 接続先・接続状態表示
    - `&ind IND_BAT`: 4段階バッテリー残量表示
    - `&ind IND_ALL`: 総合ステータス表示
    - `&ind IND_AM_LED`: オートマウス LED モード切り替え（OFF / DIM / BREATHE）＆ プレビュー演出
  - **USB / BLE 出力トグル / クリア**: `&bt BT_CLR`, `&bt BT_CLR_ALL`
  - **トラックボール制御**:
    - 速度調整: `&tb TB_SPD_UP` / `&tb TB_SPD_DN`（16段階）
    - スクロール感度調整: `&tb TB_SCRL_UP` / `&tb TB_SCRL_DN`（6段階）
    - 角度調整: `&tb TB_ROT_CW`（時計回り+10°） / `&tb TB_ROT_CCW`（反時計回り-10°） / `&tb TB_ROT_RES`（0°リセット）
    - オートマウス持続時間調整: `&tb TB_AM_TIME_UP`（+100ms延長） / `&tb TB_AM_TIME_DN`（-100ms短縮） / `&tb TB_AM_TIME_RES`（800msリセット）（調整範囲: 200ms〜3000ms）
    - 2次関数スムーズ加速ON/OFF: `&tb TB_ACCEL_TOG`
    - 加速の強さ調整: `&tb_accel_up` / `&tb_accel_dn` / `&tb_accel_res`（5段階）
    - ソフトスムージングON/OFF: `&tb TB_SMOOTH_TOG`（ON: 2回点滅「ピピッ」 / OFF: 1回短点滅「ピッ」）
    - オートマウス有効/無効: `&tb TB_AM_TOG`
    - ※すべての設定値は NVS に自動永続化されます。
- **Layer 4: Mouse**
  - トラックボール操作または `.` キー長押しで突入
  - ホームポジション周辺でマウス操作: `U`（左クリック）、`O`（右クリック）、`P`（中クリック）
  - `Lower` キーを押している間: **モーメンタリ・スクロール (`&tb TB_SCRL_MOM`)**
  - 進む / 戻る、スナイパー、スクロールトグルキーを配置
- **Layer 5: Snipe**
  - 超低速・精密エイムモード（通常の 1/3 の速度）
- **Layer 6: Scroll**
  - `Q` / `V` 長押しで移行するトラックボールスクロールレイヤー
- **Layer 7**
  - 全キー透過の予備レイヤー（ZMK Studio / Keymap Editorでの拡張用）

---

## 🛠️ ローカルでのビルド方法 (WSL + Docker)

スクリプトはユーザー環境に依存しない汎用的な設計になっています。

### 1. Windows の場合
リポジトリ直下の **`build-local.bat`** をダブルクリックして実行します。  
（WSL 内の Docker コンテナが自動起動し、ファームウェアをコンパイルします）

### 2. WSL / Linux の場合
ターミナルから以下のコマンドを実行します：
```bash
./build-local.sh
```

ビルドが完了すると、`build/artifacts/` フォルダ内にファームウェアが生成されます：
- **`build/artifacts/kugel_ble_micro_pro.uf2`**

---

## 📥 書き込み手順

1. **リセットボタンを押しながら**、BLE Micro Pro を USB ケーブルで PC に接続します。  
   （※すでに接続済みの場合は、Adjustレイヤーの `&bootloader` キーを押すか、1200bps touch 経由でもブートローダーへ入れます）
2. PC に認識されたドライブ（**`BLEMICROPRO`**）に、生成された `build/artifacts/kugel_ble_micro_pro.uf2` をドラッグ＆ドロップします。
3. 書き込みが完了すると、自動的に再起動して Kugel-1 として動作を開始します。

---

## ⚠️ 電源管理とスリープに関する技術メモ (Known Issue / Memo)

### ディープスリープについて
以前は、Zephyr 4.1 ベースの ZMK main において **ZMK Studio（`CONFIG_ZMK_STUDIO=y`）と
ディープスリープ（`CONFIG_ZMK_SLEEP=y`）を同時に有効にすると、スリープ移行時に
電源管理まわりでハングアップしてキー復帰できなくなる不具合**
（上流 GitHub Issues #3195, #3207）があったため、ディープスリープをオフにして
System ON 省電力アイドル待機（WFI）で運用していました。

現在は PAW3204 の電源極性修正とスリープ時の LED 消灯処理を入れた上で
**ディープスリープを有効化**しています（15分無操作で移行、
`CONFIG_ZMK_IDLE_SLEEP_TIMEOUT=900000`）。

---

## 📄 ライセンス

[MIT License](LICENSE) です。依存する ZMK 本体および外部モジュールは
それぞれのライセンスに従います。
