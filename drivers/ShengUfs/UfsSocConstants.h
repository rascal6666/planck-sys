// SPDX-License-Identifier: BSD-2-Clause-Patent
// Per-SoC constants for NativeUfs. Facts only, one block per SoC, no derived arithmetic:
// the blocks below were transcribed from the public clock drivers, so that a board can
// select its own block instead of inheriting SM8550's numbers.
//
// Select with -DUFS_SOC_SDM670 (SDM670/SDM710) or -DUFS_SOC_SDM850 (SDM850, same
// gcc-sdm845 UFS_PHY family). Both share the sdm845 register block.
// With no selector the SM8550 block is used, which is what upstream builds today.
//
// Sources:
//   SM8550 : drivers/clk/qcom/gcc-sm8550.c, transcribed in GccUfs.h before this file existed
//   SDM670 : drivers/clk/qcom/gcc-sdm845.c (SDM670 shares the sdm845 GCC on Linux)
//            clock ids confirmed against include/dt-bindings/clock/qcom,gcc-sdm845.h and the
//            board's own builtin.dtb: 0x82 AXI, 0x81 AHB, 0x8b UNIPRO_CORE, 0x84 ICE_CORE,
//            0x88 RX_SYMBOL_0, 0x8a TX_SYMBOL_0, 0x80 UFS_MEM_CLKREF, 0x2 AGGRE_AXI
//   SDM850 : planck (HUAWEI MateBook E 2019, SDM850). Linux sdm845.dtsi ufshc@1d84000
//            (std 0x1d84000/0x2500 + ICE 0x1d90000/0x8000), phy@1d87000, apps_smmu
//            0x15000000/0x80000, iommus = <&apps_smmu 0x100 0xf>, gcc-sdm845.c branch
//            offsets 0x7700c/0x77010/0x77014/0x77018/0x77054/0x77058/0x7708c/0x770a8 and
//            gcc_aggre_ufs_phy_axi_clk at 0x82024.
#ifndef NATIVE_UFS_SOC_CONSTANTS_H
#define NATIVE_UFS_SOC_CONSTANTS_H

// planck: this build does not pass -DUFS_SOC_*, so make SDM850 the default block.
#if !defined(UFS_SOC_SDM670) && !defined(UFS_SOC_SDM850) && !defined(UFS_SOC_SM8550)
#define UFS_SOC_SDM850 1
#endif

#if defined(UFS_SOC_SDM670) || defined(UFS_SOC_SDM850)

// SDM670 / SDM710 / SDM850 - ufshc@1d84000 + gcc@100000 (gcc-sdm845 UFS_PHY block).
#define GCC_BASE                            0x00100000ULL
#define UFS_HC_BASE                         0x01d84000ULL
#define UFS_HC_SIZE                         0x3000ULL
// The UFS PHY branch block sits in one 4 KiB page of GCC on this SoC too, so the
// read32 (gcc, offset - GCC_UFS_PAGE) form keeps working.
#define GCC_UFS_PAGE                        0x77000U
#define GCC_UFS_PHY_GDSCR                   0x77004U
#define GCC_UFS_PHY_AXI_ENABLE              0x7700cU
#define GCC_UFS_PHY_AHB_ENABLE              0x77010U
#define GCC_UFS_PHY_TX_SYMBOL0_ENABLE       0x77014U
#define GCC_UFS_PHY_RX_SYMBOL0_ENABLE       0x77018U
#define GCC_UFS_PHY_UNIPRO_CORE_ENABLE      0x77054U
#define GCC_UFS_PHY_ICE_CORE_ENABLE         0x77058U
#define GCC_UFS_PHY_PHY_AUX_ENABLE          0x7708cU
#define GCC_UFS_PHY_RX_SYMBOL1_ENABLE       0x770a8U
// Not in the 0x77000 page: gcc_aggre_ufs_phy_axi_clk lives at 0x82024 on this SoC, while
// SM8550 keeps it at 0x770e4. Anything that enables that branch needs its own mapping.
#define GCC_AGGRE_UFS_PHY_AXI_ENABLE        0x82024U
// gcc_ufs_mem_clkref_clk: SM8550 keeps the mem PHY GDSCR at 0x9e000, this SoC at 0x8c000.
#define GCC_UFS_MEM_PHY_PAGE                0x8c000U
// apps-SMMU: same base as SM8550, but this device's iommu@15000000 window is 0x80000 and
// the UFS host sits behind stream 0x100 with mask 0xf (iommus = <&apps_smmu 0x100 0xf>).
#define UFS_SMMU_BASE                       0x15000000ULL
#define UFS_SMMU_WINDOW                     0x80000U
#define UFS_STREAM_ID                       0x100U

#else

// SM8550 - the values upstream ShengUfs carries.
#define GCC_BASE                            0x00100000ULL
#define UFS_HC_BASE                         0x01d84000ULL
#define UFS_HC_SIZE                         0x3000ULL
#define GCC_UFS_PAGE                        0x77000U
#define GCC_UFS_PHY_GDSCR                   0x77004U
#define GCC_UFS_PHY_AXI_ENABLE              0x77018U
#define GCC_UFS_PHY_AHB_ENABLE              0x77024U
#define GCC_UFS_PHY_TX_SYMBOL0_ENABLE       0x77028U
#define GCC_UFS_PHY_RX_SYMBOL0_ENABLE       0x7702cU
#define GCC_UFS_PHY_UNIPRO_CORE_ENABLE      0x77068U
#define GCC_UFS_PHY_ICE_CORE_ENABLE         0x77074U
#define GCC_UFS_PHY_PHY_AUX_ENABLE          0x770b0U
#define GCC_UFS_PHY_RX_SYMBOL1_ENABLE       0x770ccU
#define GCC_AGGRE_UFS_PHY_AXI_ENABLE        0x770e4U
#define GCC_UFS_MEM_PHY_PAGE                0x9e000U
#define UFS_SMMU_BASE                       0x15000000ULL
#define UFS_SMMU_WINDOW                     0xd0000U
#define UFS_STREAM_ID                       0x60U

#endif

#endif
