<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="pt_BR" sourcelanguage="en">
<context>
    <name>Diagnostics</name>
    <message>
        <source>%1 (kernel %2, %3)</source>
        <translation>%1 (kernel %2, %3)</translation>
    </message>
    <message>
        <source>USB debug devices:</source>
        <translation>Dispositivos de depuração USB:</translation>
    </message>
    <message>
        <source>%1:%2%3  %4  [%5]  driver=%6  WinUSB=%7</source>
        <translation>%1:%2%3  %4  [%5]  driver=%6  WinUSB=%7</translation>
    </message>
    <message>
        <source>no</source>
        <comment>WinUSB=no</comment>
        <translation>não</translation>
    </message>
    <message>
        <source>yes</source>
        <comment>WinUSB=yes</comment>
        <translation>sim</translation>
    </message>
    <message>
        <source>Could not list the USB devices: %1</source>
        <translation>Não foi possível listar os dispositivos USB: %1</translation>
    </message>
    <message>
        <source>(none)</source>
        <translation>(nenhum)</translation>
    </message>
    <message>
        <source>Connected probes: %1</source>
        <translation>Probes conectados: %1</translation>
    </message>
    <message>
        <source>Warning: %1</source>
        <translation>Aviso: %1</translation>
    </message>
    <message>
        <source>ELF: %1 -&gt; %2 variables</source>
        <translation>ELF: %1 -&gt; %2 variáveis</translation>
    </message>
    <message>
        <source>Could not read the ELF: %1</source>
        <translation>Não foi possível ler o ELF: %1</translation>
    </message>
</context>
<context>
    <name>Elf</name>
    <message>
        <source>The DWARF data is corrupt (%1).</source>
        <translation>Os dados DWARF estão corrompidos (%1).</translation>
    </message>
    <message>
        <source>Unsupported DWARF form (0x%1).</source>
        <translation>Forma DWARF não suportada (0x%1).</translation>
    </message>
    <message>
        <source>The ELF file is corrupt or incomplete.</source>
        <translation>O arquivo ELF está corrompido ou incompleto.</translation>
    </message>
    <message>
        <source>Could not open the file: %1
%2</source>
        <translation>Não foi possível abrir o arquivo: %1
%2</translation>
    </message>
    <message>
        <source>This is not an ELF file: %1</source>
        <translation>Este não é um arquivo ELF: %1</translation>
    </message>
    <message>
        <source>Unknown ELF class.</source>
        <translation>Classe ELF desconhecida.</translation>
    </message>
    <message>
        <source>Big-endian ELF files are not supported.</source>
        <translation>Arquivos ELF big-endian não são suportados.</translation>
    </message>
    <message>
        <source>Unsupported compressed section: %1</source>
        <translation>Seção compactada não suportada: %1</translation>
    </message>
    <message>
        <source>Could not decompress the section: %1</source>
        <translation>Não foi possível descompactar a seção: %1</translation>
    </message>
    <message>
        <source>&lt;anonymous&gt;</source>
        <translation>&lt;anônimo&gt;</translation>
    </message>
    <message>
        <source>The ELF file has no debug (DWARF) information. Build the project with -g.</source>
        <translation>O arquivo ELF não tem informações de depuração (DWARF). Compile o projeto com -g.</translation>
    </message>
</context>
<context>
    <name>LogPanel</name>
    <message>
        <source>Connection and Log</source>
        <translation>Conexão e registro</translation>
    </message>
    <message>
        <source>Refresh</source>
        <translation>Atualizar</translation>
    </message>
    <message>
        <source>Search for connected probes again</source>
        <translation>Procurar de novo os probes conectados</translation>
    </message>
    <message>
        <source>J-Link only: device name (e.g. STM32F407VG, STM32G474RE).
&apos;cortex_m&apos; connects as a generic Cortex-M.
ST-Link and CMSIS-DAP do not use this field.</source>
        <translation>Somente para J-Link: nome do dispositivo (ex.: STM32F407VG, STM32G474RE).
