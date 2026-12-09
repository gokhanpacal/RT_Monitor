<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="ja" sourcelanguage="en">
<context>
    <name>Diagnostics</name>
    <message>
        <source>%1 (kernel %2, %3)</source>
        <translation>%1 (カーネル %2、%3)</translation>
    </message>
    <message>
        <source>USB debug devices:</source>
        <translation>USB デバッグデバイス:</translation>
    </message>
    <message>
        <source>%1:%2%3  %4  [%5]  driver=%6  WinUSB=%7</source>
        <translation>%1:%2%3  %4  [%5]  ドライバ=%6  WinUSB=%7</translation>
    </message>
    <message>
        <source>no</source>
        <comment>WinUSB=no</comment>
        <translation>なし</translation>
    </message>
    <message>
        <source>yes</source>
        <comment>WinUSB=yes</comment>
        <translation>あり</translation>
    </message>
    <message>
        <source>Could not list the USB devices: %1</source>
        <translation>USB デバイスを列挙できませんでした: %1</translation>
    </message>
    <message>
        <source>(none)</source>
        <translation>(なし)</translation>
    </message>
    <message>
        <source>Connected probes: %1</source>
        <translation>接続されたプローブ: %1</translation>
    </message>
    <message>
        <source>Warning: %1</source>
        <translation>警告: %1</translation>
    </message>
    <message>
        <source>ELF: %1 -&gt; %2 variables</source>
        <translation>ELF: %1 -&gt; 変数 %2 個</translation>
    </message>
    <message>
        <source>Could not read the ELF: %1</source>
        <translation>ELF を読み込めませんでした: %1</translation>
    </message>
</context>
<context>
    <name>Elf</name>
    <message>
        <source>The DWARF data is corrupt (%1).</source>
        <translation>DWARF データが壊れています (%1)。</translation>
    </message>
    <message>
        <source>Unsupported DWARF form (0x%1).</source>
        <translation>未対応の DWARF 形式です (0x%1)。</translation>
    </message>
    <message>
        <source>The ELF file is corrupt or incomplete.</source>
        <translation>ELF ファイルが壊れているか不完全です。</translation>
    </message>
    <message>
        <source>Could not open the file: %1
%2</source>
        <translation>ファイルを開けませんでした: %1
%2</translation>
    </message>
    <message>
        <source>This is not an ELF file: %1</source>
        <translation>ELF ファイルではありません: %1</translation>
    </message>
    <message>
        <source>Unknown ELF class.</source>
        <translation>不明な ELF クラスです。</translation>
    </message>
    <message>
        <source>Big-endian ELF files are not supported.</source>
        <translation>ビッグエンディアンの ELF ファイルには対応していません。</translation>
    </message>
    <message>
        <source>Unsupported compressed section: %1</source>
        <translation>未対応の圧縮セクションです: %1</translation>
    </message>
    <message>
        <source>Could not decompress the section: %1</source>
        <translation>セクションを展開できませんでした: %1</translation>
    </message>
    <message>
        <source>&lt;anonymous&gt;</source>
        <translation>&lt;無名&gt;</translation>
    </message>
    <message>
        <source>The ELF file has no debug (DWARF) information. Build the project with -g.</source>
        <translation>ELF ファイルにデバッグ (DWARF) 情報がありません。-g を付けてビルドしてください。</translation>
    </message>
</context>
<context>
    <name>LogPanel</name>
    <message>
        <source>Connection and Log</source>
        <translation>接続とログ</translation>
    </message>
    <message>
        <source>Refresh</source>
        <translation>更新</translation>
    </message>
    <message>
        <source>Search for connected probes again</source>
        <translation>接続されたプローブを再検索</translation>
    </message>
    <message>
        <source>J-Link only: device name (e.g. STM32F407VG, STM32G474RE).
