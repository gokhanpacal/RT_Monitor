<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="fr" sourcelanguage="en">
<context>
    <name>Diagnostics</name>
    <message>
        <source>%1 (kernel %2, %3)</source>
        <translation>%1 (noyau %2, %3)</translation>
    </message>
    <message>
        <source>USB debug devices:</source>
        <translation>Périphériques de débogage USB :</translation>
    </message>
    <message>
        <source>%1:%2%3  %4  [%5]  driver=%6  WinUSB=%7</source>
        <translation>%1:%2%3  %4  [%5]  pilote=%6  WinUSB=%7</translation>
    </message>
    <message>
        <source>no</source>
        <comment>WinUSB=no</comment>
        <translation>non</translation>
    </message>
    <message>
        <source>yes</source>
        <comment>WinUSB=yes</comment>
        <translation>oui</translation>
    </message>
    <message>
        <source>Could not list the USB devices: %1</source>
        <translation>Impossible de lister les périphériques USB : %1</translation>
    </message>
    <message>
        <source>(none)</source>
        <translation>(aucun)</translation>
    </message>
    <message>
        <source>Connected probes: %1</source>
        <translation>Sondes connectées : %1</translation>
    </message>
    <message>
        <source>Warning: %1</source>
        <translation>Avertissement : %1</translation>
    </message>
    <message>
        <source>ELF: %1 -&gt; %2 variables</source>
        <translation>ELF : %1 -&gt; %2 variables</translation>
    </message>
    <message>
        <source>Could not read the ELF: %1</source>
        <translation>Impossible de lire l&apos;ELF : %1</translation>
    </message>
</context>
<context>
    <name>Elf</name>
    <message>
        <source>The DWARF data is corrupt (%1).</source>
        <translation>Les données DWARF sont corrompues (%1).</translation>
    </message>
    <message>
        <source>Unsupported DWARF form (0x%1).</source>
        <translation>Forme DWARF non prise en charge (0x%1).</translation>
    </message>
    <message>
        <source>The ELF file is corrupt or incomplete.</source>
        <translation>Le fichier ELF est corrompu ou incomplet.</translation>
    </message>
    <message>
        <source>Could not open the file: %1
%2</source>
        <translation>Impossible d&apos;ouvrir le fichier : %1
%2</translation>
    </message>
    <message>
        <source>This is not an ELF file: %1</source>
        <translation>Ce n&apos;est pas un fichier ELF : %1</translation>
    </message>
    <message>
        <source>Unknown ELF class.</source>
        <translation>Classe ELF inconnue.</translation>
    </message>
    <message>
        <source>Big-endian ELF files are not supported.</source>
        <translation>Les fichiers ELF big-endian ne sont pas pris en charge.</translation>
    </message>
    <message>
        <source>Unsupported compressed section: %1</source>
        <translation>Section compressée non prise en charge : %1</translation>
    </message>
    <message>
        <source>Could not decompress the section: %1</source>
        <translation>Impossible de décompresser la section : %1</translation>
    </message>
    <message>
        <source>&lt;anonymous&gt;</source>
        <translation>&lt;anonyme&gt;</translation>
    </message>
    <message>
        <source>The ELF file has no debug (DWARF) information. Build the project with -g.</source>
        <translation>Le fichier ELF ne contient pas d&apos;informations de débogage (DWARF). Compilez le projet avec -g.</translation>
    </message>
</context>
<context>
    <name>LogPanel</name>
    <message>
        <source>Connection and Log</source>
        <translation>Connexion et enregistrement</translation>
    </message>
    <message>
        <source>Refresh</source>
        <translation>Actualiser</translation>
    </message>
    <message>
        <source>Search for connected probes again</source>
        <translation>Rechercher à nouveau les sondes connectées</translation>
    </message>
    <message>
        <source>J-Link only: device name (e.g. STM32F407VG, STM32G474RE).
&apos;cortex_m&apos; connects as a generic Cortex-M.
ST-Link and CMSIS-DAP do not use this field.</source>
        <translation>J-Link uniquement : nom du composant (p. ex. STM32F407VG, STM32G474RE).
