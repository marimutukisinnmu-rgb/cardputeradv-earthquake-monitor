# Cardputer-Adv Earthquake Monitor

M5Stack Cardputer-Adv 向けのローカル振動観測・P2P地震情報表示プロジェクト。

> [!WARNING]
> 学習・実験用です。BMI270の値や本ソフトの簡易振動指標は、気象庁の正式な震度・地震情報ではありません。防災・避難判断には気象庁や自治体の公式情報を使用してください。

## 実装状況

| 機能 | 状態 |
|---|---|
| PlatformIO / Arduino構成 | 初期構成 |
| LCD・キーボード | 実装 |
| BMI270 3軸データ表示 | 実装 |
| P2P API v2 / code 551 | 15秒間隔HTTP取得 |
| microSD履歴保存 | 未実装 |
| JMA計測震度アルゴリズム | 未実装・検証待ち |
| Mj / Mw推定 | 研究段階 |

## 対象ハードウェア

- Cardputer-Adv (K132-ADV)
- ESP32-S3FN8 / 8MB Flash / PSRAMなし
- ST7789V2 240×135 LCD
- BMI270、Wi-Fi、microSD

## 開発環境

VS Code + PlatformIO IDE、Arduino framework、M5Cardputer、ArduinoJson 7。

platformio.ini は M5Stack公式 Cardputer-Adv ページ掲載の PlatformIO 設定をベースにしています。

- ビルド: pio run
- 書き込み: pio run -t upload
- シリアル: pio device monitor

## Wi-Fi設定

include/secrets.example.h を src/secrets.h にコピーし、WIFI_SSID / WIFI_PASSWORD を設定してください。src/secrets.h はGit管理対象外です。

## キー操作

| キー | 動作 |
|---|---|
| 1 / 2 / 3 / 4 | HOME / EARTHQUAKE / SENSOR LAB / ABOUT |
| Enter | HOMEとEARTHQUAKEを切替 |
| R | P2P情報を手動更新 |

## P2P地震情報 API

GET https://api.p2pquake.net/v2/history?codes=551&limit=10 を使用。API仕様上 /history はIPあたり60リクエスト/分。本実装は通常15秒間隔（約4回/分）で取得します。取得対象は地震情報コード551です。

仕様: https://www.p2pquake.com/develop/json_api_v2/

## ローカルセンサー値

M5.Imu.getImuData() から加速度をg単位で取得します。画面の Dynamic は加速度ベクトルの大きさから低速追従ベースラインを引いた簡易指標です。計測震度ではありません。

JMA計測震度は3軸の周波数フィルタと0.3秒条件などを含みます。単純な加速度最大値やDynamic値を震度として表示しません。

初期版のセンサー取得はM5UnifiedのIMU更新APIを利用するもので、厳密な100/200Hzロガーとして保証されません。研究用波形記録ではODR/FIFO/タイムスタンプを別途実装・検証します。

## 画面

- HOME: Wi-Fi状態、最新地震、簡易ローカル振動値
- EARTHQUAKE: P2P地震情報の概要
- SENSOR LAB: BMI270 3軸値と簡易指標
- ABOUT: 実験上の注意

通常ループでは画面全体を毎回消去せず、画面切替時に全体描画し、センサー画面は一定間隔で更新します。

## 既知の制限

- 初版は実機コンパイル・動作確認前。まず pio run でビルド確認してください。
- HTTPSはプロトタイプとして証明書検証を省略しています。公開・常用前にCA証明書検証へ変更してください。
- HTTP取得は同期処理のため、取得中はUI/キー更新が短時間止まる場合があります。
- P2P情報には遅延・欠落・通信障害の可能性があります。
- microSDログ、JMA計測震度処理、EEW/津波情報表示は次段階です。

## 次の開発項目

- [ ] 実機ビルド・起動確認
- [ ] Wi-Fi再接続状態の表示
- [ ] P2P 552/556対応とID重複排除
- [ ] 非同期通信
- [ ] SD CSVロガー（SPI共有に注意）
- [ ] タイムスタンプ付き加速度サンプリング
- [ ] JMA計測震度フィルタ実装とテスト
- [ ] K-NET/KiK-net公開波形で検証

## License

MIT