&apos;cortex_m&apos; connects as a generic Cortex-M.
ST-Link and CMSIS-DAP do not use this field.</source>
        <translation>J-Link 専用：デバイス名（例: STM32F407VG、STM32G474RE）。
&apos;cortex_m&apos; は汎用 Cortex-M として接続します。
ST-Link と CMSIS-DAP はこの欄を使いません。</translation>
    </message>
    <message>
        <source>Probe:</source>
        <translation>プローブ:</translation>
    </message>
    <message>
        <source>Target:</source>
        <translation>ターゲット:</translation>
    </message>
    <message>
        <source>Period:</source>
        <translation>周期:</translation>
    </message>
    <message>
        <source>Log folder:</source>
        <translation>ログフォルダ:</translation>
    </message>
    <message>
        <source>Standard  ( ,  and  . )</source>
        <translation>標準  ( ,  と  . )</translation>
    </message>
    <message>
        <source>Excel TR  ( ;  and  , )</source>
        <translation>Excel TR  ( ;  と  , )</translation>
    </message>
    <message>
        <source>■  Stop Logging</source>
        <translation>■  ログ停止</translation>
    </message>
    <message>
        <source>▶  Start Logging</source>
        <translation>▶  ログ開始</translation>
    </message>
    <message>
        <source>No probe found — is an ST-Link / J-Link / CMSIS-DAP plugged in?</source>
        <translation>プローブが見つかりません — ST-Link / J-Link / CMSIS-DAP は接続されていますか?</translation>
    </message>
    <message>
        <source>Choose the log folder</source>
        <translation>ログフォルダを選択</translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <source>Ready</source>
        <translation>準備完了</translation>
    </message>
    <message>
        <source>Open ELF…</source>
        <translation>ELF を開く…</translation>
    </message>
    <message>
        <source>Reload</source>
        <translation>再読み込み</translation>
    </message>
    <message>
        <source>Reads the ELF again after the firmware was rebuilt, keeping the selected variables.</source>
        <translation>ファームウェアの再ビルド後に ELF を読み直します。選択した変数はそのまま残ります。</translation>
    </message>
    <message>
        <source>Light theme</source>
        <translation>ライトテーマ</translation>
    </message>
    <message>
        <source>Dark theme</source>
        <translation>ダークテーマ</translation>
    </message>
    <message>
        <source>Color theme</source>
        <translation>カラーテーマ</translation>
    </message>
    <message>
        <source>Language</source>
        <translation>言語</translation>
    </message>
    <message>
        <source>No ELF file selected</source>
        <translation>ELF ファイルが選択されていません</translation>
    </message>
    <message>
        <source>built: %1</source>
        <translation>ビルド: %1</translation>
    </message>
    <message>
        <source>A log is running. Stop it and quit?</source>
        <translation>ログを記録中です。停止して終了しますか?</translation>
    </message>
    <message>
        <source>Choose an ELF file</source>
        <translation>ELF ファイルを選択</translation>
    </message>
    <message>
        <source>ELF (*.elf *.axf *.out);;All files (*)</source>
        <translation>ELF (*.elf *.axf *.out);;すべてのファイル (*)</translation>
    </message>
    <message>
        <source>Reading ELF: %1 …</source>
        <translation>ELF を読み込み中: %1 …</translation>
    </message>
    <message>
        <source>Reading ELF… %1/%2 compilation units</source>
        <translation>ELF を読み込み中… %1/%2 コンパイル単位</translation>
    </message>
    <message>
        <source>Could not read the ELF</source>
        <translation>ELF を読み込めませんでした</translation>
    </message>
    <message>
        <source>Global/static variables found: %1</source>
        <translation>グローバル/静的変数: %1 個</translation>
    </message>
    <message>
        <source>Some variables were not found</source>
        <translation>一部の変数が見つかりません</translation>
    </message>
    <message>
        <source>Variables that are not in the new ELF were removed from the list:</source>
        <translation>新しい ELF にない変数をリストから削除しました:</translation>
    </message>
    <message>
        <source>The variable list cannot change while logging. Stop the log first.</source>
        <translation>ログ記録中は変数リストを変更できません。先にログを停止してください。</translation>
    </message>
    <message>
        <source>The plot shows at most %1 variables. Untick the &apos;Plot&apos; box of one first.</source>
        <translation>グラフに表示できる変数は最大 %1 個です。先にどれかの&apos;グラフ&apos;のチェックを外してください。</translation>
    </message>
    <message>
        <source>Stopping…</source>
        <translation>停止中…</translation>
    </message>
    <message>
        <source>Open an ELF file first.</source>
        <translation>先に ELF ファイルを開いてください。</translation>
    </message>
    <message>
        <source>Tick at least one variable to log.</source>
        <translation>ログに記録する変数を 1 つ以上チェックしてください。</translation>
    </message>
    <message>
        <source>No probe is connected. Plug in the probe and press &apos;Refresh&apos;.</source>
        <translation>プローブが接続されていません。プローブを接続して&apos;更新&apos;を押してください。</translation>
    </message>
    <message>
        <source>Log folder</source>
        <translation>ログフォルダ</translation>
    </message>
    <message>
        <source>Could not create the folder:
%1</source>
        <translation>フォルダを作成できませんでした:
%1</translation>
    </message>
    <message>
        <source>Connecting…</source>
        <translation>接続中…</translation>
    </message>
    <message>
        <source>● Recording  %1 samples  ·  %2 Hz  ·  %3 reads/sample  ·  %4 errors  ·  %5</source>
        <translation>● 記録中  %1 サンプル  ·  %2 Hz  ·  %3 回読み出し/サンプル  ·  %4 エラー  ·  %5</translation>
    </message>
    <message>
        <source>(last error: %1)</source>
        <translation>(最後のエラー: %1)</translation>
    </message>
    <message>
        <source>Error: %1</source>
        <translation>エラー: %1</translation>
    </message>
    <message>
        <source>Log stopped</source>
        <translation>ログが停止しました</translation>
    </message>
    <message>
        <source>Log finished: %1 samples, %2 s, avg. %3 Hz  →  %4</source>
        <translation>ログ完了: %1 サンプル、%2 秒、平均 %3 Hz  →  %4</translation>
    </message>
</context>
<context>
    <name>PlotPanel</name>
    <message>
        <source>All</source>
        <translation>すべて</translation>
    </message>
    <message>
        <source>%1 min</source>
        <translation>%1 分</translation>
    </message>
    <message>
        <source>Time span shown while following</source>
        <translation>追従中に表示する時間幅</translation>
    </message>
    <message>
        <source>Follow</source>
        <translation>追従</translation>
    </message>
    <message>
        <source>Show the newest samples: the plot scrolls while logging.
Turns off when you zoom or pan.</source>
        <translation>最新のサンプルを表示: ログ記録中はグラフがスクロールします。
ズームやパンをすると解除されます。</translation>
    </message>
    <message>
        <source>Auto Y</source>
        <translation>自動 Y</translation>
    </message>
    <message>
        <source>Scale the Y axis to the visible values</source>
        <translation>Y 軸を表示中の値に合わせる</translation>
    </message>
    <message>
        <source>Reset View</source>
        <translation>表示をリセット</translation>
    </message>
    <message>
        <source>Turns Follow and Auto Y back on</source>
        <translation>追従と自動 Y を再びオンにします</translation>
    </message>
    <message>
        <source>Clear Cursors</source>
        <translation>カーソルを消去</translation>
    </message>
    <message>
        <source>Variable</source>
        <translation>変数</translation>
    </message>
    <message>
        <source>Cursor 1</source>
        <translation>カーソル 1</translation>
    </message>
    <message>
        <source>Cursor 2</source>
        <translation>カーソル 2</translation>
    </message>
    <message>
        <source>Left click: Cursor 1  ·  Right click: Cursor 2  ·  drag a cursor to move it
Wheel: zoom time  ·  Ctrl+Wheel: zoom Y
Drag with the middle button or Ctrl+left button: pan</source>
        <translation>左クリック: カーソル 1  ·  右クリック: カーソル 2  ·  カーソルはドラッグで移動
ホイール: 時間をズーム  ·  Ctrl+ホイール: Y をズーム
中ボタンまたは Ctrl+左ボタンでドラッグ: パン</translation>
    </message>
    <message>
        <source>Plot</source>
        <translation>グラフ</translation>
    </message>
    <message>
        <source>Window:</source>
        <translation>表示幅:</translation>
    </message>
    <message>
        <source>Time (s)</source>
        <translation>時間 (s)</translation>
    </message>
    <message>
        <source>This variable is not in the last log</source>
        <translation>この変数は前回のログにありません</translation>
    </message>
    <message>
        <source>Place both cursors to measure Δt.</source>
        <translation>Δt を測るには両方のカーソルを置いてください。</translation>
    </message>
</context>
<context>
    <name>PlotView</name>
    <message>
        <source>No variables to plot: tick the &apos;Plot&apos; box in the table.</source>
        <translation>グラフに表示する変数がありません: 表の&apos;グラフ&apos;をチェックしてください。</translation>
    </message>
    <message>
        <source>The ticked variables are drawn here when a log starts.</source>
        <translation>ログを開始すると、チェックした変数がここに描画されます。</translation>
    </message>
</context>
<context>
    <name>Probe</name>
    <message>
        <source>target busy (WAIT)</source>
        <translation>ターゲットがビジー (WAIT)</translation>
    </message>
    <message>
        <source>access error (FAULT)</source>
        <translation>アクセスエラー (FAULT)</translation>
    </message>
    <message>
        <source>no response from the target (NO ACK)</source>
        <translation>ターゲットの応答なし (NO ACK)</translation>
    </message>
    <message>
        <source>SWD response %1</source>
        <translation>SWD 応答 %1</translation>
    </message>
    <message>
        <source>Could not open the CMSIS-DAP: %1</source>
        <translation>CMSIS-DAP を開けませんでした: %1</translation>
    </message>
    <message>
        <source>CMSIS-DAP (HID) write error: %1</source>
        <translation>CMSIS-DAP (HID) 書き込みエラー: %1</translation>
    </message>
    <message>
        <source>CMSIS-DAP (HID) read error: %1</source>
        <translation>CMSIS-DAP (HID) 読み出しエラー: %1</translation>
    </message>
    <message>
        <source>The probe does not respond (USB timeout).</source>
        <translation>プローブが応答しません (USB タイムアウト)。</translation>
    </message>
    <message>
        <source>The probe was disconnected (USB). %1</source>
        <translation>プローブとの接続が切れました (USB)。%1</translation>
    </message>
    <message>
        <source>Unexpected CMSIS-DAP response (command 0x%1).</source>
        <translation>CMSIS-DAP から予期しない応答がありました (コマンド 0x%1)。</translation>
    </message>
    <message>
        <source>Incomplete CMSIS-DAP response.</source>
        <translation>CMSIS-DAP の応答が不完全です。</translation>
    </message>
    <message>
        <source>SWD protocol error.</source>
        <translation>SWD プロトコルエラーです。</translation>
    </message>
    <message>
        <source>SWD access failed: %1.</source>
        <translation>SWD アクセスに失敗しました: %1。</translation>
    </message>
    <message>
        <source>CMSIS-DAP probe not found (%1). Is it connected?</source>
        <translation>CMSIS-DAP プローブが見つかりません (%1)。接続されていますか?</translation>
    </message>
    <message>
        <source>The CMSIS-DAP could not switch to SWD mode.</source>
        <translation>CMSIS-DAP を SWD モードに切り替えられませんでした。</translation>
    </message>
    <message>
        <source>Could not connect to the target MCU over SWD (%1). Check the cable, the target&apos;s power supply and the SWDIO/SWCLK/GND connections.</source>
        <translation>SWD でターゲット MCU に接続できませんでした (%1)。ケーブル、ターゲットの電源、SWDIO/SWCLK/GND の接続を確認してください。</translation>
    </message>
    <message>
        <source>Could not power up the target&apos;s debug unit.</source>
        <translation>ターゲットのデバッグユニットを起動できませんでした。</translation>
    </message>
    <message>
        <source>JLink_x64.dll not found (SEGGER J-Link Software is not installed)</source>
        <translation>JLink_x64.dll が見つかりません (SEGGER J-Link Software がインストールされていません)</translation>
    </message>
    <message>
        <source>The J-Link DLL has no %1 (old version?)</source>
        <translation>J-Link DLL に %1 がありません (古いバージョン?)</translation>
    </message>
    <message>
        <source>J-Link is not available: %1.</source>
        <translation>J-Link を使用できません: %1。</translation>
    </message>
    <message>
        <source>J-Link not found (%1). Is it connected, or in use by another program?</source>
        <translation>J-Link が見つかりません (%1)。接続されていますか? 他のプログラムが使用していませんか?</translation>
    </message>
    <message>
        <source>Could not open the J-Link: %1</source>
        <translation>J-Link を開けませんでした: %1</translation>
    </message>
    <message>
        <source>The J-Link did not accept the device name (%1): %2</source>
        <translation>J-Link がデバイス名を受け付けませんでした (%1): %2</translation>
    </message>
    <message>
        <source>The J-Link could not connect to the target MCU%1. Check the cable, the target&apos;s power supply and the device name in the &apos;Target&apos; field.</source>
        <translation>J-Link がターゲット MCU に接続できませんでした%1。ケーブル、ターゲットの電源、&apos;ターゲット&apos;欄のデバイス名を確認してください。</translation>
    </message>
    <message>
        <source>The address is outside 32 bits.</source>
        <translation>アドレスが 32 ビットの範囲外です。</translation>
    </message>
    <message>
        <source>Could not read address 0x%1%2.</source>
        <translation>アドレス 0x%1 を読み出せませんでした%2。</translation>
    </message>
    <message>
        <source>Simulation (ELF initial values)</source>
        <translation>シミュレーション (ELF の初期値)</translation>
    </message>
    <message>
        <source>Address 0x%1 is not in the ELF</source>
        <translation>アドレス 0x%1 は ELF にありません</translation>
    </message>
    <message>
        <source>Could not list the USB probes: %1</source>
        <translation>USB プローブを列挙できませんでした: %1</translation>
    </message>
    <message>
        <source>Could not list the J-Links: %1</source>
        <translation>J-Link を列挙できませんでした: %1</translation>
    </message>
    <message>
        <source>Unknown probe: %1</source>
        <translation>不明なプローブ: %1</translation>
    </message>
    <message>
        <source>error</source>
        <translation>エラー</translation>
    </message>
    <message>
        <source>could not read the target ID (IDCODE)</source>
        <translation>ターゲット ID (IDCODE) を読み出せません</translation>
    </message>
    <message>
        <source>AP wait (WAIT)</source>
        <translation>AP 待機 (WAIT)</translation>
    </message>
    <message>
        <source>AP access error (FAULT)</source>
        <translation>AP アクセスエラー (FAULT)</translation>
    </message>
    <message>
        <source>AP error</source>
        <translation>AP エラー</translation>
    </message>
    <message>
        <source>AP parity error</source>
        <translation>AP パリティエラー</translation>
    </message>
    <message>
        <source>DP wait (WAIT)</source>
        <translation>DP 待機 (WAIT)</translation>
    </message>
    <message>
        <source>DP access error (FAULT)</source>
        <translation>DP アクセスエラー (FAULT)</translation>
    </message>
    <message>
        <source>DP error</source>
        <translation>DP エラー</translation>
    </message>
    <message>
        <source>DP parity error</source>
        <translation>DP パリティエラー</translation>
    </message>
    <message>
        <source>AP write data error</source>
        <translation>AP 書き込みデータエラー</translation>
    </message>
    <message>
        <source>AP sticky error</source>
        <translation>AP スティッキーエラー</translation>
    </message>
    <message>
        <source>AP sticky overrun</source>
        <translation>AP スティッキーオーバーラン</translation>
    </message>
    <message>
        <source>invalid AP</source>
        <translation>無効な AP</translation>
    </message>
    <message>
        <source>status 0x%1</source>
        <translation>ステータス 0x%1</translation>
    </message>
    <message>
        <source>(no driver)</source>
        <translation>(ドライバなし)</translation>
    </message>
    <message>
        <source>No WinUSB driver found for %1. Install ST&apos;s ST-Link USB driver (STSW-LINK009).</source>
        <translation>%1 の WinUSB ドライバが見つかりません。ST の ST-Link USB ドライバ (STSW-LINK009) をインストールしてください。</translation>
    </message>
    <message>
        <source>ST-Link %1 failed: %2.</source>
        <translation>ST-Link の%1に失敗しました: %2。</translation>
    </message>
    <message>
        <source>This ST-Link firmware (%1) does not support SWD. Update the ST-Link firmware with STM32CubeProgrammer.</source>
        <translation>この ST-Link ファームウェア (%1) は SWD に対応していません。STM32CubeProgrammer で ST-Link のファームウェアを更新してください。</translation>
    </message>
    <message>
        <source>The ST-Link firmware is too old (%1, J24 or newer is needed). Update it with STM32CubeProgrammer.</source>
        <translation>ST-Link のファームウェアが古すぎます (%1、J24 以降が必要)。STM32CubeProgrammer で更新してください。</translation>
    </message>
    <message>
        <source>speed list</source>
        <translation>速度一覧の取得</translation>
    </message>
    <message>
        <source>speed setting</source>
        <translation>速度設定</translation>
    </message>
    <message>
        <source>ST-Link not found (%1). Is it connected?</source>
        <translation>ST-Link が見つかりません (%1)。接続されていますか?</translation>
    </message>
    <message>
        <source>No WinUSB driver found for the ST-Link. Install ST&apos;s ST-Link USB driver (STSW-LINK009).</source>
        <translation>ST-Link の WinUSB ドライバが見つかりません。ST の ST-Link USB ドライバ (STSW-LINK009) をインストールしてください。</translation>
    </message>
    <message>
        <source>Could not read address 0x%1: %2.</source>
        <translation>アドレス 0x%1 を読み出せませんでした: %2。</translation>
    </message>
    <message>
        <source>%1 (code %2)</source>
        <translation>%1 (コード %2)</translation>
    </message>
    <message>
        <source>Windows error</source>
        <translation>Windows エラー</translation>
    </message>
    <message>
        <source>The probe is in use by another program. Close the CubeIDE debug session or other programs that use the probe.</source>
        <translation>プローブは別のプログラムが使用中です。CubeIDE のデバッグセッションや、プローブを使う他のプログラムを閉じてください。</translation>
    </message>
    <message>
        <source>Could not open the probe: %1</source>
        <translation>プローブを開けませんでした: %1</translation>
    </message>
    <message>
        <source>Could not start WinUSB: %1</source>
        <translation>WinUSB を開始できませんでした: %1</translation>
    </message>
    <message>
        <source>The probe&apos;s USB endpoints were not found.</source>
        <translation>プローブの USB エンドポイントが見つかりません。</translation>
    </message>
    <message>
        <source>The probe is not open.</source>
        <translation>プローブが開かれていません。</translation>
    </message>
    <message>
        <source>USB write error: %1</source>
        <translation>USB 書き込みエラー: %1</translation>
    </message>
    <message>
        <source>Incomplete USB write (%1/%2 bytes).</source>
        <translation>USB 書き込みが不完全です (%1/%2 バイト)。</translation>
    </message>
    <message>
        <source>USB read error: %1</source>
        <translation>USB 読み出しエラー: %1</translation>
    </message>
    <message>
        <source>Incomplete response from the probe (%1/%2 bytes).</source>
        <translation>プローブからの応答が不完全です (%1/%2 バイト)。</translation>
    </message>
</context>
<context>
    <name>Sampler</name>
    <message>
        <source>The probe returned incomplete data.</source>
        <translation>プローブから返されたデータが不完全です。</translation>
    </message>
    <message>
        <source>Could not open the CSV file: %1
%2</source>
        <translation>CSV ファイルを開けませんでした: %1
%2</translation>
    </message>
    <message>
        <source>Could not write to the CSV file: %1</source>
        <translation>CSV ファイルに書き込めませんでした: %1</translation>
    </message>
    <message>
        <source>Reading failed %1 times in a row: %2</source>
        <translation>読み出しが %1 回連続で失敗しました: %2</translation>
    </message>
</context>
<context>
    <name>VariableTree</name>
    <message>
        <source>&lt;b&gt;ELF variables&lt;/b&gt; — tick the ones to log</source>
        <translation>&lt;b&gt;ELF の変数&lt;/b&gt; — 記録する変数をチェック</translation>
    </message>
    <message>
        <source>Search variables…</source>
        <translation>変数を検索…</translation>
    </message>
    <message>
        <source>Variable</source>
        <translation>変数</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>型</translation>
    </message>
    <message>
        <source>Address</source>
        <translation>アドレス</translation>
    </message>
    <message>
        <source>Size</source>
        <translation>サイズ</translation>
    </message>
    <message>
        <source>File</source>
        <translation>ファイル</translation>
    </message>
    <message>
        <source>This type cannot be logged</source>
        <translation>この型はログに記録できません</translation>
    </message>
    <message>
        <source>… showing the first %1 elements (%2 in total)</source>
        <translation>… 先頭 %1 個の要素を表示中（全 %2 個）</translation>
    </message>
</context>
<context>
    <name>WatchTable</name>
    <message>
        <source>Plot</source>
        <translation>グラフ</translation>
    </message>
    <message>
        <source>Variable</source>
        <translation>変数</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>型</translation>
    </message>
    <message>
        <source>Address</source>
        <translation>アドレス</translation>
    </message>
    <message>
        <source>Value</source>
        <translation>値</translation>
    </message>
    <message>
        <source>Ticked variables are drawn on the plot below</source>
        <translation>チェックした変数は下のグラフに描画されます</translation>
    </message>
    <message>
        <source>Remove Selected</source>
        <translation>選択を削除</translation>
    </message>
    <message>
        <source>Remove All</source>
        <translation>すべて削除</translation>
    </message>
    <message>
        <source>&lt;b&gt;Logged variables&lt;/b&gt; (%1)</source>
        <translation>&lt;b&gt;記録する変数&lt;/b&gt; (%1)</translation>
    </message>
    <message>
        <source>Show on plot</source>
        <translation>グラフに表示</translation>
    </message>
</context>
<context>
    <name>main</name>
    <message>
        <source>ELF file to load at startup</source>
        <translation>起動時に読み込む ELF ファイル</translation>
    </message>
    <message>
        <source>add a simulated probe for trying without hardware</source>
        <translation>ハードウェアなしで試すためのシミュレーションプローブを追加</translation>
    </message>
    <message>
        <source>write the probe/driver report to a file and exit</source>
        <translation>プローブ/ドライバのレポートをファイルに書き出して終了</translation>
    </message>
    <message>
        <source>FILE</source>
        <translation>ファイル</translation>
    </message>
</context>
</TS>