&apos;cortex_m&apos; conecta como um Cortex-M genérico.
ST-Link e CMSIS-DAP não usam este campo.</translation>
    </message>
    <message>
        <source>Probe:</source>
        <translation>Probe:</translation>
    </message>
    <message>
        <source>Target:</source>
        <translation>Alvo:</translation>
    </message>
    <message>
        <source>Period:</source>
        <translation>Período:</translation>
    </message>
    <message>
        <source>Log folder:</source>
        <translation>Pasta de logs:</translation>
    </message>
    <message>
        <source>Standard  ( ,  and  . )</source>
        <translation>Padrão  ( ,  e  . )</translation>
    </message>
    <message>
        <source>Excel TR  ( ;  and  , )</source>
        <translation>Excel TR  ( ;  e  , )</translation>
    </message>
    <message>
        <source>■  Stop Logging</source>
        <translation>■  Parar registro</translation>
    </message>
    <message>
        <source>▶  Start Logging</source>
        <translation>▶  Iniciar registro</translation>
    </message>
    <message>
        <source>No probe found — is an ST-Link / J-Link / CMSIS-DAP plugged in?</source>
        <translation>Nenhum probe encontrado — há um ST-Link / J-Link / CMSIS-DAP conectado?</translation>
    </message>
    <message>
        <source>Choose the log folder</source>
        <translation>Escolher a pasta de logs</translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <source>Ready</source>
        <translation>Pronto</translation>
    </message>
    <message>
        <source>Open ELF…</source>
        <translation>Abrir ELF…</translation>
    </message>
    <message>
        <source>Reload</source>
        <translation>Recarregar</translation>
    </message>
    <message>
        <source>Reads the ELF again after the firmware was rebuilt, keeping the selected variables.</source>
        <translation>Lê o ELF de novo após recompilar o firmware, mantendo as variáveis selecionadas.</translation>
    </message>
    <message>
        <source>Light theme</source>
        <translation>Tema claro</translation>
    </message>
    <message>
        <source>Dark theme</source>
        <translation>Tema escuro</translation>
    </message>
    <message>
        <source>Color theme</source>
        <translation>Tema de cores</translation>
    </message>
    <message>
        <source>Language</source>
        <translation>Idioma</translation>
    </message>
    <message>
        <source>No ELF file selected</source>
        <translation>Nenhum arquivo ELF selecionado</translation>
    </message>
    <message>
        <source>built: %1</source>
        <translation>compilado: %1</translation>
    </message>
    <message>
        <source>A log is running. Stop it and quit?</source>
        <translation>Há um registro em andamento. Parar e sair?</translation>
    </message>
    <message>
        <source>Choose an ELF file</source>
        <translation>Escolher um arquivo ELF</translation>
    </message>
    <message>
        <source>ELF (*.elf *.axf *.out);;All files (*)</source>
        <translation>ELF (*.elf *.axf *.out);;Todos os arquivos (*)</translation>
    </message>
    <message>
        <source>Reading ELF: %1 …</source>
        <translation>Lendo ELF: %1 …</translation>
    </message>
    <message>
        <source>Reading ELF… %1/%2 compilation units</source>
        <translation>Lendo ELF… %1/%2 unidades de compilação</translation>
    </message>
    <message>
        <source>Could not read the ELF</source>
        <translation>Não foi possível ler o ELF</translation>
    </message>
    <message>
        <source>Global/static variables found: %1</source>
        <translation>Variáveis globais/estáticas encontradas: %1</translation>
    </message>
    <message>
        <source>Some variables were not found</source>
        <translation>Algumas variáveis não foram encontradas</translation>
    </message>
    <message>
        <source>Variables that are not in the new ELF were removed from the list:</source>
        <translation>As variáveis que não estão no novo ELF foram removidas da lista:</translation>
    </message>
    <message>
        <source>The variable list cannot change while logging. Stop the log first.</source>
        <translation>A lista de variáveis não pode mudar durante o registro. Pare o registro primeiro.</translation>
    </message>
    <message>
        <source>The plot shows at most %1 variables. Untick the &apos;Plot&apos; box of one first.</source>
        <translation>O gráfico mostra no máximo %1 variáveis. Desmarque primeiro a caixa &apos;Gráfico&apos; de uma delas.</translation>
    </message>
    <message>
        <source>Stopping…</source>
        <translation>Parando…</translation>
    </message>
    <message>
        <source>Open an ELF file first.</source>
        <translation>Abra primeiro um arquivo ELF.</translation>
    </message>
    <message>
        <source>Tick at least one variable to log.</source>
        <translation>Marque pelo menos uma variável para registrar.</translation>
    </message>
    <message>
        <source>No probe is connected. Plug in the probe and press &apos;Refresh&apos;.</source>
        <translation>Nenhum probe conectado. Conecte o probe e clique em &apos;Atualizar&apos;.</translation>
    </message>
    <message>
        <source>Log folder</source>
        <translation>Pasta de logs</translation>
    </message>
    <message>
        <source>Could not create the folder:
%1</source>
        <translation>Não foi possível criar a pasta:
%1</translation>
    </message>
    <message>
        <source>Connecting…</source>
        <translation>Conectando…</translation>
    </message>
    <message>
        <source>● Recording  %1 samples  ·  %2 Hz  ·  %3 reads/sample  ·  %4 errors  ·  %5</source>
        <translation>● Registrando  %1 amostras  ·  %2 Hz  ·  %3 leituras/amostra  ·  %4 erros  ·  %5</translation>
    </message>
    <message>
        <source>(last error: %1)</source>
        <translation>(último erro: %1)</translation>
    </message>
    <message>
        <source>Error: %1</source>
        <translation>Erro: %1</translation>
    </message>
    <message>
        <source>Log stopped</source>
        <translation>Registro interrompido</translation>
    </message>
    <message>
        <source>Log finished: %1 samples, %2 s, avg. %3 Hz  →  %4</source>
        <translation>Registro concluído: %1 amostras, %2 s, média %3 Hz  →  %4</translation>
    </message>
</context>
<context>
    <name>PlotPanel</name>
    <message>
        <source>All</source>
        <translation>Tudo</translation>
    </message>
    <message>
        <source>%1 min</source>
        <translation>%1 min</translation>
    </message>
    <message>
        <source>Time span shown while following</source>
        <translation>Intervalo de tempo mostrado ao acompanhar</translation>
    </message>
    <message>
        <source>Follow</source>
        <translation>Acompanhar</translation>
    </message>
    <message>
        <source>Show the newest samples: the plot scrolls while logging.
Turns off when you zoom or pan.</source>
        <translation>Mostrar as amostras mais recentes: o gráfico rola durante o registro.
Desliga ao aplicar zoom ou deslocar.</translation>
    </message>
    <message>
        <source>Auto Y</source>
        <translation>Y auto</translation>
    </message>
    <message>
        <source>Scale the Y axis to the visible values</source>
        <translation>Ajustar o eixo Y aos valores visíveis</translation>
    </message>
    <message>
        <source>Reset View</source>
        <translation>Redefinir visualização</translation>
    </message>
    <message>
        <source>Turns Follow and Auto Y back on</source>
        <translation>Reativa Acompanhar e Y auto</translation>
    </message>
    <message>
        <source>Clear Cursors</source>
        <translation>Remover cursores</translation>
    </message>
    <message>
        <source>Variable</source>
        <translation>Variável</translation>
    </message>
    <message>
        <source>Cursor 1</source>
        <translation>Cursor 1</translation>
    </message>
    <message>
        <source>Cursor 2</source>
        <translation>Cursor 2</translation>
    </message>
    <message>
        <source>Left click: Cursor 1  ·  Right click: Cursor 2  ·  drag a cursor to move it
