<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="ko" sourcelanguage="en">
<context>
    <name>Diagnostics</name>
    <message>
        <source>%1 (kernel %2, %3)</source>
        <translation>%1 (커널 %2, %3)</translation>
    </message>
    <message>
        <source>USB debug devices:</source>
        <translation>USB 디버그 장치:</translation>
    </message>
    <message>
        <source>%1:%2%3  %4  [%5]  driver=%6  WinUSB=%7</source>
        <translation>%1:%2%3  %4  [%5]  드라이버=%6  WinUSB=%7</translation>
    </message>
    <message>
        <source>no</source>
        <comment>WinUSB=no</comment>
        <translation>없음</translation>
    </message>
    <message>
        <source>yes</source>
        <comment>WinUSB=yes</comment>
        <translation>있음</translation>
    </message>
    <message>
        <source>Could not list the USB devices: %1</source>
        <translation>USB 장치 목록을 가져올 수 없습니다: %1</translation>
    </message>
    <message>
        <source>(none)</source>
        <translation>(없음)</translation>
    </message>
    <message>
        <source>Connected probes: %1</source>
        <translation>연결된 프로브: %1</translation>
    </message>
    <message>
        <source>Warning: %1</source>
        <translation>경고: %1</translation>
    </message>
    <message>
        <source>ELF: %1 -&gt; %2 variables</source>
        <translation>ELF: %1 -&gt; 변수 %2개</translation>
    </message>
    <message>
        <source>Could not read the ELF: %1</source>
        <translation>ELF를 읽을 수 없습니다: %1</translation>
    </message>
</context>
<context>
    <name>Elf</name>
    <message>
        <source>The DWARF data is corrupt (%1).</source>
        <translation>DWARF 데이터가 손상되었습니다 (%1).</translation>
    </message>
    <message>
        <source>Unsupported DWARF form (0x%1).</source>
        <translation>지원하지 않는 DWARF 형식입니다 (0x%1).</translation>
    </message>
    <message>
        <source>The ELF file is corrupt or incomplete.</source>
        <translation>ELF 파일이 손상되었거나 불완전합니다.</translation>
    </message>
    <message>
        <source>Could not open the file: %1
%2</source>
        <translation>파일을 열 수 없습니다: %1
%2</translation>
    </message>
    <message>
        <source>This is not an ELF file: %1</source>
        <translation>ELF 파일이 아닙니다: %1</translation>
    </message>
    <message>
        <source>Unknown ELF class.</source>
        <translation>알 수 없는 ELF 클래스입니다.</translation>
    </message>
    <message>
        <source>Big-endian ELF files are not supported.</source>
        <translation>빅 엔디언 ELF 파일은 지원하지 않습니다.</translation>
    </message>
    <message>
        <source>Unsupported compressed section: %1</source>
        <translation>지원하지 않는 압축 섹션입니다: %1</translation>
    </message>
    <message>
        <source>Could not decompress the section: %1</source>
        <translation>섹션의 압축을 풀 수 없습니다: %1</translation>
    </message>
    <message>
        <source>&lt;anonymous&gt;</source>
        <translation>&lt;익명&gt;</translation>
    </message>
    <message>
        <source>The ELF file has no debug (DWARF) information. Build the project with -g.</source>
        <translation>ELF 파일에 디버그(DWARF) 정보가 없습니다. 프로젝트를 -g로 빌드하세요.</translation>
    </message>
</context>
<context>
    <name>LogPanel</name>
    <message>
        <source>Connection and Log</source>
        <translation>연결 및 로그</translation>
    </message>
    <message>
        <source>Refresh</source>
        <translation>새로 고침</translation>
    </message>
    <message>
        <source>Search for connected probes again</source>
        <translation>연결된 프로브 다시 검색</translation>
    </message>
    <message>
        <source>J-Link only: device name (e.g. STM32F407VG, STM32G474RE).
&apos;cortex_m&apos; connects as a generic Cortex-M.
ST-Link and CMSIS-DAP do not use this field.</source>
        <translation>J-Link 전용: 장치 이름 (예: STM32F407VG, STM32G474RE).
