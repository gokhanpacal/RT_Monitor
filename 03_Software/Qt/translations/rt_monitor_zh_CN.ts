<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="zh_CN" sourcelanguage="en">
<context>
    <name>Diagnostics</name>
    <message>
        <source>%1 (kernel %2, %3)</source>
        <translation>%1（内核 %2，%3）</translation>
    </message>
    <message>
        <source>USB debug devices:</source>
        <translation>USB 调试设备：</translation>
    </message>
    <message>
        <source>%1:%2%3  %4  [%5]  driver=%6  WinUSB=%7</source>
        <translation>%1:%2%3  %4  [%5]  驱动=%6  WinUSB=%7</translation>
    </message>
    <message>
        <source>no</source>
        <comment>WinUSB=no</comment>
        <translation>无</translation>
    </message>
    <message>
        <source>yes</source>
        <comment>WinUSB=yes</comment>
        <translation>有</translation>
    </message>
    <message>
        <source>Could not list the USB devices: %1</source>
        <translation>无法列出 USB 设备：%1</translation>
    </message>
    <message>
        <source>(none)</source>
        <translation>（无）</translation>
    </message>
    <message>
        <source>Connected probes: %1</source>
        <translation>已连接的调试器：%1</translation>
    </message>
    <message>
        <source>Warning: %1</source>
        <translation>警告：%1</translation>
    </message>
    <message>
        <source>ELF: %1 -&gt; %2 variables</source>
        <translation>ELF：%1 -&gt; %2 个变量</translation>
    </message>
    <message>
        <source>Could not read the ELF: %1</source>
        <translation>无法读取 ELF：%1</translation>
    </message>
</context>
<context>
    <name>Elf</name>
    <message>
        <source>The DWARF data is corrupt (%1).</source>
        <translation>DWARF 数据已损坏（%1）。</translation>
    </message>
    <message>
        <source>Unsupported DWARF form (0x%1).</source>
        <translation>不支持的 DWARF 格式（0x%1）。</translation>
    </message>
    <message>
        <source>The ELF file is corrupt or incomplete.</source>
        <translation>ELF 文件已损坏或不完整。</translation>
    </message>
    <message>
        <source>Could not open the file: %1
%2</source>
        <translation>无法打开文件：%1
%2</translation>
    </message>
    <message>
        <source>This is not an ELF file: %1</source>
        <translation>这不是 ELF 文件：%1</translation>
    </message>
    <message>
        <source>Unknown ELF class.</source>
        <translation>未知的 ELF 类别。</translation>
    </message>
    <message>
        <source>Big-endian ELF files are not supported.</source>
        <translation>不支持大端序 ELF 文件。</translation>
    </message>
    <message>
        <source>Unsupported compressed section: %1</source>
        <translation>不支持的压缩段：%1</translation>
    </message>
    <message>
        <source>Could not decompress the section: %1</source>
        <translation>无法解压段：%1</translation>
    </message>
    <message>
        <source>&lt;anonymous&gt;</source>
        <translation>&lt;匿名&gt;</translation>
    </message>
    <message>
        <source>The ELF file has no debug (DWARF) information. Build the project with -g.</source>
        <translation>ELF 文件中没有调试 (DWARF) 信息。请使用 -g 编译项目。</translation>
    </message>
</context>
<context>
    <name>LogPanel</name>
    <message>
        <source>Connection and Log</source>
        <translation>连接与记录</translation>
    </message>
    <message>
        <source>Refresh</source>
        <translation>刷新</translation>
    </message>
    <message>
        <source>Search for connected probes again</source>
        <translation>重新搜索已连接的调试器</translation>
    </message>
    <message>
        <source>J-Link only: device name (e.g. STM32F407VG, STM32G474RE).
&apos;cortex_m&apos; connects as a generic Cortex-M.
ST-Link and CMSIS-DAP do not use this field.</source>
        <translation>仅用于 J-Link：器件名称（例如 STM32F407VG、STM32G474RE）。
&apos;cortex_m&apos; 以通用 Cortex-M 方式连接。
ST-Link 和 CMSIS-DAP 不使用此字段。</translation>
    </message>
    <message>
        <source>Probe:</source>
        <translation>调试器：</translation>
    </message>
    <message>
        <source>Target:</source>
        <translation>目标：</translation>
    </message>
    <message>
        <source>Period:</source>
        <translation>周期：</translation>
    </message>
    <message>
        <source>Log folder:</source>
        <translation>记录文件夹：</translation>
    </message>
    <message>
        <source>Standard  ( ,  and  . )</source>
        <translation>标准  ( ,  和  . )</translation>
    </message>
    <message>
        <source>Excel TR  ( ;  and  , )</source>
        <translation>Excel TR  ( ;  和  , )</translation>
    </message>
    <message>
        <source>■  Stop Logging</source>
        <translation>■  停止记录</translation>
    </message>
    <message>
        <source>▶  Start Logging</source>
        <translation>▶  开始记录</translation>
    </message>
    <message>
        <source>No probe found — is an ST-Link / J-Link / CMSIS-DAP plugged in?</source>
        <translation>未找到调试器 — 是否已插入 ST-Link / J-Link / CMSIS-DAP？</translation>
    </message>
    <message>
        <source>Choose the log folder</source>
        <translation>选择记录文件夹</translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <source>Ready</source>
        <translation>就绪</translation>
    </message>
    <message>
        <source>Open ELF…</source>
        <translation>打开 ELF…</translation>
    </message>
    <message>
        <source>Reload</source>
        <translation>重新加载</translation>
    </message>
    <message>
        <source>Reads the ELF again after the firmware was rebuilt, keeping the selected variables.</source>
        <translation>固件重新编译后重新读取 ELF，并保留已选变量。</translation>
    </message>
    <message>
        <source>Light theme</source>
        <translation>浅色主题</translation>
    </message>
    <message>
        <source>Dark theme</source>
        <translation>深色主题</translation>
    </message>
    <message>
        <source>Color theme</source>
        <translation>颜色主题</translation>
    </message>
    <message>
        <source>Language</source>
        <translation>语言</translation>
    </message>
    <message>
        <source>No ELF file selected</source>
        <translation>未选择 ELF 文件</translation>
    </message>
    <message>
        <source>built: %1</source>
        <translation>编译于：%1</translation>
    </message>
    <message>
        <source>A log is running. Stop it and quit?</source>
        <translation>正在记录。是否停止并退出？</translation>
    </message>
    <message>
        <source>Choose an ELF file</source>
        <translation>选择 ELF 文件</translation>
    </message>
    <message>
        <source>ELF (*.elf *.axf *.out);;All files (*)</source>
        <translation>ELF (*.elf *.axf *.out);;所有文件 (*)</translation>
    </message>
    <message>
        <source>Reading ELF: %1 …</source>
        <translation>正在读取 ELF：%1 …</translation>
    </message>
    <message>
        <source>Reading ELF… %1/%2 compilation units</source>
        <translation>正在读取 ELF… %1/%2 个编译单元</translation>
    </message>
    <message>
        <source>Could not read the ELF</source>
        <translation>无法读取 ELF</translation>
    </message>
    <message>
        <source>Global/static variables found: %1</source>
        <translation>找到全局/静态变量：%1 个</translation>
    </message>
    <message>
        <source>Some variables were not found</source>
        <translation>部分变量未找到</translation>
    </message>
    <message>
        <source>Variables that are not in the new ELF were removed from the list:</source>
        <translation>以下变量不在新的 ELF 中，已从列表中移除：</translation>
    </message>
    <message>
        <source>The variable list cannot change while logging. Stop the log first.</source>
        <translation>记录期间不能更改变量列表。请先停止记录。</translation>
    </message>
    <message>
        <source>The plot shows at most %1 variables. Untick the &apos;Plot&apos; box of one first.</source>
        <translation>图表最多显示 %1 个变量。请先取消其中一个的&apos;图表&apos;勾选。</translation>
    </message>
    <message>
        <source>Stopping…</source>
        <translation>正在停止…</translation>
    </message>
    <message>
        <source>Open an ELF file first.</source>
        <translation>请先打开一个 ELF 文件。</translation>
    </message>
    <message>
        <source>Tick at least one variable to log.</source>
        <translation>请至少勾选一个要记录的变量。</translation>
    </message>
    <message>
        <source>No probe is connected. Plug in the probe and press &apos;Refresh&apos;.</source>
        <translation>未连接调试器。请插入调试器并点击&apos;刷新&apos;。</translation>
    </message>
    <message>
        <source>Log folder</source>
        <translation>记录文件夹</translation>
    </message>
    <message>
        <source>Could not create the folder:
%1</source>
        <translation>无法创建文件夹：
%1</translation>
    </message>
    <message>
        <source>Connecting…</source>
        <translation>正在连接…</translation>
    </message>
    <message>
        <source>● Recording  %1 samples  ·  %2 Hz  ·  %3 reads/sample  ·  %4 errors  ·  %5</source>
        <translation>● 正在记录  %1 个样本  ·  %2 Hz  ·  %3 次读取/样本  ·  %4 个错误  ·  %5</translation>
    </message>
    <message>
        <source>(last error: %1)</source>
        <translation>（最近错误：%1）</translation>
    </message>
    <message>
        <source>Error: %1</source>
        <translation>错误：%1</translation>
    </message>
    <message>
        <source>Log stopped</source>
        <translation>记录已停止</translation>
    </message>
    <message>
        <source>Log finished: %1 samples, %2 s, avg. %3 Hz  →  %4</source>
        <translation>记录完成：%1 个样本，%2 秒，平均 %3 Hz  →  %4</translation>
    </message>
</context>
<context>
    <name>PlotPanel</name>
    <message>
        <source>All</source>
        <translation>全部</translation>
    </message>
    <message>
        <source>%1 min</source>
        <translation>%1 分钟</translation>
    </message>
    <message>
        <source>Time span shown while following</source>
        <translation>跟随时显示的时间范围</translation>
    </message>
    <message>
        <source>Follow</source>
        <translation>跟随</translation>
    </message>
    <message>
        <source>Show the newest samples: the plot scrolls while logging.
Turns off when you zoom or pan.</source>
        <translation>显示最新样本：记录时图表自动滚动。
缩放或平移时关闭。</translation>
    </message>
    <message>
        <source>Auto Y</source>
        <translation>自动 Y</translation>
    </message>
    <message>
        <source>Scale the Y axis to the visible values</source>
        <translation>按可见数值缩放 Y 轴</translation>
    </message>
    <message>
        <source>Reset View</source>
        <translation>重置视图</translation>
    </message>
    <message>
        <source>Turns Follow and Auto Y back on</source>
        <translation>重新开启跟随和自动 Y</translation>
    </message>
    <message>
        <source>Clear Cursors</source>
        <translation>清除光标</translation>
    </message>
    <message>
        <source>Variable</source>
        <translation>变量</translation>
    </message>
    <message>
        <source>Cursor 1</source>
        <translation>光标 1</translation>
    </message>
    <message>
        <source>Cursor 2</source>
        <translation>光标 2</translation>
    </message>
    <message>
        <source>Left click: Cursor 1  ·  Right click: Cursor 2  ·  drag a cursor to move it
Wheel: zoom time  ·  Ctrl+Wheel: zoom Y
Drag with the middle button or Ctrl+left button: pan</source>
        <translation>左键：光标 1  ·  右键：光标 2  ·  拖动光标可移动
滚轮：缩放时间  ·  Ctrl+滚轮：缩放 Y
用中键或 Ctrl+左键拖动：平移</translation>
    </message>
    <message>
        <source>Plot</source>
        <translation>图表</translation>
    </message>
    <message>
        <source>Window:</source>
        <translation>窗口：</translation>
    </message>
    <message>
        <source>Time (s)</source>
        <translation>时间 (s)</translation>
    </message>
    <message>
        <source>This variable is not in the last log</source>
        <translation>此变量不在上次记录中</translation>
    </message>
    <message>
        <source>Place both cursors to measure Δt.</source>
        <translation>放置两个光标以测量 Δt。</translation>
    </message>
</context>
<context>
    <name>PlotView</name>
    <message>
        <source>No variables to plot: tick the &apos;Plot&apos; box in the table.</source>
        <translation>没有要绘制的变量：请在表格中勾选&apos;图表&apos;。</translation>
    </message>
    <message>
        <source>The ticked variables are drawn here when a log starts.</source>
        <translation>开始记录后，勾选的变量会绘制在这里。</translation>
    </message>