Wheel: zoom time  ·  Ctrl+Wheel: zoom Y
Drag with the middle button or Ctrl+left button: pan</source>
        <translation>Clique esquerdo: cursor 1  ·  clique direito: cursor 2  ·  arraste um cursor para movê-lo
Roda: zoom no tempo  ·  Ctrl+roda: zoom em Y
Arrastar com o botão do meio ou Ctrl+botão esquerdo: deslocar</translation>
    </message>
    <message>
        <source>Plot</source>
        <translation>Gráfico</translation>
    </message>
    <message>
        <source>Window:</source>
        <translation>Janela:</translation>
    </message>
    <message>
        <source>Time (s)</source>
        <translation>Tempo (s)</translation>
    </message>
    <message>
        <source>This variable is not in the last log</source>
        <translation>Esta variável não está no último registro</translation>
    </message>
    <message>
        <source>Place both cursors to measure Δt.</source>
        <translation>Posicione os dois cursores para medir Δt.</translation>
    </message>
</context>
<context>
    <name>PlotView</name>
    <message>
        <source>No variables to plot: tick the &apos;Plot&apos; box in the table.</source>
        <translation>Nenhuma variável para plotar: marque a caixa &apos;Gráfico&apos; na tabela.</translation>
    </message>
    <message>
        <source>The ticked variables are drawn here when a log starts.</source>
        <translation>As variáveis marcadas são desenhadas aqui quando um registro começa.</translation>
    </message>
