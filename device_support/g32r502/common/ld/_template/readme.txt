FILE:    readme.txt
TITLE:   G32R502 Eclipse LD template selection
VERSION: 1.0.1
DATE:    2026-12-16

G32R502 Eclipse Linker Script Templates
=======================================

Location: device_support/g32r502/common/ld/_template/

This directory holds the 16 fixed-layout Eclipse / llvm-lld masters used by the
linker-script verification matrix. Every template keeps its own capacity,
VECTOR mode, RWZI mode, and section placement.

Default product masters in the parent directory
-----------------------------------------------

  g32r502xc_cbus_flash.ld             -> CF-V0-R0
  g32r502xc_itcm_ram.ld               -> IR-V1-R0
  g32r502xc_cbus_flash_noramvector.ld -> CF-NV-R0
  g32r502xc_itcm_ram_noramvector.ld   -> IR-NV-R0

Template matrix
---------------

cbus_flash/
  g32r502xc_cbus_flash_vec_dtcm_rwzi_dtcm.ld    -> CF-V0-R0
  g32r502xc_cbus_flash_vec_dtcm_rwzi_itcm.ld    -> CF-V0-R1
  g32r502xc_cbus_flash_vec_dtcm_rwzi_spill.ld   -> CF-V0-R2
  g32r502xc_cbus_flash_vec_itcm_rwzi_dtcm.ld    -> CF-V1-R0
  g32r502xc_cbus_flash_vec_itcm_rwzi_itcm.ld    -> CF-V1-R1
  g32r502xc_cbus_flash_vec_itcm_rwzi_spill.ld   -> CF-V1-R2
  g32r502xc_cbus_flash_vec_none_rwzi_dtcm.ld    -> CF-V2-R0
  g32r502xc_cbus_flash_vec_none_rwzi_itcm.ld    -> CF-V2-R1
  g32r502xc_cbus_flash_vec_none_rwzi_spill.ld   -> CF-V2-R2

itcm_ram/
  g32r502xc_itcm_ram_vec_dtcm_rwzi_dtcm.ld      -> IR-V0-R0
  g32r502xc_itcm_ram_vec_itcm_rwzi_dtcm.ld      -> IR-V1-R0
  g32r502xc_itcm_ram_vec_none_rwzi_dtcm.ld      -> IR-V2-R0

cbus_flash_noramvector/
  g32r502xc_cbus_flash_noramvector_rwzi_dtcm.ld  -> CF-NV-R0
  g32r502xc_cbus_flash_noramvector_rwzi_itcm.ld  -> CF-NV-R1
  g32r502xc_cbus_flash_noramvector_rwzi_spill.ld -> CF-NV-R2

itcm_ram_noramvector/
  g32r502xc_itcm_ram_noramvector_rwzi_dtcm.ld    -> IR-NV-R0

Use in a project
----------------

1. Copy one chosen .ld file from _template/<family>/ into project/Eclipse/
2. Point the Eclipse linker script setting to that file
3. Keep stack / heap / boot snapshot edits in the project copy, not here
