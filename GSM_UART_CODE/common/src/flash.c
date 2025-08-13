/**
  ******************************************************************************
  * @file    flash.c
  * @author  CSEM SA
  * @brief   Source file of FLASH module.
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

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "drivers/flash.h"
#include "hal/hal_flash.h"
#include "sysflash/sysflash.h"
#include "bootutil/bootutil_log.h"

/* Private        ------------------------------------------------------------*/

/**
    * @brief  FLASH handle Structure definition
    */
typedef struct
{
    _IO uint32_t               ErrorCode;          /*!< FLASH error code                                                              */
}FLASH_process_t;

FLASH_process_t flash_process = {0};

#define HAL_FLASH_FLAG_QW_BANK1    HAL_FLASH_SR_QW
#define HAL_FLASH_FLAG_QW_BANK2    (HAL_FLASH_SR_QW | 0x80000000)

#define ENABLE_FLASH_CORRUPTION
#ifndef ENABLE_FLASH_CORRUPTION
uint32_t HAL_FLASH_Program(uint32_t* flash_address, uint32_t const* data_address);
#endif /* ENABLE_FLASH_CORRUPTION */

int8_t HAL_FLASH_erase(uint32_t SectorAdd);

void GetAddr(uint32_t Addr,uint32_t *StartAdd,uint32_t *EndAdd)
{
	if ((Addr >= PARA_START_ADDR ) && (Addr <= PARA_END_ADDR )) {
		*StartAdd = PARA_START_ADDR;
		*EndAdd = PARA_END_ADDR;
	}

	if ((Addr >= APP1_START_ADDR ) && (Addr <= APP1_END_ADDR)) {
		*StartAdd = APP1_START_ADDR;
		*EndAdd = APP1_END_ADDR;
	}

	if ((Addr >= APP2_START_ADDR ) && (Addr <= APP2_END_ADDR )) {
		*StartAdd = APP2_START_ADDR;
		*EndAdd = APP2_END_ADDR;
	}

	if ((Addr >= HW_INFO_START_ADDR ) && (Addr <= HW_INFO_END_ADDR )) {
		*StartAdd = HW_INFO_START_ADDR;
		*EndAdd = HW_INFO_END_ADDR;
	}
}

/**
 * @brief  Gets the page of a given address
 * @param  Addr: Address of the FLASH Memory
 * @retval The page of a given address
 */
static uint32_t GetPage(uint32_t Addr)
{
	uint32_t page = 0;

	if (Addr < (FLASH_BASE + FLASH_BANK_SIZE))
	{
		/* Bank 1 */
		page = (Addr - FLASH_BASE) / FLASH_PAGE_SIZE;
	}
	else
	{
		/* Bank 2 */
		page = (Addr - (FLASH_BASE + FLASH_BANK_SIZE)) / FLASH_PAGE_SIZE;
	}

	return page;
}

/**
 * @brief  Gets the bank of a given address
 * @param  Addr: Address of the FLASH Memory
 * @retval The bank of a given address
 */
static uint32_t GetBank(uint32_t Addr)
{
	uint32_t Bank = 0;

	if(Addr < BANK2_START_ADDRESS && Addr >= BANK1_START_ADDRESS)
	{
		Bank = FLASH_BANK_1;
	}
//	else if (Addr <= BANK2_LAST_ADDRESS && Addr >= BANK2_START_ADDRESS)
//	{
//		Bank = FLASH_BANK_2;
//	}
	return Bank;
}

/**
 * @brief  This function does an erase of all user flash area
 * @param  StartSector: start of user flash area
 * @retval 0: user flash area successfully erased
 *         1: error occurred
 */
int8_t HAL_FLASH_erase(uint32_t SectorAdd)
{
	uint32_t FlashAddress;
	uint32_t StartAdd, EndAdd;
	uint32_t PAGEError;
	static FLASH_EraseInitTypeDef EraseInitStruct;
	HAL_FLASH_Unlock();

	FlashAddress = SectorAdd;
	GetAddr(FlashAddress, &StartAdd, &EndAdd);

	uint32_t FirstPage = GetPage(StartAdd);

	uint32_t NbOfPages = GetPage(EndAdd) - FirstPage + 1;
	uint32_t BankNumber = GetBank(FlashAddress);

	/* Fill EraseInit structure*/
	EraseInitStruct.TypeErase = FLASH_TYPEERASE_SECTORS;

	//EraseInitStruct.TypeErase = FLASH_TYPEERASE_PAGES;
	EraseInitStruct.Banks = BankNumber;
	EraseInitStruct.Sector = FlashAddress;
	//EraseInitStruct.Page = FirstPage;
	uint32_t FirstSector = GetSector(StartAdd);
	uint32_t LastSector = GetSector(EndAdd);
	uint32_t NbOfSectors = LastSector - FirstSector + 1;
	EraseInitStruct.Sector = FirstSector;
	EraseInitStruct.NbSectors = NbOfSectors;
	//EraseInitStruct.NbPages = NbOfPages;
	EraseInitStruct.TypeErase = FLASH_TYPEERASE_SECTORS;
	EraseInitStruct.VoltageRange = FLASH_VOLTAGE_RANGE_3;
	if (HAL_FLASHEx_Erase(&EraseInitStruct, &PAGEError) != HAL_OK) {
		/*Error occurred while page erase.*/
		return HAL_FLASH_GetError();
	}

	HAL_FLASH_Lock();
	return (0);
}
/**
 * @brief  Get number of words
 * @param  Addr: Address of the FLASH Memory
 * @retval The bank of a given address
 */