&apos;cortex_m&apos; se connecte comme un Cortex-M générique.
ST-Link et CMSIS-DAP n&apos;utilisent pas ce champ.</translation>
    </message>
    <message>
        <source>Probe:</source>
        <translation>Sonde :</translation>
    </message>
    <message>
        <source>Target:</source>
        <translation>Cible :</translation>
    </message>
    <message>
        <source>Period:</source>
        <translation>Période :</translation>
    </message>
    <message>
        <source>Log folder:</source>
        <translation>Dossier des journaux :</translation>
    </message>
    <message>
        <source>Standard  ( ,  and  . )</source>
        <translation>Standard  ( ,  et  . )</translation>
    </message>
    <message>
        <source>Excel TR  ( ;  and  , )</source>
        <translation>Excel TR  ( ;  et  , )</translation>
    </message>
    <message>
        <source>■  Stop Logging</source>
        <translation>■  Arrêter l&apos;enregistrement</translation>
    </message>
    <message>
        <source>▶  Start Logging</source>
        <translation>▶  Démarrer l&apos;enregistrement</translation>
    </message>
    <message>
        <source>No probe found — is an ST-Link / J-Link / CMSIS-DAP plugged in?</source>
        <translation>Aucune sonde trouvée — un ST-Link / J-Link / CMSIS-DAP est-il branché ?</translation>
    </message>
    <message>
        <source>Choose the log folder</source>
        <translation>Choisir le dossier des journaux</translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <source>Ready</source>
        <translation>Prêt</translation>
    </message>
    <message>
        <source>Open ELF…</source>
        <translation>Ouvrir un ELF…</translation>
    </message>
    <message>
        <source>Reload</source>
        <translation>Recharger</translation>
    </message>
    <message>
        <source>Reads the ELF again after the firmware was rebuilt, keeping the selected variables.</source>
        <translation>Relit l&apos;ELF après une recompilation du firmware, en conservant les variables sélectionnées.</translation>
    </message>
    <message>
        <source>Light theme</source>
        <translation>Thème clair</translation>
    </message>
    <message>
        <source>Dark theme</source>
        <translation>Thème sombre</translation>
    </message>
    <message>
        <source>Color theme</source>
        <translation>Thème de couleurs</translation>
    </message>
    <message>
        <source>Language</source>
        <translation>Langue</translation>
    </message>
    <message>
        <source>No ELF file selected</source>
        <translation>Aucun fichier ELF sélectionné</translation>
    </message>
    <message>
        <source>built: %1</source>
        <translation>compilé : %1</translation>
    </message>
    <message>
        <source>A log is running. Stop it and quit?</source>
        <translation>Un enregistrement est en cours. L&apos;arrêter et quitter ?</translation>
    </message>
    <message>
        <source>Choose an ELF file</source>
        <translation>Choisir un fichier ELF</translation>
    </message>
    <message>
        <source>ELF (*.elf *.axf *.out);;All files (*)</source>
        <translation>ELF (*.elf *.axf *.out);;Tous les fichiers (*)</translation>
    </message>
    <message>
        <source>Reading ELF: %1 …</source>
        <translation>Lecture de l&apos;ELF : %1 …</translation>
    </message>
    <message>
        <source>Reading ELF… %1/%2 compilation units</source>
        <translation>Lecture de l&apos;ELF… %1/%2 unités de compilation</translation>
    </message>
    <message>
        <source>Could not read the ELF</source>
        <translation>Impossible de lire l&apos;ELF</translation>
    </message>
    <message>
        <source>Global/static variables found: %1</source>
        <translation>Variables globales/statiques trouvées : %1</translation>
    </message>
    <message>
        <source>Some variables were not found</source>
        <translation>Certaines variables sont introuvables</translation>
    </message>
    <message>
        <source>Variables that are not in the new ELF were removed from the list:</source>
        <translation>Les variables absentes du nouvel ELF ont été retirées de la liste :</translation>
    </message>
    <message>
        <source>The variable list cannot change while logging. Stop the log first.</source>
        <translation>La liste des variables ne peut pas changer pendant l&apos;enregistrement. Arrêtez d&apos;abord l&apos;enregistrement.</translation>
    </message>
    <message>
        <source>The plot shows at most %1 variables. Untick the &apos;Plot&apos; box of one first.</source>
        <translation>Le graphique affiche au plus %1 variables. Décochez d&apos;abord la case &apos;Graphique&apos; de l&apos;une d&apos;elles.</translation>
    </message>
    <message>
        <source>Stopping…</source>
        <translation>Arrêt en cours…</translation>
    </message>
    <message>
        <source>Open an ELF file first.</source>
        <translation>Ouvrez d&apos;abord un fichier ELF.</translation>
    </message>
    <message>
        <source>Tick at least one variable to log.</source>
        <translation>Cochez au moins une variable à enregistrer.</translation>
    </message>
    <message>
        <source>No probe is connected. Plug in the probe and press &apos;Refresh&apos;.</source>
        <translation>Aucune sonde connectée. Branchez la sonde et cliquez sur &apos;Actualiser&apos;.</translation>
    </message>
    <message>
        <source>Log folder</source>
        <translation>Dossier des journaux</translation>
    </message>
    <message>
        <source>Could not create the folder:
