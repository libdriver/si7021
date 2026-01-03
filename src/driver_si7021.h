/**
 * Copyright (c) 2015 - present LibDriver All rights reserved
 * 
 * The MIT License (MIT)
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE. 
 *
 * @file      driver_si7021.h
 * @brief     driver si7021 header file
 * @version   1.0.0
 * @author    Shifeng Li
 * @date      2026-01-30
 *
 * <h3>history</h3>
 * <table>
 * <tr><th>Date        <th>Version  <th>Author      <th>Description
 * <tr><td>2026/01/30  <td>1.0      <td>Shifeng Li  <td>first upload
 * </table>
 */

#ifndef DRIVER_SI7021_H
#define DRIVER_SI7021_H

#include <stdio.h>
#include <stdint.h>
#include <string.h>

#ifdef __cplusplus
extern "C"{
#endif

/**
 * @defgroup si7021_driver si7021 driver function
 * @brief    si7021 driver modules
 * @{
 */

/**
 * @addtogroup si7021_base_driver
 * @{
 */

/**
 * @brief si7021 bool enumeration definition
 */
typedef enum
{
    SI7021_BOOL_FALSE = 0x00,        /**< disable */
    SI7021_BOOL_TRUE  = 0x01,        /**< enable */
} si7021_bool_t;

/**
 * @brief si7021 resolution enumeration definition
 */
typedef enum
{
    SI7021_RESOLUTION_RH_12BIT_T_14_BIT = 0x00,        /**< rh 12bit temp 14bit */
    SI7021_RESOLUTION_RH_8BIT_T_12_BIT  = 0x01,        /**< rh 8bit temp 12bit */
    SI7021_RESOLUTION_RH_10BIT_T_13_BIT = 0x02,        /**< rh 10bit temp 13bit */
    SI7021_RESOLUTION_RH_11BIT_T_11_BIT = 0x03,        /**< rh 11bit temp 11bit */
} si7021_resolution_t;

/**
 * @brief si7021 vdd status enumeration definition
 */
typedef enum
{
    SI7021_VDD_STATUS_OK  = 0x00,        /**< vdd status ok */
    SI7021_VDD_STATUS_LOW = 0x01,        /**< vdd status low */
} si7021_vdd_status_t;

/**
 * @brief si7021 version enumeration definition
 */
typedef enum
{
    SI7021_VERSION_1 = 0x01,        /**< firmware version 1.0 */
    SI7021_VERSION_2 = 0x02,        /**< firmware version 2.0 */
} si7021_version_t;

/**
 * @brief si7021 mode enumeration definition
 */
typedef enum
{
    SI7021_MODE_HOLD_MASTER    = 0x00,        /**< hold master mode */
    SI7021_MODE_NO_HOLD_MASTER = 0x01,        /**< no hold master mode */
} si7021_mode_t;

/**
 * @brief si7021 handle structure definition
 */
typedef struct si7021_handle_s
{
    uint8_t (*iic_init)(void);                                                                    /**< point to an iic_init function address */
    uint8_t (*iic_deinit)(void);                                                                  /**< point to an iic_deinit function address */
    uint8_t (*iic_read)(uint8_t addr, uint8_t reg, uint8_t *buf, uint16_t len);                   /**< point to an iic_read function address */
    uint8_t (*iic_write)(uint8_t addr, uint8_t reg, uint8_t *buf, uint16_t len);                  /**< point to an iic_write function address */
    uint8_t (*iic_read_with_delay)(uint8_t addr, uint8_t reg,
                                   uint8_t *buf, uint16_t len, uint16_t ms);                      /**< point to an iic_read_with_delay function address */
    uint8_t (*iic_read_address16)(uint8_t addr, uint16_t reg, uint8_t *buf, uint16_t len);        /**< point to an iic_read_address16 function address */
    void (*delay_ms)(uint32_t ms);                                                                /**< point to a delay_ms function address */
    void (*debug_print)(const char *const fmt, ...);                                              /**< point to a debug_print function address */
    uint8_t inited;                                                                               /**< inited flag */
    uint8_t mode;                                                                                 /**< mode */
} si7021_handle_t;

/**
 * @brief si7021 information structure definition
 */
typedef struct si7021_info_s
{
    char chip_name[32];                /**< chip name */
    char manufacturer_name[32];        /**< manufacturer name */
    char interface[8];                 /**< chip interface name */
    float supply_voltage_min_v;        /**< chip min supply voltage */
    float supply_voltage_max_v;        /**< chip max supply voltage */
    float max_current_ma;              /**< chip max current */
    float temperature_min;             /**< chip min operating temperature */
    float temperature_max;             /**< chip max operating temperature */
    uint32_t driver_version;           /**< driver version */
} si7021_info_t;

/**
 * @}
 */

/**
 * @defgroup si7021_link_driver si7021 link driver function
 * @brief    si7021 link driver modules
 * @ingroup  si7021_driver
 * @{
 */

/**
 * @brief     initialize si7021_handle_t structure
 * @param[in] HANDLE pointer to a si7021 handle structure
 * @param[in] STRUCTURE si7021_handle_t
 * @note      none
 */
#define DRIVER_SI7021_LINK_INIT(HANDLE, STRUCTURE)                  memset(HANDLE, 0, sizeof(STRUCTURE))

/**
 * @brief     link iic_init function
 * @param[in] HANDLE pointer to a si7021 handle structure
 * @param[in] FUC pointer to an iic_init function address
 * @note      none
 */
#define DRIVER_SI7021_LINK_IIC_INIT(HANDLE, FUC)                   (HANDLE)->iic_init = FUC

/**
 * @brief     link iic_deinit function
 * @param[in] HANDLE pointer to a si7021 handle structure
 * @param[in] FUC pointer to an iic_deinit function address
 * @note      none
 */
#define DRIVER_SI7021_LINK_IIC_DEINIT(HANDLE, FUC)                 (HANDLE)->iic_deinit = FUC

/**
 * @brief     link iic_read function
 * @param[in] HANDLE pointer to a si7021 handle structure
 * @param[in] FUC pointer to an iic_read function address
 * @note      none
 */
#define DRIVER_SI7021_LINK_IIC_READ(HANDLE, FUC)                   (HANDLE)->iic_read = FUC

/**
 * @brief     link iic_read_with_delay function
 * @param[in] HANDLE pointer to a si7021 handle structure
 * @param[in] FUC pointer to an iic_read_with_delay function address
 * @note      none
 */
#define DRIVER_SI7021_LINK_IIC_READ_WITH_DELAY(HANDLE, FUC)        (HANDLE)->iic_read_with_delay = FUC

/**
 * @brief     link iic_read_address16 function
 * @param[in] HANDLE pointer to a si7021 handle structure
 * @param[in] FUC pointer to an iic_read_address16 function address
 * @note      none
 */
#define DRIVER_SI7021_LINK_IIC_READ_ADDRESS16(HANDLE, FUC)         (HANDLE)->iic_read_address16 = FUC

/**
 * @brief     link iic_write function
 * @param[in] HANDLE pointer to a si7021 handle structure
 * @param[in] FUC pointer to an iic_write function address
 * @note      none
 */
#define DRIVER_SI7021_LINK_IIC_WRITE(HANDLE, FUC)                  (HANDLE)->iic_write = FUC

/**
 * @brief     link delay_ms function
 * @param[in] HANDLE pointer to a si7021 handle structure
 * @param[in] FUC pointer to a delay_ms function address
 * @note      none
 */
#define DRIVER_SI7021_LINK_DELAY_MS(HANDLE, FUC)                   (HANDLE)->delay_ms = FUC

/**
 * @brief     link debug_print function
 * @param[in] HANDLE pointer to a si7021 handle structure
 * @param[in] FUC pointer to a debug_print function address
 * @note      none
 */
#define DRIVER_SI7021_LINK_DEBUG_PRINT(HANDLE, FUC)                (HANDLE)->debug_print = FUC

/**
 * @}
 */

/**
 * @defgroup si7021_base_driver si7021 base driver function
 * @brief    si7021 base driver modules
 * @ingroup  si7021_driver
 * @{
 */

/**
 * @brief      get chip's information
 * @param[out] *info pointer to an si7021 info structure
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 * @note       none
 */
uint8_t si7021_info(si7021_info_t *info);

/**
 * @brief     initialize the chip
 * @param[in] *handle pointer to a si7021 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 iic init failed
 *            - 2 handle is NULL
 *            - 3 linked functions is NULL
 *            - 4 read id failed
 *            - 5 id is invalid
 *            - 6 reset failed
 * @note      none
 */
uint8_t si7021_init(si7021_handle_t *handle);

/**
 * @brief     close the chip
 * @param[in] *handle pointer to a si7021 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 deinit failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 reset failed
 * @note      none
 */
uint8_t si7021_deinit(si7021_handle_t *handle);

/**
 * @brief      read the temperature and humidity data
 * @param[in]  *handle pointer to a si7021 handle structure
 * @param[out] *temperature_raw pointer to a raw temperature buffer
 * @param[out] *temperature_deg pointer to a converted temperature buffer
 * @param[out] *humidity_raw pointer to a raw humidity buffer
 * @param[out] *humidity_percentage pointer to a converted humidity buffer
 * @return     status code
 *             - 0 success
 *             - 1 read temperature humidity failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 crc check error
 * @note       none
 */
uint8_t si7021_read(si7021_handle_t *handle, uint16_t *temperature_raw, float *temperature_deg, 
                    uint16_t *humidity_raw, float *humidity_percentage);

/**
 * @brief      read the temperature
 * @param[in]  *handle pointer to a si7021 handle structure
 * @param[out] *temperature_raw pointer to a raw temperature buffer
 * @param[out] *temperature_deg pointer to a converted temperature buffer
 * @return     status code
 *             - 0 success
 *             - 1 read temperature failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 crc check error
 * @note       none
 */
uint8_t si7021_read_temperature(si7021_handle_t *handle, uint16_t *temperature_raw, float *temperature_deg);

/**
 * @brief     set mode
 * @param[in] *handle pointer to a si7021 handle structure
 * @param[in] mode chip mode
 * @return    status code
 *            - 0 success
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t si7021_set_mode(si7021_handle_t *handle, si7021_mode_t mode);

/**
 * @brief      get mode
 * @param[in]  *handle pointer to a si7021 handle structure
 * @param[out] *mode pointer to a chip mode buffer
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t si7021_get_mode(si7021_handle_t *handle, si7021_mode_t *mode);

/**
 * @brief     set heater current
 * @param[in] *handle pointer to a si7021 handle structure
 * @param[in] current heater current
 * @return    status code
 *            - 0 success
 *            - 1 set heater current failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 current > 0x0F
 * @note      none
 */
uint8_t si7021_set_heater_current(si7021_handle_t *handle, uint8_t current);

/**
 * @brief      get heater current
 * @param[in]  *handle pointer to a si7021 handle structure
 * @param[out] *current pointer to a heater current buffer
 * @return     status code
 *             - 0 success
 *             - 1 get heater current failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t si7021_get_heater_current(si7021_handle_t *handle, uint8_t *current);

/**
 * @brief     set chip resolution
 * @param[in] *handle pointer to a si7021 handle structure
 * @param[in] resolution chip resolution
 * @return    status code
 *            - 0 success
 *            - 1 set resolution failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t si7021_set_resolution(si7021_handle_t *handle, si7021_resolution_t resolution);

/**
 * @brief      get chip resolution
 * @param[in]  *handle pointer to a si7021 handle structure
 * @param[out] *resolution pointer to a chip resolution buffer
 * @return     status code
 *             - 0 success
 *             - 1 get resolution failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t si7021_get_resolution(si7021_handle_t *handle, si7021_resolution_t *resolution);

/**
 * @brief     enable or disable heater
 * @param[in] *handle pointer to a si7021 handle structure
 * @param[in] enable bool value
 * @return    status code
 *            - 0 success
 *            - 1 set heater failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t si7021_set_heater(si7021_handle_t *handle, si7021_bool_t enable);

/**
 * @brief      get heater status
 * @param[in]  *handle pointer to a si7021 handle structure
 * @param[out] *enable pointer to a bool value buffer
 * @return     status code
 *             - 0 success
 *             - 1 get heater failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t si7021_get_heater(si7021_handle_t *handle, si7021_bool_t *enable);

/**
 * @brief      get vdd status
 * @param[in]  *handle pointer to a si7021 handle structure
 * @param[out] *status pointer to a status buffer
 * @return     status code
 *             - 0 success
 *             - 1 get vdd status failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t si7021_get_vdd_status(si7021_handle_t *handle, si7021_vdd_status_t *status);

/**
 * @brief      get firmware revision
 * @param[in]  *handle pointer to a si7021 handle structure
 * @param[out] *version pointer to a version buffer
 * @return     status code
 *             - 0 success
 *             - 1 get firmware revision failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 version is invalid
 * @note       none
 */
uint8_t si7021_get_firmware_revision(si7021_handle_t *handle, si7021_version_t *version);

/**
 * @brief      get serial number
 * @param[in]  *handle pointer to a si7021 handle structure
 * @param[out] *number pointer to a number buffer
 * @return     status code
 *             - 0 success
 *             - 1 get serial number failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t si7021_get_serial_number(si7021_handle_t *handle, uint8_t number[8]);

/**
 * @brief     soft reset
 * @param[in] *handle pointer to a si7021 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 soft reset failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t si7021_soft_reset(si7021_handle_t *handle);

/**
 * @brief      convert the heater current to the register raw data
 * @param[in]  *handle pointer to a si7021 handle structure
 * @param[in]  ma current in ma
 * @param[out] *reg pointer to a register raw buffer
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t si7021_heater_current_convert_to_register(si7021_handle_t *handle, float ma, uint8_t *reg);

/**
 * @brief      convert the register raw data to the heater current
 * @param[in]  *handle pointer to a si7021 handle structure
 * @param[in]  reg register raw data
 * @param[out] *ma pointer to a current ma buffer
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t si7021_heater_current_convert_to_data(si7021_handle_t *handle, uint8_t reg, float *ma);

/**
 * @}
 */

/**
 * @defgroup si7021_extend_driver si7021 extend driver function
 * @brief    si7021 extend driver modules
 * @ingroup  si7021_driver
 * @{
 */

/**
 * @brief     set chip register
 * @param[in] *handle pointer to a si7021 handle structure
 * @param[in] reg register address
 * @param[in] *buf pointer to a data buffer
 * @param[in] len data buffer length
 * @return    status code
 *            - 0 success
 *            - 1 write failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t si7021_set_reg(si7021_handle_t *handle, uint8_t reg, uint8_t *buf, uint16_t len);

/**
 * @brief      get chip register
 * @param[in]  *handle pointer to a si7021 handle structure
 * @param[in]  reg register address
 * @param[out] *buf pointer to a data buffer
 * @param[in]  len data buffer length
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t si7021_get_reg(si7021_handle_t *handle, uint8_t reg, uint8_t *buf, uint16_t len);

/**
 * @brief      get chip register address16
 * @param[in]  *handle pointer to a si7021 handle structure
 * @param[in]  reg register address
 * @param[out] *buf pointer to a data buffer
 * @param[in]  len data buffer length
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t si7021_get_reg16(si7021_handle_t *handle, uint16_t reg, uint8_t *buf, uint16_t len);

/**
 * @}
 */

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif
