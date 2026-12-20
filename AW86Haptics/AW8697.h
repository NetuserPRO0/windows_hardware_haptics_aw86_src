/*++
	Copyright (c) NetuserPRO. All Rights Reserved.

	Module Name:

		AW8697.h

	Abstract:

		The core haptics driver, responsible for
		communicating with the haptics controller.

	Environment:

		Kernel Mode

--*/

#define AW8697_CHIPID 0x97

//Registers
#define AW8697_REG_DBGSTAT   0x30
#define AW8697_REG_BSTDBG1   0x31
#define AW8697_REG_BSTDBG2   0x32
#define AW8697_REG_BSTDBG3   0x33
#define AW8697_REG_BSTCFG    0x34
#define AW8697_REG_ANADBG    0x35
#define AW8697_REG_ANACTR    0x36
#define AW8697_REG_CPDBG     0x37
#define AW8697_REG_GLBDBG    0x38
#define AW8697_REG_DATDBG    0x39
#define AW8697_REG_BSTDBG4   0x3a
#define AW8697_REG_BSTDBG5   0x3b
#define AW8697_REG_BSTDBG6   0x3c
#define AW8697_REG_HDRVDBG   0x3d
#define AW8697_REG_GLB_STATE 0x46
#define AW8697_REG_BST_AUTO  0x47


/* SYSST */
#define AW8697_BIT_SYSST_BSTERRS (1 << 7)

/* SYSINT */
#define AW8697_BIT_SYSINT_BSTERRI (1 << 7)

/* SYSINTM */
#define AW8697_BIT_SYSINTM_BSTERR_MASK (~(1 << 7))
#define AW8697_BIT_SYSINTM_BSTERR_OFF  (1 << 7)
#define AW8697_BIT_SYSINTM_BSTERR_EN   (0 << 7)

/* SYSCTRL */
#define AW8697_BIT_SYSCTRL_BST_MODE_MASK   (~(1 << 1))
#define AW8697_BIT_SYSCTRL_BST_MODE_BOOST  (1 << 1)
#define AW8697_BIT_SYSCTRL_BST_MODE_BYPASS (0 << 1)

/* DBGCTRL */
#define AW8697_BIT_DBGCTRL_INT_EDGE_MODE_MASK (~(1 << 3))
#define AW8697_BIT_DBGCTRL_INT_EDGE_MODE_POS  (1 << 3)
#define AW8697_BIT_DBGCTRL_INT_EDGE_MODE_BOTH (0 << 3)
#define AW8697_BIT_DBGCTRL_INT_MODE_MASK      (~(1 << 2))
#define AW8697_BIT_DBGCTRL_INT_MODE_LEVEL     (0 << 2)

// BSTCFG
#define AW8697_BIT_BSTCFG_PEAKCUR_MASK  (~(7 << 0))
#define AW8697_BIT_BSTCFG_PEAKCUR_4A    (7 << 0)
#define AW8697_BIT_BSTCFG_PEAKCUR_3P75A (6 << 0)
#define AW8697_BIT_BSTCFG_PEAKCUR_3P5A  (5 << 0)
#define AW8697_BIT_BSTCFG_PEAKCUR_3P25A (4 << 0)
#define AW8697_BIT_BSTCFG_PEAKCUR_3A    (3 << 0)
#define AW8697_BIT_BSTCFG_PEAKCUR_2P5A  (2 << 0)
#define AW8697_BIT_BSTCFG_PEAKCUR_2A    (1 << 0)
#define AW8697_BIT_BSTCFG_PEAKCUR_1P5A  (0 << 0)

// ANADBG
#define AW8697_BIT_ANADBG_IOC_MASK       (~(3 << 2))
#define AW8697_BIT_ANADBG_IOC_4P65A      (3 << 2)
#define AW8697_BIT_ANADBG_IOC_4P15A      (2 << 2)
#define AW8697_BIT_ANADBG_IOC_3P65A      (1 << 2)
#define AW8697_BIT_ANADBG_IOC_3P15A      (0 << 2)
/* FOR OVER CURRENT */
#define AW8697_BIT_ANADBG_IOC_OCDT_MASK  (~(3 << 0))

#define AW8697_BIT_ANADBG_IOC_OCDT_150NS (3 << 0)

// BSTDBG4
#define AW8697_BIT_BSTDBG4_BSTVOL_MASK (~(31 << 1))

/* BSTCFG */
#define AW8697_TRIM_MASK    (~(3 << 6))
#define AW8697_TRIM_DEFAULT (0x00)