uint32_t Quadword_Count(uint16_t Count)
{
	uint32_t Quadwords = 0;

	if (Count < 16) {
		Quadwords = 1;
	} else if ((Count % 16) != 0) {
		Quadwords = Count / 16;
		Quadwords++;
	} else {
		Quadwords = Count / 16;
	}

	return Quadwords;
}

//uint32_t GetSector(uint32_t Address) {
//    uint32_t sector = 0;
//
//    if (Address < 0x08020000) {
//        sector = (Address - 0x08000000) / 0x20000;  // 128 KB sectors (sectors 0-3)
//    } else if (Address < 0x08040000) {
//        sector = 4;  // 128 KB sector (sector 4)
//    } else if (Address < 0x08080000) {
//        sector = 5;  // 128 KB sector (sector 5)
//    } else if (Address < 0x080C0000) {
//        sector = 6;  // 128 KB sector (sector 6)
//    } else if (Address < 0x08100000) {
//        sector = 7;  // 128 KB sector (sector 7)
//    } else {
//        // Adjust as needed for your specific flash configuration
//        sector = 8;  // Example for additional sectors
//    }
//
//    return sector;
//}


uint32_t GetSector(uint32_t Address)
{
    if (Address < FLASH_SECTOR_1_ADDR) return FLASH_SECTOR_0;
    if (Address < FLASH_SECTOR_2_ADDR) return FLASH_SECTOR_1;
    if (Address < FLASH_SECTOR_3_ADDR) return FLASH_SECTOR_2;
    if (Address < FLASH_SECTOR_4_ADDR) return FLASH_SECTOR_3;
    if (Address < FLASH_SECTOR_5_ADDR) return FLASH_SECTOR_4;
    if (Address < FLASH_SECTOR_6_ADDR) return FLASH_SECTOR_5;
    if (Address < FLASH_SECTOR_7_ADDR) return FLASH_SECTOR_6;
    if (Address < FLASH_SECTOR_8_ADDR) return FLASH_SECTOR_7;
    if (Address < FLASH_SECTOR_9_ADDR) return FLASH_SECTOR_8;
    if (Address < FLASH_SECTOR_10_ADDR) return FLASH_SECTOR_9;
    if (Address < FLASH_SECTOR_11_ADDR) return FLASH_SECTOR_10;
    return FLASH_SECTOR_11;
}
/**
 * @brief  This function writes a data buffer in flash (data are 32-bit aligned).
 * @note   After writing data buffer, the flash content is checked.
 * @param  FlashAddress: start address for writing data buffer
 * @param  Data: pointer on data buffer
 * @param  DataLength: length of data buffer (unit is 32-bit word)
 * @retval 0: Data successfully written to Flash memory
 *         1: Error occurred while writing data in Flash memory
 *         2: Written Data in flash memory is different from expected one
 */
uint32_t minimal_flash_write(uint32_t uFlashAddress, const void* Data ,uint16_t DataLength)
 {
//	HAL_FLASH_Unlock();
//
//	uint32_t Quadwords = 0;
//
//	Quadwords = Quadword_Count(DataLength);
//
//	while (Quadwords) {
//		if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, uFlashAddress,
//				(uint32_t) Data) == HAL_OK) {
//			uFlashAddress +=16 // use StartPageAddress += 2 for half word and 8 for double word
//			Quadwords--;
//			Data += 16;
//		} else {
//			/* Error occurred while writing data in Flash memory*/
//			//BOOT_LOG_INF("Error Quadwords -%ld", Quadwords);
//			return HAL_FLASH_GetError();
//		}
//	}
//
//	HAL_FLASH_Lock();
//	return (0);



		uint32_t flashAddrlocal = uFlashAddress;
		HAL_FLASH_Unlock();
		for (uint32_t dataIndex  = 0; dataIndex < DataLength; dataIndex += 4)
		{
			/* Device voltage range supposed to be [2.7V to 3.6V], the operation will
	       be done by word */
			/* Program 32-bit word (4 bytes) into flash memory Extract 4 bytes of data */
			if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, flashAddrlocal,  *(uint32_t*)(Data + dataIndex)) == HAL_OK)
			{
				/* Move to the next address and next chunk of data (4 bytes) */
				/* Increment address by 4 (word size)*/
				flashAddrlocal += 4;
			}
			else
			{
				 HAL_FLASH_Lock();
				/* Error occurred while writing data in Flash memory */
				return (1);
			}
		}
		HAL_FLASH_Lock();
		return (0);
}

uint32_t minimal_flash_erase_sector(uint32_t addr) {
	uint32_t status = RET_OK;
	HAL_FLASH_Unlock();
	status = HAL_FLASH_erase(addr);
	HAL_FLASH_Lock();
	return status;
}

uint32_t minimal_flash_read(uint32_t addr, void* buf, size_t length){
	uint32_t status = RET_OK;
		memcpy((uint8_t *)buf, (uint8_t *) addr, length);
		return status;
}