&apos;cortex_m&apos;은 일반 Cortex-M으로 연결합니다.
ST-Link와 CMSIS-DAP는 이 필드를 사용하지 않습니다.</translation>
    </message>
    <message>
        <source>Probe:</source>
        <translation>프로브:</translation>
    </message>
    <message>
        <source>Target:</source>
        <translation>대상:</translation>
    </message>
    <message>
        <source>Period:</source>
        <translation>주기:</translation>
    </message>
    <message>
        <source>Log folder:</source>
        <translation>로그 폴더:</translation>
    </message>
    <message>
        <source>Standard  ( ,  and  . )</source>
        <translation>표준  ( ,  및  . )</translation>
    </message>
    <message>
        <source>Excel TR  ( ;  and  , )</source>
        <translation>Excel TR  ( ;  및  , )</translation>
    </message>
    <message>
        <source>■  Stop Logging</source>
        <translation>■  로그 중지</translation>
    </message>
    <message>
        <source>▶  Start Logging</source>
        <translation>▶  로그 시작</translation>
    </message>
    <message>
        <source>No probe found — is an ST-Link / J-Link / CMSIS-DAP plugged in?</source>
        <translation>프로브를 찾을 수 없습니다 — ST-Link / J-Link / CMSIS-DAP가 연결되어 있습니까?</translation>
    </message>
    <message>
        <source>Choose the log folder</source>
        <translation>로그 폴더 선택</translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <source>Ready</source>
        <translation>준비됨</translation>
    </message>
    <message>
        <source>Open ELF…</source>
        <translation>ELF 열기…</translation>
    </message>
    <message>
        <source>Reload</source>
        <translation>다시 불러오기</translation>
    </message>
    <message>
        <source>Reads the ELF again after the firmware was rebuilt, keeping the selected variables.</source>
        <translation>펌웨어를 다시 빌드한 뒤 ELF를 다시 읽으며, 선택한 변수는 유지합니다.</translation>
    </message>
    <message>
        <source>Light theme</source>
        <translation>밝은 테마</translation>
    </message>
    <message>
        <source>Dark theme</source>
        <translation>어두운 테마</translation>
    </message>
    <message>
        <source>Color theme</source>
        <translation>색상 테마</translation>
    </message>
    <message>
        <source>Language</source>
        <translation>언어</translation>
    </message>
    <message>
        <source>No ELF file selected</source>
        <translation>선택한 ELF 파일 없음</translation>
    </message>
    <message>
        <source>built: %1</source>
        <translation>빌드: %1</translation>
    </message>
    <message>
        <source>A log is running. Stop it and quit?</source>
        <translation>로그를 기록 중입니다. 중지하고 종료할까요?</translation>
    </message>
    <message>
        <source>Choose an ELF file</source>
        <translation>ELF 파일 선택</translation>
    </message>
    <message>
        <source>ELF (*.elf *.axf *.out);;All files (*)</source>
        <translation>ELF (*.elf *.axf *.out);;모든 파일 (*)</translation>
    </message>
    <message>
        <source>Reading ELF: %1 …</source>
        <translation>ELF 읽는 중: %1 …</translation>
    </message>
    <message>
        <source>Reading ELF… %1/%2 compilation units</source>
        <translation>ELF 읽는 중… %1/%2 컴파일 단위</translation>
    </message>
    <message>
        <source>Could not read the ELF</source>
        <translation>ELF를 읽을 수 없습니다</translation>
    </message>
    <message>
        <source>Global/static variables found: %1</source>
        <translation>전역/정적 변수 %1개를 찾았습니다</translation>
    </message>
    <message>
        <source>Some variables were not found</source>
        <translation>일부 변수를 찾을 수 없습니다</translation>
    </message>
    <message>
        <source>Variables that are not in the new ELF were removed from the list:</source>
        <translation>새 ELF에 없는 변수를 목록에서 제거했습니다:</translation>
    </message>
    <message>
        <source>The variable list cannot change while logging. Stop the log first.</source>
        <translation>로그 기록 중에는 변수 목록을 바꿀 수 없습니다. 먼저 로그를 중지하세요.</translation>
    </message>
    <message>
        <source>The plot shows at most %1 variables. Untick the &apos;Plot&apos; box of one first.</source>
        <translation>그래프에는 최대 %1개 변수만 표시됩니다. 먼저 하나의 &apos;그래프&apos; 체크를 해제하세요.</translation>
    </message>
    <message>
        <source>Stopping…</source>
        <translation>중지하는 중…</translation>
    </message>
    <message>
        <source>Open an ELF file first.</source>
        <translation>먼저 ELF 파일을 여세요.</translation>
    </message>
    <message>
        <source>Tick at least one variable to log.</source>
        <translation>기록할 변수를 하나 이상 체크하세요.</translation>
    </message>
    <message>
        <source>No probe is connected. Plug in the probe and press &apos;Refresh&apos;.</source>
        <translation>연결된 프로브가 없습니다. 프로브를 연결하고 &apos;새로 고침&apos;을 누르세요.</translation>
    </message>
    <message>
        <source>Log folder</source>
        <translation>로그 폴더</translation>
    </message>
    <message>
        <source>Could not create the folder:
