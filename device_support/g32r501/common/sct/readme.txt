FILE:    readme.txt
TITLE:   G32R501 MDK scatter file selection and layout
VERSION: 1.0.2
DATE:    2026-12-16

G32R501 MDK Scatter Files (Keil)
================================

Location: device_support/g32r501/common/sct/

G32R501 has multiple memory / core variants (xc/xy/dxc/dxy, cbus/itcm flash,
secure, cpu0/cpu1). Pick the script that matches the device and boot mode.

Hardware sizes
--------------
  xc (single-core packaging / IR matrix):
    ITCM  0x00000000 + 0x10000 (64 KB)
    DTCM  0x20000000 + 0x4000  (16 KB)
    Flash CBUS 0x08000000 + 0x40000 (256 KB)

  dxy CPU0 (Eval examples default family):
    ITCM  0x00000000 + 0xC000 (48 KB)   — NOT xc 64 KB
    DTCM  0x20000000 + 0x4000  (16 KB)
    CPU0 Flash 0x08000000 + 0x50000 (320 KB)
    CPU1 Flash 0x08050000 + 0x50000 (320 KB stub)

  SRAM1/2/3  as Wizard (default 8/8/32 KB)
  Do not copy G32R502 numbers (ITCM 16 KB / DTCM 24 KB).

Script selection (product masters)
----------------------------------

| File | Code runs in | RAM vector | Typical use |
|------|--------------|------------|-------------|
| g32r501dxy_cpu0_cbus_flash.sct | CBUS Flash | Yes (configurable) | **Eval / product examples default** |
| g32r501dxy_cpu0_cbus_flash_noramvector.sct | CBUS Flash | No | Lib / no Interrupt_initVectorTable (dxy) |
| g32r501dxy_cpu0_itcm_ram.sct | ITCM RAM | Yes (default DTCM) | dxy IR; RWZI keeps the ITCM bit clear |
| g32r501dxy_cpu0_itcm_ram_noramvector.sct | ITCM RAM | No | IR noramvector; define LINKER_VECTOR_REGION_NONE |
| g32r501xc_cbus_flash.sct | CBUS Flash | Yes (configurable) | xc packaging / CF matrix gold |
| g32r501xc_cbus_flash_noramvector.sct | CBUS Flash | No | Library / CF noramvector |
| g32r501xc_itcm_ram.sct | ITCM RAM | Yes (default DTCM) | xc IR boot; RWZI keeps the ITCM bit clear |
| g32r501xc_itcm_ram_noramvector.sct | ITCM RAM | No | IR noramvector; define LINKER_VECTOR_REGION_NONE |

Eval examples stay on **dxy_cpu0_cbus_flash** (do not silently retarget to xc_*).

All scripts in this directory
-----------------------------

xc_*
  g32r501xc_cbus_flash.sct
  g32r501xc_cbus_flash_noramvector.sct
  g32r501xc_itcm_flash.sct
  g32r501xc_itcm_ram.sct
  g32r501xc_itcm_ram_noramvector.sct

xy_*
  g32r501xy_cbus_flash.sct
  g32r501xy_cbus_flash_secure.sct
  g32r501xy_itcm_flash.sct
  g32r501xy_itcm_ram.sct

dxc_* (CPU0 / CPU1)
  g32r501dxc_cpu0_cbus_flash.sct
  g32r501dxc_cpu0_itcm_flash.sct
  g32r501dxc_cpu1_cbus_flash.sct
  g32r501dxc_cpu1_itcm_flash.sct

dxy_* CPU0
  g32r501dxy_cpu0_cbus_flash.sct
  g32r501dxy_cpu0_cbus_flash_noramvector.sct
  g32r501dxy_cpu0_cbus_flash_secure.sct
  g32r501dxy_cpu0_itcm_flash.sct
  g32r501dxy_cpu0_itcm_ram.sct
  g32r501dxy_cpu0_itcm_ram_noramvector.sct

dxy_* CPU1
  g32r501dxy_cpu1_cbus_flash.sct
  g32r501dxy_cpu1_cbus_flash_secure.sct
  g32r501dxy_cpu1_itcm_flash.sct

Notes on the non-default families
---------------------------------
  *_itcm_flash  Code executes from ITCM Flash at 0x00100000; CBUS Flash size is 0.
                xc   0x00100000 + 0x40000 (256 KB)
                xy   0x00100000 + 0xA0000 (640 KB)
                dxc  CPU0 0x00100000, CPU1 0x00120000, 128 KB each
                dxy  CPU0 0x00100000, CPU1 0x00150000, 320 KB each
  *_secure      Secure-boot companion scatter for the matching dxy/xy CBUS Flash master.
  dxc_*         Two 128 KB CBUS Flash banks (0x08000000 / 0x08020000). CPU1 side
                uses 8 KB ITCM / 8 KB DTCM, same as the dxy CPU1 masters.

Configuration Wizard
--------------------

  Vector Execution Region (__VECTOR_REGION)
    0 = DTCM - RAM vector at 0x20000000 (default)
    1 = ITCM - RAM vector at 0x00000000
    2 = None - no LR_VEC; full DTCM for RW (same idea as *_noramvector)

  Generic RW/ZI Placement (__RWZI_BANK) - bit mask
    bit0 DTCM, bit1 ITCM, bit2 SRAM1, bit3 SRAM2, bit4 SRAM3.
    Default 0x1F (all banks). itcm_ram masters default 0x1D (ITCM bit clear).
    SRAM bits require the matching __SRAM*_ENABLED, otherwise the build errors.
    Generic RW/ZI may spill across every selected bank.
    dtcm.*/itcm.* custom sections and sram*.share_data are fixed by the master.
    G32R502 uses 0/1/2 enumerations instead of a bit mask; see
    device_support/g32r502/common/sct/readme.txt instead of reusing them here.

  Boot Status Snapshot (__BOOT_STATUS_SNAPSHOT_ENABLE)
    0 = off (default); 1 = reserve last 0x20 of DTCM; stack top moves down.

  Stack Top Location (__STACK_TOP_LOCATION)
    0 = DTCM (default), 1 = SRAM1, 2 = SRAM2, 3 = SRAM3.

  Stack / Heap defaults: 0x1000 / 0x1000 for CPU0 masters (xc / xy / dxc / dxy);
  dxc and dxy CPU1 masters default to 0x400 / 0x400.
  DTCM budget reminder: STACK+HEAP + 0x400 vector when REGION=0.

Default layout (__VECTOR_REGION = 0, snapshot = 0) — Flash boot
---------------------------------------------------------------

  Flash       ER_ROM        code + const
  ITCM        RW_RAM_ITCM   itcm.instruction / itcm.ramfunc
  0x20000000  RW_VECTOR_VEC .bss.ram.intvec (LR_VEC, 0x400)
  0x20000400  RW_RAM_DTCM   data / bss / heap
  ...         ARM_LIB_STACK toward DTCM physical top 0x20004000
  SRAM1..3    sram*.share_data only
  (dxy/dxc CPU0) LR_ROM_CPU1 cpu1_code stub

itcm_ram: g32r501xc_itcm_ram.sct / g32r501dxy_cpu0_itcm_ram.sct
--------------------------------------------------------------------

  CODE executes from ITCM (xc 64 KB / dxy 48 KB); Code Execution Region = 1 (ITCM).
  VECTOR default 0 (DTCM). __RWZI_BANK must keep bit1 (ITCM) clear, so the
  shipped default is 0x1D. Product STACK/HEAP = 0x1000 / 0x1000.

noramvector
-----------

  No VECTOR Wizard / no LR_VEC; DTCM starts at 0x20000000.
  Project must define: LINKER_VECTOR_REGION_NONE
  CF noramvector: VTOR stays at Flash/startup table.
  IR noramvector: VTOR stays at ITCM startup table (0x00000000), not Flash.

Copy into your project
----------------------
Each SDK example keeps a copy under project/MDK/. Update masters here first,
then sync project copies when ready. (Example sync is a separate step.)

See also: common/icf/readme.txt (IAR), common/ld/readme.txt (Eclipse/GCC).
