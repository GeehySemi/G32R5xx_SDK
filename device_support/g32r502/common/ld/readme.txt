FILE:    readme.txt
TITLE:   G32R502 GNU linker script selection
VERSION: 1.0.1
DATE:    2026-12-16

G32R502 GNU Linker Scripts (Eclipse / GCC / Clang)
==================================================

Location: device_support/g32r502/common/ld/

Script selection
----------------

| File | Code runs in | RAM vector (.bss.ram.intvec) | Typical use |
|------|--------------|------------------------------|-------------|
| g32r502xc_cbus_flash.ld | CBUS Flash | Yes (configurable) | Peripherals, eval, boot, mathlib integration |
| g32r502xc_itcm_ram.ld | ITCM RAM | Yes (configurable) | Low-latency app code + NVIC |
| g32r502xc_cbus_flash_noramvector.ld | CBUS Flash | No | DSP/math library benchmarks |
| g32r502xc_itcm_ram_noramvector.ld | ITCM RAM | No | DSP/math library benchmarks |

Memory fragment (not a product master)
--------------------------------------

  g32r502xxx_peripheral_memory.ld

MEMORY-only fragment holding the peripheral register blocks. Eclipse projects
pass it next to the layout master in the linker "-T" script list; it is not a
product master and must not be used alone.

Template directory
------------------

Quick reference for the 16 fixed-layout Eclipse templates:
  common/ld/_template/readme.txt

The parent directory keeps the 4 product masters listed above. The _template tree keeps the 16 fixed-layout LD variants used by the linker-script board-test matrix.

Layout notes
------------

- G32R502 remains a CBUS Flash + ITCM RAM + DTCM RAM device; no ITCM Flash view is added.
- __VECTOR_REGION values 0 / 1 / 2 keep the existing DTCM / ITCM / None meaning.
- __RWZI_BANK values 0 / 1 / 2 keep the existing DTCM / ITCM / spill meaning.
- itcm_ram / itcm_ram_noramvector still require generic RW/ZI to stay in DTCM.
- G32R502 has no system SRAM banks, so the RW/ZI control stays an enumeration.
  G32R501 uses a bit mask (see device_support/g32r501/common/ld/readme.txt).

Copy into your project
----------------------

Eclipse projects reference ${ProjDirPath}/g32r502xc_*.ld under project/Eclipse/.
After updating masters here, run:

  python python_tools/linker_sync/scripts/g32r502_sync_linker_copies.py --apply

Drop --apply for a preview. Stack / heap values and local Wizard edits in each
project copy are preserved.

See also: common/sct/readme.txt (MDK), common/icf/readme.txt (IAR).
