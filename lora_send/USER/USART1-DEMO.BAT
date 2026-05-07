SET PATH=D:\keil5\ARM\ARMCC\Bin;C:\Windows\system32;C:\Windows;C:\Windows\System32\Wbem;C:\Windows\System32\WindowsPowerShell\v1.0\;C:\Windows\System32\OpenSSH\;C:\Users\Administrator\AppData\Local\Microsoft\WindowsApps;
SET CPU_TYPE=STM32F103C8
SET CPU_VENDOR=STMicroelectronics
SET UV2_TARGET=USART1-DEMO
SET CPU_CLOCK=0x00B71B00
"D:\keil5\ARM\ARMCC\Bin\ArmAsm" --Via ".\startup_stm32f10x_hd._ia"
"D:\keil5\ARM\ARMCC\Bin\ArmCC" --Via ".\main.__i"
"D:\keil5\ARM\ARMCC\Bin\ArmCC" --Via ".\stm32f10x_it.__i"
"D:\keil5\ARM\ARMCC\Bin\ArmCC" --Via ".\usart3.__i"
"D:\keil5\ARM\ARMCC\Bin\ArmCC" --Via ".\usart1.__i"
"D:\keil5\ARM\ARMCC\Bin\ArmCC" --Via ".\stm32f10x_gpio.__i"
"D:\keil5\ARM\ARMCC\Bin\ArmCC" --Via ".\stm32f10x_rcc.__i"
"D:\keil5\ARM\ARMCC\Bin\ArmCC" --Via ".\stm32f10x_usart.__i"
"D:\keil5\ARM\ARMCC\Bin\ArmCC" --Via ".\stm32f10x_adc.__i"
"D:\keil5\ARM\ARMCC\Bin\ArmCC" --Via ".\stm32f10x_dma.__i"
"D:\keil5\ARM\ARMCC\Bin\ArmCC" --Via ".\stm32f10x_flash.__i"
"D:\keil5\ARM\ARMCC\Bin\ArmCC" --Via ".\core_cm3.__i"
"D:\keil5\ARM\ARMCC\Bin\ArmCC" --Via ".\system_stm32f10x.__i"
"D:\keil5\ARM\ARMCC\Bin\ArmCC" --Via ".\lora.__i"
"D:\keil5\ARM\ARMCC\Bin\ArmCC" --Via ".\delay.__i"
"D:\keil5\ARM\ARMCC\Bin\ArmCC" --Via ".\dht11.__i"
"D:\keil5\ARM\ARMCC\Bin\ArmCC" --Via ".\adc.__i"
"D:\keil5\ARM\ARMCC\Bin\ArmLink" --Via ".\STM32-DEMO.lnp"
"D:\keil5\ARM\ARMCC\Bin\fromelf.exe" ".\STM32-DEMO.axf" --i32combined --output ".\STM32-DEMO.hex"