%1</source>
        <translation>폴더를 만들 수 없습니다:
%1</translation>
    </message>
    <message>
        <source>Connecting…</source>
        <translation>연결하는 중…</translation>
    </message>
    <message>
        <source>● Recording  %1 samples  ·  %2 Hz  ·  %3 reads/sample  ·  %4 errors  ·  %5</source>
        <translation>● 기록 중  샘플 %1개  ·  %2 Hz  ·  샘플당 읽기 %3회  ·  오류 %4개  ·  %5</translation>
    </message>
    <message>
        <source>(last error: %1)</source>
        <translation>(마지막 오류: %1)</translation>
    </message>
    <message>
        <source>Error: %1</source>
        <translation>오류: %1</translation>
    </message>
    <message>
        <source>Log stopped</source>
        <translation>로그가 중지되었습니다</translation>
    </message>
    <message>
        <source>Log finished: %1 samples, %2 s, avg. %3 Hz  →  %4</source>
        <translation>로그 완료: 샘플 %1개, %2초, 평균 %3 Hz  →  %4</translation>
    </message>
</context>
<context>
    <name>PlotPanel</name>
    <message>
        <source>All</source>
        <translation>전체</translation>
    </message>
    <message>
        <source>%1 min</source>
        <translation>%1분</translation>
    </message>
    <message>
        <source>Time span shown while following</source>
        <translation>따라가기 중 표시하는 시간 범위</translation>
    </message>
    <message>
        <source>Follow</source>
        <translation>따라가기</translation>
    </message>
    <message>
        <source>Show the newest samples: the plot scrolls while logging.
Turns off when you zoom or pan.</source>
        <translation>최신 샘플 표시: 로그 기록 중 그래프가 스크롤됩니다.
확대/축소하거나 이동하면 꺼집니다.</translation>
    </message>
    <message>
        <source>Auto Y</source>
        <translation>자동 Y</translation>
    </message>
    <message>
        <source>Scale the Y axis to the visible values</source>
        <translation>Y축을 보이는 값에 맞춤</translation>
    </message>
    <message>
        <source>Reset View</source>
        <translation>보기 초기화</translation>
    </message>
    <message>
        <source>Turns Follow and Auto Y back on</source>
        <translation>따라가기와 자동 Y를 다시 켭니다</translation>
    </message>
    <message>
        <source>Clear Cursors</source>
        <translation>커서 지우기</translation>
    </message>
    <message>
        <source>Variable</source>
        <translation>변수</translation>
    </message>
    <message>
        <source>Cursor 1</source>
        <translation>커서 1</translation>
    </message>
    <message>
        <source>Cursor 2</source>
        <translation>커서 2</translation>
    </message>
    <message>
        <source>Left click: Cursor 1  ·  Right click: Cursor 2  ·  drag a cursor to move it
Wheel: zoom time  ·  Ctrl+Wheel: zoom Y
Drag with the middle button or Ctrl+left button: pan</source>
        <translation>왼쪽 클릭: 커서 1  ·  오른쪽 클릭: 커서 2  ·  커서를 끌어서 이동
휠: 시간 확대/축소  ·  Ctrl+휠: Y 확대/축소
가운데 버튼 또는 Ctrl+왼쪽 버튼으로 끌기: 이동</translation>
    </message>
    <message>
        <source>Plot</source>
        <translation>그래프</translation>
    </message>
    <message>
        <source>Window:</source>
        <translation>창:</translation>
    </message>
    <message>
        <source>Time (s)</source>
        <translation>시간 (s)</translation>
    </message>
    <message>
        <source>This variable is not in the last log</source>
        <translation>이 변수는 마지막 로그에 없습니다</translation>
    </message>
    <message>
        <source>Place both cursors to measure Δt.</source>
        <translation>Δt를 재려면 커서 두 개를 모두 놓으세요.</translation>
    </message>
</context>
<context>
    <name>PlotView</name>
    <message>
        <source>No variables to plot: tick the &apos;Plot&apos; box in the table.</source>
        <translation>그래프에 표시할 변수가 없습니다: 표에서 &apos;그래프&apos;를 체크하세요.</translation>
    </message>
    <message>
        <source>The ticked variables are drawn here when a log starts.</source>
        <translation>로그를 시작하면 체크한 변수가 여기에 그려집니다.</translation>
    </message>