</context>
<context>
    <name>Probe</name>
    <message>
        <source>target busy (WAIT)</source>
        <translation>目标忙（WAIT）</translation>
    </message>
    <message>
        <source>access error (FAULT)</source>
        <translation>访问错误（FAULT）</translation>
    </message>
    <message>
        <source>no response from the target (NO ACK)</source>
        <translation>目标无响应（NO ACK）</translation>
    </message>
    <message>
        <source>SWD response %1</source>
        <translation>SWD 响应 %1</translation>
    </message>
    <message>
        <source>Could not open the CMSIS-DAP: %1</source>
        <translation>无法打开 CMSIS-DAP：%1</translation>
    </message>
    <message>
        <source>CMSIS-DAP (HID) write error: %1</source>
        <translation>CMSIS-DAP (HID) 写入错误：%1</translation>
    </message>
    <message>
        <source>CMSIS-DAP (HID) read error: %1</source>
        <translation>CMSIS-DAP (HID) 读取错误：%1</translation>
    </message>
    <message>
        <source>The probe does not respond (USB timeout).</source>
        <translation>调试器无响应（USB 超时）。</translation>
    </message>
    <message>
        <source>The probe was disconnected (USB). %1</source>
        <translation>调试器已断开（USB）。%1</translation>
    </message>
    <message>
        <source>Unexpected CMSIS-DAP response (command 0x%1).</source>
        <translation>CMSIS-DAP 响应异常（命令 0x%1）。</translation>
    </message>
    <message>
        <source>Incomplete CMSIS-DAP response.</source>
        <translation>CMSIS-DAP 响应不完整。</translation>
    </message>
    <message>
        <source>SWD protocol error.</source>
        <translation>SWD 协议错误。</translation>
    </message>
    <message>
        <source>SWD access failed: %1.</source>
        <translation>SWD 访问失败：%1。</translation>
    </message>
    <message>
        <source>CMSIS-DAP probe not found (%1). Is it connected?</source>
        <translation>未找到 CMSIS-DAP 调试器（%1）。是否已连接？</translation>
    </message>
    <message>
        <source>The CMSIS-DAP could not switch to SWD mode.</source>
        <translation>CMSIS-DAP 无法切换到 SWD 模式。</translation>
    </message>
    <message>
        <source>Could not connect to the target MCU over SWD (%1). Check the cable, the target&apos;s power supply and the SWDIO/SWCLK/GND connections.</source>
        <translation>无法通过 SWD 连接目标 MCU（%1）。请检查线缆、目标板供电以及 SWDIO/SWCLK/GND 连接。</translation>
    </message>
    <message>
        <source>Could not power up the target&apos;s debug unit.</source>
        <translation>无法为目标的调试单元上电。</translation>
    </message>
    <message>
        <source>JLink_x64.dll not found (SEGGER J-Link Software is not installed)</source>
        <translation>未找到 JLink_x64.dll（未安装 SEGGER J-Link Software）</translation>
    </message>
    <message>
        <source>The J-Link DLL has no %1 (old version?)</source>
        <translation>J-Link DLL 中没有 %1（版本过旧？）</translation>
    </message>
    <message>
        <source>J-Link is not available: %1.</source>
        <translation>J-Link 不可用：%1。</translation>
    </message>
    <message>
        <source>J-Link not found (%1). Is it connected, or in use by another program?</source>
        <translation>未找到 J-Link（%1）。是否已连接，或被其他程序占用？</translation>
    </message>
    <message>
        <source>Could not open the J-Link: %1</source>
        <translation>无法打开 J-Link：%1</translation>
    </message>
    <message>
        <source>The J-Link did not accept the device name (%1): %2</source>
        <translation>J-Link 不接受器件名称（%1）：%2</translation>
    </message>
    <message>
        <source>The J-Link could not connect to the target MCU%1. Check the cable, the target&apos;s power supply and the device name in the &apos;Target&apos; field.</source>
        <translation>J-Link 无法连接目标 MCU%1。请检查线缆、目标板供电以及&apos;目标&apos;字段中的器件名称。</translation>
    </message>
    <message>
        <source>The address is outside 32 bits.</source>
        <translation>地址超出 32 位范围。</translation>
    </message>
    <message>
        <source>Could not read address 0x%1%2.</source>
        <translation>无法读取地址 0x%1%2。</translation>
    </message>
    <message>
        <source>Simulation (ELF initial values)</source>
        <translation>模拟（ELF 初始值）</translation>
    </message>
    <message>
        <source>Address 0x%1 is not in the ELF</source>
        <translation>地址 0x%1 不在 ELF 中</translation>
    </message>
    <message>
        <source>Could not list the USB probes: %1</source>
        <translation>无法列出 USB 调试器：%1</translation>
    </message>
    <message>
        <source>Could not list the J-Links: %1</source>
        <translation>无法列出 J-Link：%1</translation>
    </message>
    <message>
        <source>Unknown probe: %1</source>
        <translation>未知调试器：%1</translation>
    </message>
    <message>
        <source>error</source>
        <translation>错误</translation>
    </message>
    <message>
        <source>could not read the target ID (IDCODE)</source>
        <translation>无法读取目标 ID（IDCODE）</translation>
    </message>
    <message>
        <source>AP wait (WAIT)</source>
        <translation>AP 等待（WAIT）</translation>
    </message>
    <message>
        <source>AP access error (FAULT)</source>
        <translation>AP 访问错误（FAULT）</translation>
    </message>
    <message>
        <source>AP error</source>
        <translation>AP 错误</translation>
    </message>
    <message>
        <source>AP parity error</source>
        <translation>AP 奇偶校验错误</translation>
    </message>
    <message>
        <source>DP wait (WAIT)</source>
        <translation>DP 等待（WAIT）</translation>
    </message>
    <message>
        <source>DP access error (FAULT)</source>
        <translation>DP 访问错误（FAULT）</translation>
    </message>
    <message>
        <source>DP error</source>
        <translation>DP 错误</translation>
    </message>
    <message>
        <source>DP parity error</source>
        <translation>DP 奇偶校验错误</translation>
    </message>
    <message>
        <source>AP write data error</source>
        <translation>AP 写数据错误</translation>
    </message>
    <message>
        <source>AP sticky error</source>
        <translation>AP 粘滞错误（sticky error）</translation>
    </message>
    <message>
        <source>AP sticky overrun</source>
        <translation>AP 粘滞溢出（sticky overrun）</translation>
    </message>
    <message>
        <source>invalid AP</source>
        <translation>无效的 AP</translation>
    </message>
    <message>
        <source>status 0x%1</source>
        <translation>状态 0x%1</translation>
    </message>
    <message>
        <source>(no driver)</source>
        <translation>（无驱动）</translation>
    </message>
    <message>
        <source>No WinUSB driver found for %1. Install ST&apos;s ST-Link USB driver (STSW-LINK009).</source>
        <translation>未找到 %1 的 WinUSB 驱动。请安装 ST 的 ST-Link USB 驱动（STSW-LINK009）。</translation>
    </message>
    <message>
        <source>ST-Link %1 failed: %2.</source>
        <translation>ST-Link %1失败：%2。</translation>
    </message>
    <message>
        <source>This ST-Link firmware (%1) does not support SWD. Update the ST-Link firmware with STM32CubeProgrammer.</source>
        <translation>此 ST-Link 固件（%1）不支持 SWD。请用 STM32CubeProgrammer 更新 ST-Link 固件。</translation>
    </message>
    <message>
        <source>The ST-Link firmware is too old (%1, J24 or newer is needed). Update it with STM32CubeProgrammer.</source>
        <translation>ST-Link 固件过旧（%1，需要 J24 或更新版本）。请用 STM32CubeProgrammer 更新。</translation>
    </message>
    <message>
        <source>speed list</source>
        <translation>获取速度列表</translation>
    </message>
    <message>
        <source>speed setting</source>
        <translation>设置速度</translation>
    </message>
    <message>
        <source>ST-Link not found (%1). Is it connected?</source>
        <translation>未找到 ST-Link（%1）。是否已连接？</translation>
    </message>
    <message>
        <source>No WinUSB driver found for the ST-Link. Install ST&apos;s ST-Link USB driver (STSW-LINK009).</source>
        <translation>未找到 ST-Link 的 WinUSB 驱动。请安装 ST 的 ST-Link USB 驱动（STSW-LINK009）。</translation>
    </message>
    <message>
        <source>Could not read address 0x%1: %2.</source>
        <translation>无法读取地址 0x%1：%2。</translation>
    </message>
    <message>
        <source>%1 (code %2)</source>
        <translation>%1（代码 %2）</translation>
    </message>
    <message>
        <source>Windows error</source>
        <translation>Windows 错误</translation>
    </message>
    <message>
        <source>The probe is in use by another program. Close the CubeIDE debug session or other programs that use the probe.</source>
        <translation>调试器正被其他程序占用。请关闭 CubeIDE 调试会话或其他使用该调试器的程序。</translation>
    </message>
    <message>
        <source>Could not open the probe: %1</source>
        <translation>无法打开调试器：%1</translation>
    </message>
    <message>
        <source>Could not start WinUSB: %1</source>
        <translation>无法启动 WinUSB：%1</translation>
    </message>
    <message>
        <source>The probe&apos;s USB endpoints were not found.</source>
        <translation>未找到调试器的 USB 端点。</translation>
    </message>
    <message>
        <source>The probe is not open.</source>
        <translation>调试器未打开。</translation>
    </message>
    <message>
        <source>USB write error: %1</source>
        <translation>USB 写入错误：%1</translation>
    </message>
    <message>
        <source>Incomplete USB write (%1/%2 bytes).</source>
        <translation>USB 写入不完整（%1/%2 字节）。</translation>
    </message>
    <message>
        <source>USB read error: %1</source>
        <translation>USB 读取错误：%1</translation>
    </message>
    <message>
        <source>Incomplete response from the probe (%1/%2 bytes).</source>
        <translation>调试器响应不完整（%1/%2 字节）。</translation>
    </message>
</context>
<context>
    <name>Sampler</name>
    <message>
        <source>The probe returned incomplete data.</source>
        <translation>调试器返回的数据不完整。</translation>
    </message>
    <message>
        <source>Could not open the CSV file: %1
%2</source>
        <translation>无法打开 CSV 文件：%1
%2</translation>
    </message>
    <message>
        <source>Could not write to the CSV file: %1</source>
        <translation>无法写入 CSV 文件：%1</translation>
    </message>
    <message>
        <source>Reading failed %1 times in a row: %2</source>
        <translation>连续 %1 次读取失败：%2</translation>
    </message>
</context>
<context>
    <name>VariableTree</name>
    <message>
        <source>&lt;b&gt;ELF variables&lt;/b&gt; — tick the ones to log</source>
        <translation>&lt;b&gt;ELF 变量&lt;/b&gt; — 勾选要记录的变量</translation>
    </message>
    <message>
        <source>Search variables…</source>
        <translation>搜索变量…</translation>
    </message>
    <message>
        <source>Variable</source>
        <translation>变量</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>类型</translation>
    </message>
    <message>
        <source>Address</source>
        <translation>地址</translation>
    </message>
    <message>
        <source>Size</source>
        <translation>大小</translation>
    </message>
    <message>
        <source>File</source>
        <translation>文件</translation>
    </message>
    <message>
        <source>This type cannot be logged</source>
        <translation>此类型无法记录</translation>
    </message>
    <message>
        <source>… showing the first %1 elements (%2 in total)</source>
        <translation>… 仅显示前 %1 个元素（共 %2 个）</translation>
    </message>