</context>
<context>
    <name>Probe</name>
    <message>
        <source>target busy (WAIT)</source>
        <translation>alvo ocupado (WAIT)</translation>
    </message>
    <message>
        <source>access error (FAULT)</source>
        <translation>erro de acesso (FAULT)</translation>
    </message>
    <message>
        <source>no response from the target (NO ACK)</source>
        <translation>o alvo não responde (NO ACK)</translation>
    </message>
    <message>
        <source>SWD response %1</source>
        <translation>resposta SWD %1</translation>
    </message>
    <message>
        <source>Could not open the CMSIS-DAP: %1</source>
        <translation>Não foi possível abrir o CMSIS-DAP: %1</translation>
    </message>
    <message>
        <source>CMSIS-DAP (HID) write error: %1</source>
        <translation>Erro de escrita CMSIS-DAP (HID): %1</translation>
    </message>
    <message>
        <source>CMSIS-DAP (HID) read error: %1</source>
        <translation>Erro de leitura CMSIS-DAP (HID): %1</translation>
    </message>
    <message>
        <source>The probe does not respond (USB timeout).</source>
        <translation>O probe não responde (tempo limite USB).</translation>
    </message>
    <message>
        <source>The probe was disconnected (USB). %1</source>
        <translation>O probe foi desconectado (USB). %1</translation>
    </message>
    <message>
        <source>Unexpected CMSIS-DAP response (command 0x%1).</source>
        <translation>Resposta CMSIS-DAP inesperada (comando 0x%1).</translation>
    </message>
    <message>
        <source>Incomplete CMSIS-DAP response.</source>
        <translation>Resposta CMSIS-DAP incompleta.</translation>
    </message>
    <message>
        <source>SWD protocol error.</source>
        <translation>Erro de protocolo SWD.</translation>
    </message>
    <message>
        <source>SWD access failed: %1.</source>
        <translation>Falha no acesso SWD: %1.</translation>
    </message>
    <message>
        <source>CMSIS-DAP probe not found (%1). Is it connected?</source>
        <translation>Probe CMSIS-DAP não encontrado (%1). Está conectado?</translation>
    </message>
    <message>
        <source>The CMSIS-DAP could not switch to SWD mode.</source>
        <translation>O CMSIS-DAP não conseguiu entrar no modo SWD.</translation>
    </message>
    <message>
        <source>Could not connect to the target MCU over SWD (%1). Check the cable, the target&apos;s power supply and the SWDIO/SWCLK/GND connections.</source>
        <translation>Não foi possível conectar ao MCU alvo via SWD (%1). Verifique o cabo, a alimentação do alvo e as conexões SWDIO/SWCLK/GND.</translation>
    </message>
    <message>
        <source>Could not power up the target&apos;s debug unit.</source>
        <translation>Não foi possível ligar a unidade de depuração do alvo.</translation>
    </message>
    <message>
        <source>JLink_x64.dll not found (SEGGER J-Link Software is not installed)</source>
        <translation>JLink_x64.dll não encontrada (o SEGGER J-Link Software não está instalado)</translation>
    </message>
    <message>
        <source>The J-Link DLL has no %1 (old version?)</source>
        <translation>A DLL do J-Link não tem %1 (versão antiga?)</translation>
    </message>
    <message>
        <source>J-Link is not available: %1.</source>
        <translation>J-Link indisponível: %1.</translation>
    </message>
    <message>
        <source>J-Link not found (%1). Is it connected, or in use by another program?</source>
        <translation>J-Link não encontrado (%1). Está conectado ou em uso por outro programa?</translation>
    </message>
    <message>
        <source>Could not open the J-Link: %1</source>
        <translation>Não foi possível abrir o J-Link: %1</translation>
    </message>
    <message>
        <source>The J-Link did not accept the device name (%1): %2</source>
        <translation>O J-Link não aceitou o nome do dispositivo (%1): %2</translation>
    </message>
    <message>
        <source>The J-Link could not connect to the target MCU%1. Check the cable, the target&apos;s power supply and the device name in the &apos;Target&apos; field.</source>
        <translation>O J-Link não conseguiu conectar ao MCU alvo%1. Verifique o cabo, a alimentação do alvo e o nome do dispositivo no campo &apos;Alvo&apos;.</translation>
    </message>
    <message>
        <source>The address is outside 32 bits.</source>
        <translation>O endereço está fora de 32 bits.</translation>
    </message>
    <message>
        <source>Could not read address 0x%1%2.</source>
        <translation>Não foi possível ler o endereço 0x%1%2.</translation>
    </message>
    <message>
        <source>Simulation (ELF initial values)</source>
        <translation>Simulação (valores iniciais do ELF)</translation>
    </message>
    <message>
        <source>Address 0x%1 is not in the ELF</source>
        <translation>O endereço 0x%1 não está no ELF</translation>
    </message>
    <message>
        <source>Could not list the USB probes: %1</source>
        <translation>Não foi possível listar os probes USB: %1</translation>
    </message>
    <message>
        <source>Could not list the J-Links: %1</source>
        <translation>Não foi possível listar os J-Links: %1</translation>
    </message>
    <message>
        <source>Unknown probe: %1</source>
        <translation>Probe desconhecido: %1</translation>
    </message>
    <message>
        <source>error</source>
        <translation>erro</translation>
    </message>
    <message>
        <source>could not read the target ID (IDCODE)</source>
        <translation>não foi possível ler o ID do alvo (IDCODE)</translation>
    </message>
    <message>
        <source>AP wait (WAIT)</source>
        <translation>AP em espera (WAIT)</translation>
    </message>
    <message>
        <source>AP access error (FAULT)</source>
        <translation>erro de acesso AP (FAULT)</translation>
    </message>
    <message>
        <source>AP error</source>
        <translation>erro AP</translation>
    </message>
    <message>
        <source>AP parity error</source>
        <translation>erro de paridade AP</translation>
    </message>
    <message>
        <source>DP wait (WAIT)</source>
        <translation>DP em espera (WAIT)</translation>
    </message>
    <message>
        <source>DP access error (FAULT)</source>
        <translation>erro de acesso DP (FAULT)</translation>
    </message>
    <message>
        <source>DP error</source>
        <translation>erro DP</translation>
    </message>
    <message>
        <source>DP parity error</source>
        <translation>erro de paridade DP</translation>
    </message>
    <message>
        <source>AP write data error</source>
        <translation>erro de dados de escrita AP</translation>
    </message>
    <message>
        <source>AP sticky error</source>
        <translation>erro persistente AP (sticky error)</translation>
    </message>
    <message>
        <source>AP sticky overrun</source>
        <translation>estouro persistente AP (sticky overrun)</translation>
    </message>
    <message>
        <source>invalid AP</source>
        <translation>AP inválido</translation>
    </message>
    <message>
        <source>status 0x%1</source>
        <translation>status 0x%1</translation>
    </message>
    <message>
        <source>(no driver)</source>
        <translation>(sem driver)</translation>
    </message>
    <message>
        <source>No WinUSB driver found for %1. Install ST&apos;s ST-Link USB driver (STSW-LINK009).</source>
        <translation>Nenhum driver WinUSB encontrado para %1. Instale o driver USB ST-Link da ST (STSW-LINK009).</translation>
    </message>
    <message>
        <source>ST-Link %1 failed: %2.</source>
        <translation>ST-Link: falha em %1: %2.</translation>
    </message>
    <message>
        <source>This ST-Link firmware (%1) does not support SWD. Update the ST-Link firmware with STM32CubeProgrammer.</source>
        <translation>Este firmware do ST-Link (%1) não suporta SWD. Atualize o firmware do ST-Link com o STM32CubeProgrammer.</translation>
    </message>
    <message>
        <source>The ST-Link firmware is too old (%1, J24 or newer is needed). Update it with STM32CubeProgrammer.</source>
        <translation>O firmware do ST-Link é antigo demais (%1, é necessário J24 ou mais recente). Atualize-o com o STM32CubeProgrammer.</translation>
    </message>
    <message>
        <source>speed list</source>
        <translation>lista de velocidades</translation>
    </message>
    <message>
        <source>speed setting</source>
        <translation>ajuste de velocidade</translation>
    </message>
    <message>
        <source>ST-Link not found (%1). Is it connected?</source>
        <translation>ST-Link não encontrado (%1). Está conectado?</translation>
    </message>
    <message>
        <source>No WinUSB driver found for the ST-Link. Install ST&apos;s ST-Link USB driver (STSW-LINK009).</source>
        <translation>Nenhum driver WinUSB encontrado para o ST-Link. Instale o driver USB ST-Link da ST (STSW-LINK009).</translation>
    </message>
    <message>
        <source>Could not read address 0x%1: %2.</source>
        <translation>Não foi possível ler o endereço 0x%1: %2.</translation>
    </message>
    <message>
        <source>%1 (code %2)</source>
        <translation>%1 (código %2)</translation>
    </message>
    <message>
        <source>Windows error</source>
        <translation>Erro do Windows</translation>
    </message>
    <message>
        <source>The probe is in use by another program. Close the CubeIDE debug session or other programs that use the probe.</source>
        <translation>O probe está em uso por outro programa. Feche a sessão de depuração do CubeIDE ou outros programas que usam o probe.</translation>
    </message>
    <message>
        <source>Could not open the probe: %1</source>
        <translation>Não foi possível abrir o probe: %1</translation>
    </message>
    <message>
        <source>Could not start WinUSB: %1</source>
        <translation>Não foi possível iniciar o WinUSB: %1</translation>
    </message>
    <message>
        <source>The probe&apos;s USB endpoints were not found.</source>
        <translation>Os endpoints USB do probe não foram encontrados.</translation>
    </message>
    <message>
        <source>The probe is not open.</source>
        <translation>O probe não está aberto.</translation>
    </message>
    <message>
        <source>USB write error: %1</source>
        <translation>Erro de escrita USB: %1</translation>
    </message>
    <message>
        <source>Incomplete USB write (%1/%2 bytes).</source>
        <translation>Escrita USB incompleta (%1/%2 bytes).</translation>
    </message>
    <message>
        <source>USB read error: %1</source>
        <translation>Erro de leitura USB: %1</translation>
    </message>
    <message>
        <source>Incomplete response from the probe (%1/%2 bytes).</source>
        <translation>Resposta incompleta do probe (%1/%2 bytes).</translation>
    </message>
</context>
<context>
    <name>Sampler</name>
    <message>
        <source>The probe returned incomplete data.</source>
        <translation>O probe retornou dados incompletos.</translation>
    </message>
    <message>
        <source>Could not open the CSV file: %1
%2</source>
        <translation>Não foi possível abrir o arquivo CSV: %1
%2</translation>
    </message>
    <message>
        <source>Could not write to the CSV file: %1</source>
        <translation>Não foi possível gravar no arquivo CSV: %1</translation>
    </message>
    <message>
        <source>Reading failed %1 times in a row: %2</source>
        <translation>A leitura falhou %1 vezes seguidas: %2</translation>
    </message>
</context>
<context>
    <name>VariableTree</name>
    <message>
        <source>&lt;b&gt;ELF variables&lt;/b&gt; — tick the ones to log</source>
        <translation>&lt;b&gt;Variáveis do ELF&lt;/b&gt; — marque as que deseja registrar</translation>
    </message>
    <message>
        <source>Search variables…</source>
        <translation>Pesquisar variáveis…</translation>
    </message>
    <message>
        <source>Variable</source>
        <translation>Variável</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>Tipo</translation>
    </message>
    <message>
        <source>Address</source>
        <translation>Endereço</translation>
    </message>
    <message>
        <source>Size</source>
        <translation>Tamanho</translation>
    </message>
    <message>
        <source>File</source>
        <translation>Arquivo</translation>
    </message>
    <message>
        <source>This type cannot be logged</source>
        <translation>Este tipo não pode ser registrado</translation>
    </message>
    <message>
        <source>… showing the first %1 elements (%2 in total)</source>
        <translation>… mostrando os primeiros %1 elementos (%2 no total)</translation>
    </message>