%1</source>
        <translation>Impossible de créer le dossier :
%1</translation>
    </message>
    <message>
        <source>Connecting…</source>
        <translation>Connexion…</translation>
    </message>
    <message>
        <source>● Recording  %1 samples  ·  %2 Hz  ·  %3 reads/sample  ·  %4 errors  ·  %5</source>
        <translation>● Enregistrement  %1 échantillons  ·  %2 Hz  ·  %3 lectures/échantillon  ·  %4 erreurs  ·  %5</translation>
    </message>
    <message>
        <source>(last error: %1)</source>
        <translation>(dernière erreur : %1)</translation>
    </message>
    <message>
        <source>Error: %1</source>
        <translation>Erreur : %1</translation>
    </message>
    <message>
        <source>Log stopped</source>
        <translation>Enregistrement arrêté</translation>
    </message>
    <message>
        <source>Log finished: %1 samples, %2 s, avg. %3 Hz  →  %4</source>
        <translation>Enregistrement terminé : %1 échantillons, %2 s, moy. %3 Hz  →  %4</translation>
    </message>
</context>
<context>
    <name>PlotPanel</name>
    <message>
        <source>All</source>
        <translation>Tout</translation>
    </message>
    <message>
        <source>%1 min</source>
        <translation>%1 min</translation>
    </message>
    <message>
        <source>Time span shown while following</source>
        <translation>Durée affichée en mode suivi</translation>
    </message>
    <message>
        <source>Follow</source>
        <translation>Suivre</translation>
    </message>
    <message>
        <source>Show the newest samples: the plot scrolls while logging.
Turns off when you zoom or pan.</source>
        <translation>Afficher les derniers échantillons : le graphique défile pendant l&apos;enregistrement.
Se désactive quand vous zoomez ou déplacez la vue.</translation>
    </message>
    <message>
        <source>Auto Y</source>
        <translation>Y auto</translation>
    </message>
    <message>
        <source>Scale the Y axis to the visible values</source>
        <translation>Ajuster l&apos;axe Y aux valeurs visibles</translation>
    </message>
    <message>
        <source>Reset View</source>
        <translation>Réinitialiser la vue</translation>
    </message>
    <message>
        <source>Turns Follow and Auto Y back on</source>
        <translation>Réactive Suivre et Y auto</translation>
    </message>
    <message>
        <source>Clear Cursors</source>
        <translation>Effacer les curseurs</translation>
    </message>
    <message>
        <source>Variable</source>
        <translation>Variable</translation>
    </message>
    <message>
        <source>Cursor 1</source>
        <translation>Curseur 1</translation>
    </message>
    <message>
        <source>Cursor 2</source>
        <translation>Curseur 2</translation>
    </message>
    <message>
        <source>Left click: Cursor 1  ·  Right click: Cursor 2  ·  drag a cursor to move it
Wheel: zoom time  ·  Ctrl+Wheel: zoom Y
Drag with the middle button or Ctrl+left button: pan</source>
        <translation>Clic gauche : curseur 1  ·  clic droit : curseur 2  ·  faites glisser un curseur pour le déplacer
Molette : zoom sur le temps  ·  Ctrl+molette : zoom sur Y
Glisser avec le bouton du milieu ou Ctrl+bouton gauche : déplacer la vue</translation>
    </message>
    <message>
        <source>Plot</source>
        <translation>Graphique</translation>
    </message>
    <message>
        <source>Window:</source>
        <translation>Fenêtre :</translation>
    </message>
    <message>
        <source>Time (s)</source>
        <translation>Temps (s)</translation>
    </message>
    <message>
        <source>This variable is not in the last log</source>
        <translation>Cette variable n&apos;est pas dans le dernier enregistrement</translation>
    </message>
    <message>
        <source>Place both cursors to measure Δt.</source>
        <translation>Placez les deux curseurs pour mesurer Δt.</translation>
    </message>
</context>
<context>
    <name>PlotView</name>
    <message>
        <source>No variables to plot: tick the &apos;Plot&apos; box in the table.</source>
        <translation>Aucune variable à tracer : cochez la case &apos;Graphique&apos; dans le tableau.</translation>
    </message>
    <message>
        <source>The ticked variables are drawn here when a log starts.</source>
        <translation>Les variables cochées sont tracées ici au démarrage d&apos;un enregistrement.</translation>
    </message>
</context>
<context>
    <name>Probe</name>
    <message>
        <source>target busy (WAIT)</source>
        <translation>cible occupée (WAIT)</translation>
    </message>
    <message>
        <source>access error (FAULT)</source>
        <translation>erreur d&apos;accès (FAULT)</translation>
    </message>
    <message>
        <source>no response from the target (NO ACK)</source>
        <translation>pas de réponse de la cible (NO ACK)</translation>
    </message>
    <message>
        <source>SWD response %1</source>
        <translation>réponse SWD %1</translation>
    </message>
    <message>
        <source>Could not open the CMSIS-DAP: %1</source>
        <translation>Impossible d&apos;ouvrir le CMSIS-DAP : %1</translation>
    </message>
    <message>
        <source>CMSIS-DAP (HID) write error: %1</source>
        <translation>Erreur d&apos;écriture CMSIS-DAP (HID) : %1</translation>
    </message>
    <message>
        <source>CMSIS-DAP (HID) read error: %1</source>
        <translation>Erreur de lecture CMSIS-DAP (HID) : %1</translation>
    </message>
    <message>
        <source>The probe does not respond (USB timeout).</source>
        <translation>La sonde ne répond pas (délai USB dépassé).</translation>
    </message>
    <message>
        <source>The probe was disconnected (USB). %1</source>
        <translation>La sonde a été déconnectée (USB). %1</translation>
    </message>
    <message>
        <source>Unexpected CMSIS-DAP response (command 0x%1).</source>
        <translation>Réponse CMSIS-DAP inattendue (commande 0x%1).</translation>
    </message>
    <message>
        <source>Incomplete CMSIS-DAP response.</source>
        <translation>Réponse CMSIS-DAP incomplète.</translation>
    </message>
    <message>
        <source>SWD protocol error.</source>
        <translation>Erreur de protocole SWD.</translation>
    </message>
    <message>
        <source>SWD access failed: %1.</source>
        <translation>Échec de l&apos;accès SWD : %1.</translation>
    </message>
    <message>
        <source>CMSIS-DAP probe not found (%1). Is it connected?</source>
        <translation>Sonde CMSIS-DAP introuvable (%1). Est-elle branchée ?</translation>
    </message>
    <message>
        <source>The CMSIS-DAP could not switch to SWD mode.</source>
        <translation>Le CMSIS-DAP n&apos;a pas pu passer en mode SWD.</translation>
    </message>
    <message>
        <source>Could not connect to the target MCU over SWD (%1). Check the cable, the target&apos;s power supply and the SWDIO/SWCLK/GND connections.</source>
        <translation>Impossible de se connecter au MCU cible en SWD (%1). Vérifiez le câble, l&apos;alimentation de la cible et les connexions SWDIO/SWCLK/GND.</translation>
    </message>
    <message>
        <source>Could not power up the target&apos;s debug unit.</source>
        <translation>Impossible d&apos;alimenter l&apos;unité de débogage de la cible.</translation>
    </message>
    <message>
        <source>JLink_x64.dll not found (SEGGER J-Link Software is not installed)</source>
        <translation>JLink_x64.dll introuvable (SEGGER J-Link Software n&apos;est pas installé)</translation>
    </message>
    <message>
        <source>The J-Link DLL has no %1 (old version?)</source>
        <translation>La DLL J-Link ne contient pas %1 (ancienne version ?)</translation>
    </message>
    <message>
        <source>J-Link is not available: %1.</source>
        <translation>J-Link indisponible : %1.</translation>
    </message>
    <message>
        <source>J-Link not found (%1). Is it connected, or in use by another program?</source>
        <translation>J-Link introuvable (%1). Est-il branché, ou utilisé par un autre programme ?</translation>
    </message>
    <message>
        <source>Could not open the J-Link: %1</source>
        <translation>Impossible d&apos;ouvrir le J-Link : %1</translation>
    </message>
    <message>
        <source>The J-Link did not accept the device name (%1): %2</source>
        <translation>Le J-Link n&apos;a pas accepté le nom du composant (%1) : %2</translation>
    </message>
    <message>
        <source>The J-Link could not connect to the target MCU%1. Check the cable, the target&apos;s power supply and the device name in the &apos;Target&apos; field.</source>
        <translation>Le J-Link n&apos;a pas pu se connecter au MCU cible%1. Vérifiez le câble, l&apos;alimentation de la cible et le nom du composant dans le champ &apos;Cible&apos;.</translation>
    </message>
    <message>
        <source>The address is outside 32 bits.</source>
        <translation>L&apos;adresse dépasse 32 bits.</translation>
    </message>
    <message>
        <source>Could not read address 0x%1%2.</source>
        <translation>Impossible de lire l&apos;adresse 0x%1%2.</translation>
    </message>
    <message>
        <source>Simulation (ELF initial values)</source>
        <translation>Simulation (valeurs initiales de l&apos;ELF)</translation>
    </message>
    <message>
        <source>Address 0x%1 is not in the ELF</source>
        <translation>L&apos;adresse 0x%1 n&apos;est pas dans l&apos;ELF</translation>
    </message>
    <message>
        <source>Could not list the USB probes: %1</source>
        <translation>Impossible de lister les sondes USB : %1</translation>
    </message>
    <message>
        <source>Could not list the J-Links: %1</source>
        <translation>Impossible de lister les J-Link : %1</translation>
    </message>
    <message>
        <source>Unknown probe: %1</source>
        <translation>Sonde inconnue : %1</translation>
    </message>
    <message>
        <source>error</source>
        <translation>erreur</translation>
    </message>
    <message>
        <source>could not read the target ID (IDCODE)</source>
        <translation>impossible de lire l&apos;ID de la cible (IDCODE)</translation>
    </message>
    <message>
        <source>AP wait (WAIT)</source>
        <translation>AP en attente (WAIT)</translation>
    </message>
    <message>
        <source>AP access error (FAULT)</source>
        <translation>erreur d&apos;accès AP (FAULT)</translation>
    </message>
    <message>
        <source>AP error</source>
        <translation>erreur AP</translation>
    </message>
    <message>
        <source>AP parity error</source>
        <translation>erreur de parité AP</translation>
    </message>
    <message>
        <source>DP wait (WAIT)</source>
        <translation>DP en attente (WAIT)</translation>
    </message>
    <message>
        <source>DP access error (FAULT)</source>
        <translation>erreur d&apos;accès DP (FAULT)</translation>
    </message>
    <message>
        <source>DP error</source>
        <translation>erreur DP</translation>
    </message>
    <message>
        <source>DP parity error</source>
        <translation>erreur de parité DP</translation>
    </message>
    <message>
        <source>AP write data error</source>
        <translation>erreur de données d&apos;écriture AP</translation>
    </message>
    <message>
        <source>AP sticky error</source>
        <translation>erreur persistante AP (sticky error)</translation>
    </message>
    <message>
        <source>AP sticky overrun</source>
        <translation>dépassement persistant AP (sticky overrun)</translation>
    </message>
    <message>
        <source>invalid AP</source>
        <translation>AP non valide</translation>
    </message>
    <message>
        <source>status 0x%1</source>
        <translation>état 0x%1</translation>
    </message>
    <message>
        <source>(no driver)</source>
        <translation>(pas de pilote)</translation>
    </message>
    <message>
        <source>No WinUSB driver found for %1. Install ST&apos;s ST-Link USB driver (STSW-LINK009).</source>
        <translation>Aucun pilote WinUSB trouvé pour %1. Installez le pilote USB ST-Link de ST (STSW-LINK009).</translation>
    </message>
    <message>
        <source>ST-Link %1 failed: %2.</source>
        <translation>ST-Link : échec de %1 : %2.</translation>
    </message>
    <message>
        <source>This ST-Link firmware (%1) does not support SWD. Update the ST-Link firmware with STM32CubeProgrammer.</source>
        <translation>Ce firmware ST-Link (%1) ne prend pas en charge SWD. Mettez à jour le firmware ST-Link avec STM32CubeProgrammer.</translation>
    </message>
    <message>
        <source>The ST-Link firmware is too old (%1, J24 or newer is needed). Update it with STM32CubeProgrammer.</source>
        <translation>Le firmware ST-Link est trop ancien (%1, J24 ou plus récent requis). Mettez-le à jour avec STM32CubeProgrammer.</translation>
    </message>
    <message>
        <source>speed list</source>
        <translation>la liste des vitesses</translation>
    </message>
    <message>
        <source>speed setting</source>
        <translation>le réglage de la vitesse</translation>
    </message>
    <message>
        <source>ST-Link not found (%1). Is it connected?</source>
        <translation>ST-Link introuvable (%1). Est-il branché ?</translation>
    </message>
    <message>
        <source>No WinUSB driver found for the ST-Link. Install ST&apos;s ST-Link USB driver (STSW-LINK009).</source>
        <translation>Aucun pilote WinUSB trouvé pour le ST-Link. Installez le pilote USB ST-Link de ST (STSW-LINK009).</translation>
    </message>
    <message>
        <source>Could not read address 0x%1: %2.</source>
        <translation>Impossible de lire l&apos;adresse 0x%1 : %2.</translation>
    </message>
    <message>
        <source>%1 (code %2)</source>
        <translation>%1 (code %2)</translation>
    </message>
    <message>
        <source>Windows error</source>
        <translation>Erreur Windows</translation>
    </message>
    <message>
        <source>The probe is in use by another program. Close the CubeIDE debug session or other programs that use the probe.</source>
        <translation>La sonde est utilisée par un autre programme. Fermez la session de débogage CubeIDE ou les autres programmes qui utilisent la sonde.</translation>
    </message>
    <message>
        <source>Could not open the probe: %1</source>
        <translation>Impossible d&apos;ouvrir la sonde : %1</translation>
    </message>
    <message>
        <source>Could not start WinUSB: %1</source>
        <translation>Impossible de démarrer WinUSB : %1</translation>
    </message>
    <message>
        <source>The probe&apos;s USB endpoints were not found.</source>
        <translation>Les points de terminaison USB de la sonde sont introuvables.</translation>
    </message>
    <message>
        <source>The probe is not open.</source>
        <translation>La sonde n&apos;est pas ouverte.</translation>
    </message>
    <message>
        <source>USB write error: %1</source>
        <translation>Erreur d&apos;écriture USB : %1</translation>
    </message>
    <message>
        <source>Incomplete USB write (%1/%2 bytes).</source>
        <translation>Écriture USB incomplète (%1/%2 octets).</translation>
    </message>
    <message>
        <source>USB read error: %1</source>
        <translation>Erreur de lecture USB : %1</translation>
    </message>
    <message>
        <source>Incomplete response from the probe (%1/%2 bytes).</source>
        <translation>Réponse incomplète de la sonde (%1/%2 octets).</translation>
    </message>
</context>
<context>
    <name>Sampler</name>
    <message>
        <source>The probe returned incomplete data.</source>
        <translation>La sonde a renvoyé des données incomplètes.</translation>
    </message>
    <message>
        <source>Could not open the CSV file: %1
%2</source>
        <translation>Impossible d&apos;ouvrir le fichier CSV : %1
%2</translation>
    </message>
    <message>
        <source>Could not write to the CSV file: %1</source>
        <translation>Impossible d&apos;écrire dans le fichier CSV : %1</translation>
    </message>
    <message>
        <source>Reading failed %1 times in a row: %2</source>
        <translation>La lecture a échoué %1 fois de suite : %2</translation>
    </message>
</context>
<context>
    <name>VariableTree</name>
    <message>
        <source>&lt;b&gt;ELF variables&lt;/b&gt; — tick the ones to log</source>
        <translation>&lt;b&gt;Variables de l&apos;ELF&lt;/b&gt; — cochez celles à enregistrer</translation>
    </message>
    <message>
        <source>Search variables…</source>
        <translation>Rechercher des variables…</translation>
    </message>
    <message>
        <source>Variable</source>
        <translation>Variable</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>Type</translation>
    </message>
    <message>
        <source>Address</source>
        <translation>Adresse</translation>
    </message>
    <message>
        <source>Size</source>
        <translation>Taille</translation>
    </message>
    <message>
        <source>File</source>
        <translation>Fichier</translation>
    </message>
    <message>
        <source>This type cannot be logged</source>
        <translation>Ce type ne peut pas être enregistré</translation>
    </message>
    <message>
        <source>… showing the first %1 elements (%2 in total)</source>
        <translation>… affichage des %1 premiers éléments (%2 au total)</translation>
    </message>
</context>
<context>
    <name>WatchTable</name>
    <message>
        <source>Plot</source>
        <translation>Graphique</translation>
    </message>
    <message>
        <source>Variable</source>
        <translation>Variable</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>Type</translation>
    </message>
    <message>
        <source>Address</source>
        <translation>Adresse</translation>
    </message>
    <message>
        <source>Value</source>
        <translation>Valeur</translation>
    </message>
    <message>
        <source>Ticked variables are drawn on the plot below</source>
        <translation>Les variables cochées sont tracées sur le graphique ci-dessous</translation>
    </message>
    <message>
        <source>Remove Selected</source>
        <translation>Retirer la sélection</translation>
    </message>
    <message>
        <source>Remove All</source>
        <translation>Tout retirer</translation>
    </message>
    <message>
        <source>&lt;b&gt;Logged variables&lt;/b&gt; (%1)</source>
        <translation>&lt;b&gt;Variables enregistrées&lt;/b&gt; (%1)</translation>
    </message>
    <message>
        <source>Show on plot</source>
        <translation>Afficher sur le graphique</translation>
    </message>
</context>
<context>
    <name>main</name>
    <message>
        <source>ELF file to load at startup</source>
        <translation>fichier ELF à charger au démarrage</translation>
    </message>
    <message>
        <source>add a simulated probe for trying without hardware</source>
        <translation>ajouter une sonde simulée pour essayer sans matériel</translation>
    </message>
    <message>
        <source>write the probe/driver report to a file and exit</source>
        <translation>écrire le rapport sondes/pilotes dans un fichier et quitter</translation>
    </message>
    <message>
        <source>FILE</source>
        <translation>FICHIER</translation>
    </message>
</context>
</TS>