</context>
<context>
    <name>WatchTable</name>
    <message>
        <source>Plot</source>
        <translation>图表</translation>
    </message>
    <message>
        <source>Variable</source>
        <translation>变量</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>类型</translation>
    </message>
    <message>
        <source>Address</source>
        <translation>地址</translation>
    </message>
    <message>
        <source>Value</source>
        <translation>值</translation>
    </message>
    <message>
        <source>Ticked variables are drawn on the plot below</source>
        <translation>勾选的变量绘制在下方图表中</translation>
    </message>
    <message>
        <source>Remove Selected</source>
        <translation>移除所选</translation>
    </message>
    <message>
        <source>Remove All</source>
        <translation>全部移除</translation>
    </message>
    <message>
        <source>&lt;b&gt;Logged variables&lt;/b&gt; (%1)</source>
        <translation>&lt;b&gt;记录的变量&lt;/b&gt; (%1)</translation>
    </message>
    <message>
        <source>Show on plot</source>
        <translation>在图表中显示</translation>
    </message>
</context>
<context>
    <name>main</name>
    <message>
        <source>ELF file to load at startup</source>
        <translation>启动时加载的 ELF 文件</translation>
    </message>
    <message>
        <source>add a simulated probe for trying without hardware</source>
        <translation>添加模拟调试器，无需硬件即可试用</translation>
    </message>
    <message>
        <source>write the probe/driver report to a file and exit</source>
        <translation>将调试器/驱动报告写入文件后退出</translation>
    </message>
    <message>
        <source>FILE</source>
        <translation>文件</translation>
    </message>
</context>
</TS>
