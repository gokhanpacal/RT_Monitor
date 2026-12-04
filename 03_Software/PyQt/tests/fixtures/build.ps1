# Builds the test ELF files from sample.c with two compilers:
#   sample_gcc7.elf  -> GCC 7  (DWARF 4, old style bitfields: DW_AT_bit_offset)
#   sample_gcc14.elf -> GCC 14 (DWARF 5, DW_AT_data_bit_offset)
# Edit the paths below if your toolchains live elsewhere.
$ErrorActionPreference = "Stop"
$here  = Split-Path -Parent $MyInvocation.MyCommand.Path
$gcc7  = "C:\Program Files (x86)\GNU Tools ARM Embedded\7 2017-q4-major\bin\arm-none-eabi-gcc.exe"
$gcc14 = Get-ChildItem "C:\ST\STM32CubeIDE_*\STM32CubeIDE\plugins\*gnu-tools-for-stm32.14*\tools\bin\arm-none-eabi-gcc.exe" |
         Select-Object -First 1 -ExpandProperty FullName

$flags = @("-mcpu=cortex-m4", "-mthumb", "-mfloat-abi=hard", "-mfpu=fpv4-sp-d16", "-std=gnu11",
           "-g3", "-O0", "-nostdlib", "-Wl,-e,main",
           "-Wl,-Ttext=0x08000000", "-Wl,-Tdata=0x20000000")

& $gcc7  @flags "$here\sample.c" -o "$here\sample_gcc7.elf"
& $gcc14 @flags "$here\sample.c" -o "$here\sample_gcc14.elf"
Write-Host "OK"
