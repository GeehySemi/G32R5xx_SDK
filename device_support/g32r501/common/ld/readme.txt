FILE:    readme.txt
TITLE:   G32R501 GNU linker script selection and layout
VERSION: 1.0.2
DATE:    2026-12-16

G32R501 GNU Linker Scripts (Eclipse / GCC / Clang)
==================================================

Location: device_support/g32r501/common/ld/

Hardware sizes
--------------
  xc masters:
    ITCM  64 KB @ 0x00000000
    DTCM  16 KB @ 0x20000000
    Flash 256 KB @ 0x08000000

  dxy CPU0 (Eval examples default):
    ITCM  48 KB @ 0x00000000
    DTCM  16 KB @ 0x20000000
    CPU0 Flash 320 KB @ 0x08000000
    CPU1 Flash stub 320 KB @ 0x08050000

  SRAM1/2/3  8/8/32 KB (share_data)
  Stack default 0x1000 (CPU0 masters) / 0x400 (CPU1 masters); Heap default 0
  (matches prior xc ld style)
  Do not copy G32R502 numbers (ITCM 16 KB / DTCM 24 KB).

Script selection (product masters)
----------------------------------

| File | Template ID | RAM vector | Notes |
|------|-------------|------------|-------|
| g32r501dxy_cpu0_cbus_flash.ld | CF-V0-R0 (dxy) | DTCM 0x400 | **Eval examples default** |
| g32r501dxy_cpu0_cbus_flash_noramvector.ld | CF-NV-R0 (dxy) | None | LINKER_VECTOR_REGION_NONE |
| g32r501dxy_cpu0_itcm_ram.ld | IR-V0-R0 (dxy) | DTCM 0x400 | CODE in ITCM 48 KB; RWZI keeps ITCM bit clear |
| g32r501dxy_cpu0_itcm_ram_noramvector.ld | IR-NV-R0 (dxy) | None | IR noramvector |
| g32r501xc_cbus_flash.ld | CF-V0-R0 | DTCM 0x400 | xc CF gold |
| g32r501xc_cbus_flash_noramvector.ld | CF-NV-R0 | None | CF noramvector |
| g32r501xc_itcm_ram.ld | IR-V0-R0 | DTCM 0x400 | CODE in ITCM; RWZI keeps ITCM bit clear |
| g32r501xc_itcm_ram_noramvector.ld | IR-NV-R0 | None | IR noramvector |

All scripts in this directory
-----------------------------

xc_*
  g32r501xc_cbus_flash.ld
  g32r501xc_cbus_flash_noramvector.ld
  g32r501xc_itcm_flash.ld
  g32r501xc_itcm_ram.ld
  g32r501xc_itcm_ram_noramvector.ld

xy_*
  g32r501xy_cbus_flash.ld
  g32r501xy_cbus_flash_secure.ld
  g32r501xy_itcm_flash.ld
  g32r501xy_itcm_ram.ld

dxc_* (CPU0 / CPU1)
  g32r501dxc_cpu0_cbus_flash.ld
  g32r501dxc_cpu0_itcm_flash.ld
  g32r501dxc_cpu1_cbus_flash.ld
  g32r501dxc_cpu1_itcm_flash.ld

dxy_* CPU0
  g32r501dxy_cpu0_cbus_flash.ld
  g32r501dxy_cpu0_cbus_flash_noramvector.ld
  g32r501dxy_cpu0_cbus_flash_secure.ld
  g32r501dxy_cpu0_itcm_flash.ld
  g32r501dxy_cpu0_itcm_ram.ld
  g32r501dxy_cpu0_itcm_ram_noramvector.ld

dxy_* CPU1
  g32r501dxy_cpu1_cbus_flash.ld
  g32r501dxy_cpu1_cbus_flash_secure.ld
  g32r501dxy_cpu1_itcm_flash.ld

Memory fragments (not standalone masters)
-----------------------------------------
  g32r501xxx_peripheral_memory.ld   MEMORY-only fragment for the peripheral
                                    register blocks (ADCA..QEP, CLK_CFG, ...).
  g32r501xxx_dcs_memory.ld          MEMORY-only fragment for the DCS / OTP window.

  Eclipse projects pass these next to the layout master in the linker
  "-T" script list (see .cproject "Script files (-T)"). Do not use either
  file alone as the project linker script.

Configuration Wizard / symbols
------------------------------
  __VECTOR_REGION / __VECTOR_SIZE / __RWZI_BANK / __BOOT_STATUS_SNAPSHOT_*
  VECTOR_RAM + DTCM_RAM + DTCM_STACK (general master)
  noramvector: no VECTOR_RAM; DTCM_RAM from DTCM base
  dxy/dxc CPU0: CPU1_FLASH + .cpu1_code
  Copy/zero tables keep itcm / dtcm / sram1..3 share_data entries as applicable
  __RWZI_BANK is a bit mask: bit0 DTCM, bit1 ITCM, bit2 SRAM1, bit3 SRAM2,
  bit4 SRAM3. Default 0x1F; itcm_ram masters ship 0x1D (ITCM bit clear).
  G32R502 uses 0/1/2 enumerations instead of a bit mask; see
  device_support/g32r502/common/ld/readme.txt instead of reusing them here.
  DTCM budget: STACK (+ HEAP if non-zero) + 0x400 vector when REGION=0

Default layout (Flash boot, general master)
-------------------------------------------
  0x20000000  VECTOR_RAM   .bss.ram.intvec / ram.intvec
  0x20000400  DTCM_RAM     .data / .bss / dtcm.* / .heap
  DTCM top    DTCM_STACK   .stack (+ optional boot snapshot)

itcm_ram layout
---------------
  .text / tables execute from ITCM_RAM; RW AT> FLASH for init images.
  IR noramvector: startup table / VTOR at ITCM 0x00000000 (not Flash).

noramvector
-----------
  Project must define: LINKER_VECTOR_REGION_NONE

Copy into your project
----------------------
Eclipse projects reference ${ProjDirPath}/g32r501*.ld under project/Eclipse/.
Update masters here first, then sync project copies when ready.

See also: common/sct/readme.txt (MDK), common/icf/readme.txt (IAR).
