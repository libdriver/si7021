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
 * @file      driver_si7021_basic.h
 * @brief     driver si7021 basic header file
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

#ifndef DRIVER_SI7021_BASIC_H
#define DRIVER_SI7021_BASIC_H

#include "driver_si7021_interface.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
 * @defgroup si7021_example_driver si7021 example driver function
 * @brief    si7021 example driver modules
 * @ingroup  si7021_driver
 * @{
 */

/**
 * @brief si7021 basic example default definition
 */
#define SI7021_BASIC_DEFAULT_HEATER            SI7021_BOOL_FALSE                          /**< disable heater */
#define SI7021_BASIC_DEFAULT_HEATER_CURRENT    3.09f                                      /**< 3.09mA */
#define SI7021_BASIC_DEFAULT_MODE              SI7021_MODE_HOLD_MASTER                    /**< hold master mode */
#define SI7021_BASIC_DEFAULT_RESOLUTION        SI7021_RESOLUTION_RH_12BIT_T_14_BIT        /**< rh 12bit temp 14bit */

/**
 * @brief  basic example init
 * @return status code
 *         - 0 success
 *         - 1 init failed
 * @note   none
 */
uint8_t si7021_basic_init(void);

/**
 * @brief  basic example deinit
 * @return status code
 *         - 0 success
 *         - 1 deinit failed
 * @note   none
 */
uint8_t si7021_basic_deinit(void);

/**
 * @brief      basic example read
 * @param[out] *temperature_deg pointer to a converted temperature buffer
 * @param[out] *humidity_percentage pointer to a converted humidity buffer
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 * @note       none
 */
uint8_t si7021_basic_read(float *temperature_deg, float *humidity_percentage);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif
