/**
  ******************************************************************************
  * @file    flash.h
  * @author  CSEM SA
  * @brief   Header file of FLASH module.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2017 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */

#ifndef __DRIVERS_FLASH_H__
#define __DRIVERS_FLASH_H__

#include <stddef.h>
#include "hal/hal_util.h"

/* -------------------- REGISTERS -------------------- */

#define FLASH_SECTOR_SIZE                       8*1024

#define HAL_FLASH_SECTOR_SIZE                   FLASH_SECTOR_SIZE

// Size in bytes of a flash word (i.e., smallest write size)
#define HAL_FLASH_WORD_SIZE                 	32

// State of a flash 32-bit word after reset
#define HAL_FLASH_RESET_32BIT_STATE				0xFFFFFFFF


#define BOOT_START_ADDR   		(uint32_t)0x08000000
#define BOOT_END_ADDR     		((uint32_t)(0x08020000-1))

#define APP1_START_ADDR			(uint32_t)0x08020000
#define APP1_END_ADDR			((uint32_t)(0x08060000-1))

#define APP2_START_ADDR			(uint32_t)0x08060000
#define APP2_END_ADDR			((uint32_t)(0x080A0000-1))

#define HW_INFO_START_ADDR		(uint32_t)0x081F8000
#define HW_INFO_END_ADDR		((uint32_t)(0x081FC000-1))//Page 253 - 254

#define PARA_START_ADDR			(uint32_t)(0x081FC000)
#define PARA_END_ADDR			(uint32_t)0x081FFFFF//Page 255 - 256

//Flash Address
#define BANK1_START_ADDRESS											0x08000000
#define BANK1_LAST_ADDRESS											0x080FFFFF

#define BANK2_START_ADDRESS											0x08100000
#define BANK2_LAST_ADDRESS											0x081FFFFF

#define FLASH_BANK_2              0x00000002U                       /*!< Bank 2   */
#define FLASH_BANK_BOTH           (FLASH_BANK_1 | FLASH_BANK_2)     /*!< Bank1 and Bank2  */

#define FLASH_LATENCY_DEFAULT               FLASH_ACR_LATENCY_0WS   /*!< FLASH Zero Latency cycles   */

#define FLASH_SIZE_DEFAULT                  0x200000U               /*!< Flash memory default size */
#define FLASH_BLOCKBASED_NB_REG             (4U)                    /*!< 4 Block-based registers for each Flash bank */

#define FLASH_SIZE                          ((((*((uint16_t *)FLASHSIZE_BASE)) == 0xFFFFU)) ? FLASH_SIZE_DEFAULT : \
                                             ((((*((uint16_t *)FLASHSIZE_BASE)) == 0x0000U)) ? FLASH_SIZE_DEFAULT : \
                                              (((uint32_t)(*((uint16_t *)FLASHSIZE_BASE)) & (0xFFFFU)) << 10U)))

#define FLASH_BANK_SIZE                     (FLASH_SIZE >> 1U)

#define FLASH_PAGE_SIZE                     0x2000U  /* 8 KB */


//#define FLASH_SECTOR_0    0
//#define FLASH_SECTOR_1    1
//#define FLASH_SECTOR_2    2
//#define FLASH_SECTOR_3    3
//#define FLASH_SECTOR_4    4
//#define FLASH_SECTOR_5    5
//#define FLASH_SECTOR_6    6
//#define FLASH_SECTOR_7    7
//#define FLASH_SECTOR_8    8
//#define FLASH_SECTOR_9    9
//#define FLASH_SECTOR_10   10
//#define FLASH_SECTOR_11   11


#define FLASH_SECTOR_0_ADDR    0x08000000
#define FLASH_SECTOR_1_ADDR    0x08004000
#define FLASH_SECTOR_2_ADDR    0x08008000
#define FLASH_SECTOR_3_ADDR    0x0800C000
#define FLASH_SECTOR_4_ADDR    0x08010000
#define FLASH_SECTOR_5_ADDR    0x08020000
#define FLASH_SECTOR_6_ADDR    0x08040000
#define FLASH_SECTOR_7_ADDR    0x08060000
#define FLASH_SECTOR_8_ADDR    0x08080000
#define FLASH_SECTOR_9_ADDR    0x080A0000
#define FLASH_SECTOR_10_ADDR   0x080C0000
#define FLASH_SECTOR_11_ADDR   0x080E0000





#endif /* __DRIVERS_FLASH_H__ */