</context>
<context>
    <name>Probe</name>
    <message>
        <source>target busy (WAIT)</source>
        <translation>대상 사용 중 (WAIT)</translation>
    </message>
    <message>
        <source>access error (FAULT)</source>
        <translation>접근 오류 (FAULT)</translation>
    </message>
    <message>
        <source>no response from the target (NO ACK)</source>
        <translation>대상 응답 없음 (NO ACK)</translation>
    </message>
    <message>
        <source>SWD response %1</source>
        <translation>SWD 응답 %1</translation>
    </message>
    <message>
        <source>Could not open the CMSIS-DAP: %1</source>
        <translation>CMSIS-DAP를 열 수 없습니다: %1</translation>
    </message>
    <message>
        <source>CMSIS-DAP (HID) write error: %1</source>
        <translation>CMSIS-DAP (HID) 쓰기 오류: %1</translation>
    </message>
    <message>
        <source>CMSIS-DAP (HID) read error: %1</source>
        <translation>CMSIS-DAP (HID) 읽기 오류: %1</translation>
    </message>
    <message>
        <source>The probe does not respond (USB timeout).</source>
        <translation>프로브가 응답하지 않습니다 (USB 시간 초과).</translation>
    </message>
    <message>
        <source>The probe was disconnected (USB). %1</source>
        <translation>프로브 연결이 끊어졌습니다 (USB). %1</translation>
    </message>
    <message>
        <source>Unexpected CMSIS-DAP response (command 0x%1).</source>
        <translation>예상하지 못한 CMSIS-DAP 응답입니다 (명령 0x%1).</translation>
    </message>
    <message>
        <source>Incomplete CMSIS-DAP response.</source>
        <translation>CMSIS-DAP 응답이 불완전합니다.</translation>
    </message>
    <message>
        <source>SWD protocol error.</source>
        <translation>SWD 프로토콜 오류입니다.</translation>
    </message>
    <message>
        <source>SWD access failed: %1.</source>
        <translation>SWD 접근 실패: %1.</translation>
    </message>
    <message>
        <source>CMSIS-DAP probe not found (%1). Is it connected?</source>
        <translation>CMSIS-DAP 프로브를 찾을 수 없습니다 (%1). 연결되어 있습니까?</translation>
    </message>
    <message>
        <source>The CMSIS-DAP could not switch to SWD mode.</source>
        <translation>CMSIS-DAP를 SWD 모드로 전환할 수 없습니다.</translation>
    </message>
    <message>
        <source>Could not connect to the target MCU over SWD (%1). Check the cable, the target&apos;s power supply and the SWDIO/SWCLK/GND connections.</source>
        <translation>SWD로 대상 MCU에 연결할 수 없습니다 (%1). 케이블, 대상 전원, SWDIO/SWCLK/GND 연결을 확인하세요.</translation>
    </message>
    <message>
        <source>Could not power up the target&apos;s debug unit.</source>
        <translation>대상의 디버그 장치 전원을 켤 수 없습니다.</translation>
    </message>
    <message>
        <source>JLink_x64.dll not found (SEGGER J-Link Software is not installed)</source>
        <translation>JLink_x64.dll을 찾을 수 없습니다 (SEGGER J-Link Software가 설치되지 않음)</translation>
    </message>
    <message>
        <source>The J-Link DLL has no %1 (old version?)</source>
        <translation>J-Link DLL에 %1이(가) 없습니다 (이전 버전?)</translation>
    </message>
    <message>
        <source>J-Link is not available: %1.</source>
        <translation>J-Link를 사용할 수 없습니다: %1.</translation>
    </message>
    <message>
        <source>J-Link not found (%1). Is it connected, or in use by another program?</source>
        <translation>J-Link를 찾을 수 없습니다 (%1). 연결되어 있는지, 다른 프로그램이 사용 중인지 확인하세요.</translation>
    </message>
    <message>
        <source>Could not open the J-Link: %1</source>
        <translation>J-Link를 열 수 없습니다: %1</translation>
    </message>
    <message>
        <source>The J-Link did not accept the device name (%1): %2</source>
        <translation>J-Link가 장치 이름을 받아들이지 않았습니다 (%1): %2</translation>
    </message>
    <message>
        <source>The J-Link could not connect to the target MCU%1. Check the cable, the target&apos;s power supply and the device name in the &apos;Target&apos; field.</source>
        <translation>J-Link가 대상 MCU에 연결할 수 없습니다%1. 케이블, 대상 전원, &apos;대상&apos; 필드의 장치 이름을 확인하세요.</translation>
    </message>
    <message>
        <source>The address is outside 32 bits.</source>
        <translation>주소가 32비트 범위를 벗어났습니다.</translation>
    </message>
    <message>
        <source>Could not read address 0x%1%2.</source>
        <translation>주소 0x%1을(를) 읽을 수 없습니다%2.</translation>
    </message>
    <message>
        <source>Simulation (ELF initial values)</source>
        <translation>시뮬레이션 (ELF 초기값)</translation>
    </message>
    <message>
        <source>Address 0x%1 is not in the ELF</source>
        <translation>주소 0x%1이(가) ELF에 없습니다</translation>
    </message>
    <message>
        <source>Could not list the USB probes: %1</source>
        <translation>USB 프로브 목록을 가져올 수 없습니다: %1</translation>
    </message>
    <message>
        <source>Could not list the J-Links: %1</source>
        <translation>J-Link 목록을 가져올 수 없습니다: %1</translation>
    </message>
    <message>
        <source>Unknown probe: %1</source>
        <translation>알 수 없는 프로브: %1</translation>
    </message>
    <message>
        <source>error</source>
        <translation>오류</translation>
    </message>
    <message>
        <source>could not read the target ID (IDCODE)</source>
        <translation>대상 ID(IDCODE)를 읽을 수 없음</translation>
    </message>
    <message>
        <source>AP wait (WAIT)</source>
        <translation>AP 대기 (WAIT)</translation>
    </message>
    <message>
        <source>AP access error (FAULT)</source>
        <translation>AP 접근 오류 (FAULT)</translation>
    </message>
    <message>
        <source>AP error</source>
        <translation>AP 오류</translation>
    </message>
    <message>
        <source>AP parity error</source>
        <translation>AP 패리티 오류</translation>
    </message>
    <message>
        <source>DP wait (WAIT)</source>
        <translation>DP 대기 (WAIT)</translation>
    </message>
    <message>
        <source>DP access error (FAULT)</source>
        <translation>DP 접근 오류 (FAULT)</translation>
    </message>
    <message>
        <source>DP error</source>
        <translation>DP 오류</translation>
    </message>
    <message>
        <source>DP parity error</source>
        <translation>DP 패리티 오류</translation>
    </message>
    <message>
        <source>AP write data error</source>
        <translation>AP 쓰기 데이터 오류</translation>
    </message>
    <message>
        <source>AP sticky error</source>
        <translation>AP 스티키 오류</translation>
    </message>
    <message>
        <source>AP sticky overrun</source>
        <translation>AP 스티키 오버런</translation>
    </message>
    <message>
        <source>invalid AP</source>
        <translation>잘못된 AP</translation>
    </message>
    <message>
        <source>status 0x%1</source>
        <translation>상태 0x%1</translation>
    </message>
    <message>
        <source>(no driver)</source>
        <translation>(드라이버 없음)</translation>
    </message>
    <message>
        <source>No WinUSB driver found for %1. Install ST&apos;s ST-Link USB driver (STSW-LINK009).</source>
        <translation>%1의 WinUSB 드라이버를 찾을 수 없습니다. ST의 ST-Link USB 드라이버(STSW-LINK009)를 설치하세요.</translation>
    </message>
    <message>
        <source>ST-Link %1 failed: %2.</source>
        <translation>ST-Link %1 실패: %2.</translation>
    </message>
    <message>
        <source>This ST-Link firmware (%1) does not support SWD. Update the ST-Link firmware with STM32CubeProgrammer.</source>
        <translation>이 ST-Link 펌웨어(%1)는 SWD를 지원하지 않습니다. STM32CubeProgrammer로 ST-Link 펌웨어를 업데이트하세요.</translation>
    </message>
    <message>
        <source>The ST-Link firmware is too old (%1, J24 or newer is needed). Update it with STM32CubeProgrammer.</source>
        <translation>ST-Link 펌웨어가 너무 오래되었습니다 (%1, J24 이상 필요). STM32CubeProgrammer로 업데이트하세요.</translation>
    </message>
    <message>
        <source>speed list</source>
        <translation>속도 목록</translation>
    </message>
    <message>
        <source>speed setting</source>
        <translation>속도 설정</translation>
    </message>
    <message>
        <source>ST-Link not found (%1). Is it connected?</source>
        <translation>ST-Link를 찾을 수 없습니다 (%1). 연결되어 있습니까?</translation>
    </message>
    <message>
        <source>No WinUSB driver found for the ST-Link. Install ST&apos;s ST-Link USB driver (STSW-LINK009).</source>
        <translation>ST-Link의 WinUSB 드라이버를 찾을 수 없습니다. ST의 ST-Link USB 드라이버(STSW-LINK009)를 설치하세요.</translation>
    </message>
    <message>
        <source>Could not read address 0x%1: %2.</source>
        <translation>주소 0x%1을(를) 읽을 수 없습니다: %2.</translation>
    </message>
    <message>
        <source>%1 (code %2)</source>
        <translation>%1 (코드 %2)</translation>
    </message>
    <message>
        <source>Windows error</source>
        <translation>Windows 오류</translation>
    </message>
    <message>
        <source>The probe is in use by another program. Close the CubeIDE debug session or other programs that use the probe.</source>
        <translation>다른 프로그램이 프로브를 사용 중입니다. CubeIDE 디버그 세션이나 프로브를 쓰는 다른 프로그램을 닫으세요.</translation>
    </message>
    <message>
        <source>Could not open the probe: %1</source>
        <translation>프로브를 열 수 없습니다: %1</translation>
    </message>
    <message>
        <source>Could not start WinUSB: %1</source>
        <translation>WinUSB를 시작할 수 없습니다: %1</translation>
    </message>
    <message>
        <source>The probe&apos;s USB endpoints were not found.</source>
        <translation>프로브의 USB 엔드포인트를 찾을 수 없습니다.</translation>
    </message>
    <message>
        <source>The probe is not open.</source>
        <translation>프로브가 열려 있지 않습니다.</translation>
    </message>
    <message>
        <source>USB write error: %1</source>
        <translation>USB 쓰기 오류: %1</translation>
    </message>
    <message>
        <source>Incomplete USB write (%1/%2 bytes).</source>
        <translation>USB 쓰기가 불완전합니다 (%1/%2 바이트).</translation>
    </message>
    <message>
        <source>USB read error: %1</source>
        <translation>USB 읽기 오류: %1</translation>
    </message>
    <message>
        <source>Incomplete response from the probe (%1/%2 bytes).</source>
        <translation>프로브 응답이 불완전합니다 (%1/%2 바이트).</translation>
    </message>
</context>
<context>
    <name>Sampler</name>
    <message>
        <source>The probe returned incomplete data.</source>
        <translation>프로브가 불완전한 데이터를 반환했습니다.</translation>
    </message>
    <message>
        <source>Could not open the CSV file: %1
%2</source>
        <translation>CSV 파일을 열 수 없습니다: %1
%2</translation>
    </message>
    <message>
        <source>Could not write to the CSV file: %1</source>
        <translation>CSV 파일에 쓸 수 없습니다: %1</translation>
    </message>
    <message>
        <source>Reading failed %1 times in a row: %2</source>
        <translation>읽기가 %1회 연속 실패했습니다: %2</translation>
    </message>
</context>
<context>
    <name>VariableTree</name>
    <message>
        <source>&lt;b&gt;ELF variables&lt;/b&gt; — tick the ones to log</source>
        <translation>&lt;b&gt;ELF 변수&lt;/b&gt; — 기록할 변수를 체크하세요</translation>
    </message>
    <message>
        <source>Search variables…</source>
        <translation>변수 검색…</translation>
    </message>
    <message>
        <source>Variable</source>
        <translation>변수</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>형식</translation>
    </message>
    <message>
        <source>Address</source>
        <translation>주소</translation>
    </message>
    <message>
        <source>Size</source>
        <translation>크기</translation>
    </message>
    <message>
        <source>File</source>
        <translation>파일</translation>
    </message>
    <message>
        <source>This type cannot be logged</source>
        <translation>이 형식은 기록할 수 없습니다</translation>
    </message>
    <message>
        <source>… showing the first %1 elements (%2 in total)</source>
        <translation>… 처음 %1개 요소만 표시 (전체 %2개)</translation>
    </message>
</context>
<context>
    <name>WatchTable</name>
    <message>
        <source>Plot</source>
        <translation>그래프</translation>
    </message>
    <message>
        <source>Variable</source>
        <translation>변수</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>형식</translation>
    </message>
    <message>
        <source>Address</source>
        <translation>주소</translation>
    </message>
    <message>
        <source>Value</source>
        <translation>값</translation>
    </message>
    <message>
        <source>Ticked variables are drawn on the plot below</source>
        <translation>체크한 변수는 아래 그래프에 그려집니다</translation>
    </message>
    <message>
        <source>Remove Selected</source>
        <translation>선택 항목 제거</translation>
    </message>
    <message>
        <source>Remove All</source>
        <translation>모두 제거</translation>
    </message>
    <message>
        <source>&lt;b&gt;Logged variables&lt;/b&gt; (%1)</source>
        <translation>&lt;b&gt;기록할 변수&lt;/b&gt; (%1)</translation>
    </message>
    <message>
        <source>Show on plot</source>
        <translation>그래프에 표시</translation>
    </message>
</context>
<context>
    <name>main</name>
    <message>
        <source>ELF file to load at startup</source>
        <translation>시작할 때 불러올 ELF 파일</translation>
    </message>
    <message>
        <source>add a simulated probe for trying without hardware</source>
        <translation>하드웨어 없이 시험할 수 있도록 시뮬레이션 프로브 추가</translation>
    </message>
    <message>
        <source>write the probe/driver report to a file and exit</source>
        <translation>프로브/드라이버 보고서를 파일에 쓰고 종료</translation>
    </message>
    <message>
        <source>FILE</source>
        <translation>파일</translation>
    </message>
</context>
</TS>
