FILE:    readme.txt
TITLE:   G32R501 IAR ICF selection and layout
VERSION: 1.0.2
DATE:    2026-12-16

G32R501 IAR Linker Configuration Files (ICF)
============================================

Location: device_support/g32r501/common/icf/

Script names encode package / core / boot mode, for example:
  g32r501dxyx7_cpu0_cbus_flash.icf
  g32r501dxcx7_cpu1_itcm_flash.icf
  g32r501xyx7_cbus_flash_secure.icf

Hardware sizes
--------------
  xc:
    ITCM  0x00000000..0x0000FFFF (64 KB)
    DTCM  0x20000000..0x20003FFF (16 KB)
    Flash 0x08000000..0x0803FFFF (256 KB)

  dxy CPU0 (Eval examples default):
    ITCM  0x00000000..0x0000BFFF (48 KB)
    DTCM  0x20000000..0x20003FFF (16 KB)
    CPU0 Flash 0x08000000..0x0804FFFF (320 KB)
    CPU1 Flash stub 0x08050000..0x0809FFFF

  Stack / Heap default 0x1000 / 0x1000 for CPU0 masters (xc / xy / dxc / dxy);
  dxc and dxy CPU1 masters default to 0x400 / 0x400.
  Do not copy G32R502 numbers.

Script selection (product masters)
----------------------------------

| File | RAM vector | Notes |
|------|------------|-------|
| g32r501dxyx7_cpu0_cbus_flash.icf | Yes (__vector_region__) | **Eval examples default** |
| g32r501dxyx7_cpu0_cbus_flash_noramvector.icf | No (region 2) | Define LINKER_VECTOR_REGION_NONE |
| g32r501dxyx7_cpu0_itcm_ram.icf | Yes (default DTCM) | IR; ITCM bit must stay clear |
| g32r501dxyx7_cpu0_itcm_ram_noramvector.icf | No (region 2) | IR noramvector |
| g32r501xcx7_cbus_flash.icf | Yes | xc CF packaging / matrix gold |
| g32r501xcx7_cbus_flash_noramvector.icf | No | CF noramvector |
| g32r501xcx7_itcm_ram.icf | Yes (default DTCM) | IR boot; ITCM bit must stay clear |
| g32r501xcx7_itcm_ram_noramvector.icf | No | IR noramvector; LINKER_VECTOR_REGION_NONE |

All scripts in this directory
-----------------------------

xcx7_*
  g32r501xcx7_cbus_flash.icf
  g32r501xcx7_cbus_flash_noramvector.icf
  g32r501xcx7_itcm_flash.icf
  g32r501xcx7_itcm_ram.icf
  g32r501xcx7_itcm_ram_noramvector.icf

xyx7_*
  g32r501xyx7_cbus_flash.icf
  g32r501xyx7_cbus_flash_secure.icf
  g32r501xyx7_itcm_flash.icf
  g32r501xyx7_itcm_ram.icf

dxcx7_* (CPU0 / CPU1)
  g32r501dxcx7_cpu0_cbus_flash.icf
  g32r501dxcx7_cpu0_itcm_flash.icf
  g32r501dxcx7_cpu1_cbus_flash.icf
  g32r501dxcx7_cpu1_itcm_flash.icf

dxyx7_* CPU0
  g32r501dxyx7_cpu0_cbus_flash.icf
  g32r501dxyx7_cpu0_cbus_flash_noramvector.icf
  g32r501dxyx7_cpu0_cbus_flash_secure.icf
  g32r501dxyx7_cpu0_itcm_flash.icf
  g32r501dxyx7_cpu0_itcm_ram.icf
  g32r501dxyx7_cpu0_itcm_ram_noramvector.icf

dxyx7_* CPU1
  g32r501dxyx7_cpu1_cbus_flash.icf
  g32r501dxyx7_cpu1_cbus_flash_secure.icf
  g32r501dxyx7_cpu1_itcm_flash.icf

dxyx8q_* (ICF only; scatter and GNU scripts reuse the dxy_* masters)
  g32r501dxyx8q_cpu0_cbus_flash.icf
  g32r501dxyx8q_cpu0_itcm_flash.icf
  g32r501dxyx8q_cpu1_cbus_flash.icf
  g32r501dxyx8q_cpu1_itcm_flash.icf

Symbols (general Flash / IR masters)
------------------------------------
  __vector_region__     0=DTCM, 1=ITCM, 2=None
  __ICFEDIT_intvec_size__  0x400
  __ICFEDIT_rwzi_bank__    bit mask: bit0 DTCM, bit1 ITCM, bit2 SRAM1,
                           bit3 SRAM2, bit4 SRAM3
  __ICFEDIT_boot_status_snapshot_enable__  0/1 (last 0x20 of DTCM)
  itcm_ram masters ship 0x1D and fail the link when the ITCM bit is set
  G32R502 uses 0/1/2 enumerations instead of a bit mask; see
  device_support/g32r502/common/icf/readme.txt instead of reusing them here.

Regions
-------
  RAM_VEC_region / DTCM_DATA_region / DTCM_STACK_region
  sram1/2/3.share_data stay in SRAM1/2/3.
  CPU1 stub: section __cpu1_image is placed in every dxc_* master, in every
  dxy_* / dxyx8q_* master except dxyx7_cpu1_cbus_flash_secure, and in
  xcx7_itcm_flash, xyx7_cbus_flash, xyx7_itcm_flash.

Default (__vector_region__ = 0)
-------------------------------
  0x20000000..0x200003FF  .bss.ram.intvec
  0x20000400..             DTCM data / RW / HEAP
  top of DTCM              CSTACK (minus optional boot snapshot)
  DTCM budget: STACK+HEAP + 0x400 vector

noramvector
-----------
  No RAM vector slot; DTCM data from 0x20000000.
  Project Define: LINKER_VECTOR_REGION_NONE
  IR noramvector: startup/.intvec at ITCM 0x00000000 (not Flash).

Copy into your project
----------------------
Examples keep copies under project/IAR/. Update masters here first.
Example sync is a separate step (not part of common-only landing).

See also: common/sct/readme.txt (MDK), common/ld/readme.txt (Eclipse).
