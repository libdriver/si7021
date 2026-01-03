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
 * @file      driver_si7021_basic.c
 * @brief     driver si7021 basic source file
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

#include "driver_si7021_basic.h"

static si7021_handle_t gs_handle;        /**< si7021 handle */

/**
 * @brief  basic example init
 * @return status code
 *         - 0 success
 *         - 1 init failed
 * @note   none
 */
uint8_t si7021_basic_init(void)
{
    uint8_t reg;
    uint8_t res;
    
    /* link interface function */
    DRIVER_SI7021_LINK_INIT(&gs_handle, si7021_handle_t); 
    DRIVER_SI7021_LINK_IIC_INIT(&gs_handle, si7021_interface_iic_init);
    DRIVER_SI7021_LINK_IIC_DEINIT(&gs_handle, si7021_interface_iic_deinit);
    DRIVER_SI7021_LINK_IIC_READ(&gs_handle, si7021_interface_iic_read);
    DRIVER_SI7021_LINK_IIC_READ_WITH_DELAY(&gs_handle, si7021_interface_iic_read_with_delay);
    DRIVER_SI7021_LINK_IIC_READ_ADDRESS16(&gs_handle, si7021_interface_iic_read_address16);
    DRIVER_SI7021_LINK_IIC_WRITE(&gs_handle, si7021_interface_iic_write);
    DRIVER_SI7021_LINK_DELAY_MS(&gs_handle, si7021_interface_delay_ms);
    DRIVER_SI7021_LINK_DEBUG_PRINT(&gs_handle, si7021_interface_debug_print);
    
    /* si7021 init */
    res = si7021_init(&gs_handle);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: init failed.\n");
        
        return 1;
    }
    
    /* set default heater */
    res = si7021_set_heater(&gs_handle, SI7021_BASIC_DEFAULT_HEATER);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: set heater failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* current convert to register */
    res = si7021_heater_current_convert_to_register(&gs_handle, SI7021_BASIC_DEFAULT_HEATER_CURRENT, &reg);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: heater current convert to register failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* set default heater current */
    res = si7021_set_heater_current(&gs_handle, reg);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: set heater current failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* set default mode */
    res = si7021_set_mode(&gs_handle, SI7021_BASIC_DEFAULT_MODE);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: set mode failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* set default resolution */
    res = si7021_set_resolution(&gs_handle, SI7021_BASIC_DEFAULT_RESOLUTION);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: set resolution failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    return 0;
}

/**
 * @brief      basic example read
 * @param[out] *temperature_deg pointer to a converted temperature buffer
 * @param[out] *humidity_percentage pointer to a converted humidity buffer
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 * @note       none
 */
uint8_t si7021_basic_read(float *temperature_deg, float *humidity_percentage)
{
    uint16_t temperature_raw;
    uint16_t humidity_raw;
    
    /* read temperature and humidity */
    if (si7021_read(&gs_handle, (uint16_t *)&temperature_raw, temperature_deg,
                   (uint16_t *)&humidity_raw, humidity_percentage) != 0)
    {
        return 1;
    }
    
    return 0;
}

/**
 * @brief  basic example deinit
 * @return status code
 *         - 0 success
 *         - 1 deinit failed
 * @note   none
 */
uint8_t si7021_basic_deinit(void)
{
    /* deinit si7021 and close bus */
    if (si7021_deinit(&gs_handle) != 0)
    {
        return 1;
    }
    
    return 0;
}