</context>
<context>
    <name>WatchTable</name>
    <message>
        <source>Plot</source>
        <translation>Gráfico</translation>
    </message>
    <message>
        <source>Variable</source>
        <translation>Variável</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>Tipo</translation>
    </message>
    <message>
        <source>Address</source>
        <translation>Endereço</translation>
    </message>
    <message>
        <source>Value</source>
        <translation>Valor</translation>
    </message>
    <message>
        <source>Ticked variables are drawn on the plot below</source>
        <translation>As variáveis marcadas são desenhadas no gráfico abaixo</translation>
    </message>
    <message>
        <source>Remove Selected</source>
        <translation>Remover selecionadas</translation>
    </message>
    <message>
        <source>Remove All</source>
        <translation>Remover todas</translation>
    </message>
    <message>
        <source>&lt;b&gt;Logged variables&lt;/b&gt; (%1)</source>
        <translation>&lt;b&gt;Variáveis registradas&lt;/b&gt; (%1)</translation>
    </message>
    <message>
        <source>Show on plot</source>
        <translation>Mostrar no gráfico</translation>
    </message>
</context>
<context>
    <name>main</name>
    <message>
        <source>ELF file to load at startup</source>
        <translation>arquivo ELF a carregar na inicialização</translation>
    </message>
    <message>
        <source>add a simulated probe for trying without hardware</source>
        <translation>adicionar um probe simulado para testar sem hardware</translation>
    </message>
    <message>
        <source>write the probe/driver report to a file and exit</source>
        <translation>gravar o relatório de probes/drivers em um arquivo e sair</translation>
    </message>
    <message>
        <source>FILE</source>
        <translation>ARQUIVO</translation>
    </message>
</context>
</TS>
