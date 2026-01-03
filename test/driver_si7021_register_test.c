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
 * @file      driver_si7021_register_test.c
 * @brief     driver si7021 register test source file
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
 
#include "driver_si7021_register_test.h"
#include <stdlib.h>

static si7021_handle_t gs_handle;        /**< si7021 handle */

/**
 * @brief  register test
 * @return status code
 *         - 0 success
 *         - 1 test failed
 * @note   none
 */
uint8_t si7021_register_test(void)
{
    uint8_t res;
    uint8_t reg;
    uint8_t current;
    uint8_t current_check;
    float ma;
    float ma_check;
    uint8_t number[8];
    si7021_mode_t mode;
    si7021_info_t info;
    si7021_bool_t enable;
    si7021_resolution_t resolution;
    si7021_vdd_status_t status;
    si7021_version_t version;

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
    
    /* get information */
    res = si7021_info(&info);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: get info failed.\n");
        
        return 1;
    }
    else
    {
        /* print chip info */
        si7021_interface_debug_print("si7021: chip is %s.\n", info.chip_name);
        si7021_interface_debug_print("si7021: manufacturer is %s.\n", info.manufacturer_name);
        si7021_interface_debug_print("si7021: interface is %s.\n", info.interface);
        si7021_interface_debug_print("si7021: driver version is %d.%d.\n", info.driver_version / 1000, (info.driver_version % 1000) / 100);
        si7021_interface_debug_print("si7021: min supply voltage is %0.1fV.\n", info.supply_voltage_min_v);
        si7021_interface_debug_print("si7021: max supply voltage is %0.1fV.\n", info.supply_voltage_max_v);
        si7021_interface_debug_print("si7021: max current is %0.2fmA.\n", info.max_current_ma);
        si7021_interface_debug_print("si7021: max temperature is %0.1fC.\n", info.temperature_max);
        si7021_interface_debug_print("si7021: min temperature is %0.1fC.\n", info.temperature_min);
    }
    
    /* start register test */
    si7021_interface_debug_print("si7021: start register test.\n");
    
    /* init */
    res = si7021_init(&gs_handle);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: init failed.\n");
        
        return 1;
    }
    
    /* si7021_set_mode/si7021_get_mode test */
    si7021_interface_debug_print("si7021: si7021_set_mode/si7021_get_mode test.\n");
    
    /* set hold master mode */
    res = si7021_set_mode(&gs_handle, SI7021_MODE_HOLD_MASTER);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: set mode failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    si7021_interface_debug_print("si7021: set hold master mode.\n");
    res = si7021_get_mode(&gs_handle, &mode);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: get mode failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* output */
    si7021_interface_debug_print("si7021: check mode %s.\n", (mode == SI7021_MODE_HOLD_MASTER) ? "ok" : "error");
    
    /* set no hold master mode */
    res = si7021_set_mode(&gs_handle, SI7021_MODE_NO_HOLD_MASTER);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: set mode failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    si7021_interface_debug_print("si7021: set no hold master mode.\n");
    res = si7021_get_mode(&gs_handle, &mode);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: get mode failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* output */
    si7021_interface_debug_print("si7021: check mode %s.\n", (mode == SI7021_MODE_NO_HOLD_MASTER) ? "ok" : "error");
    
    /* si7021_set_heater_current/si7021_get_heater_current test */
    si7021_interface_debug_print("si7021: si7021_set_heater_current/si7021_get_heater_current test.\n");
    
    current = rand() % 0xFU;
    res = si7021_set_heater_current(&gs_handle, current);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: set heater current failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    si7021_interface_debug_print("si7021: set heater current %d.\n", current);
    res = si7021_get_heater_current(&gs_handle, &current_check);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: get heater current failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* output */
    si7021_interface_debug_print("si7021: check heater current %s.\n", (current == current_check) ? "ok" : "error");
    
    /* si7021_set_resolution/si7021_get_resolution test */
    si7021_interface_debug_print("si7021: si7021_set_resolution/si7021_get_resolution test.\n");
    
    /* set resolution rh 12bit temp 14bit */
    res = si7021_set_resolution(&gs_handle, SI7021_RESOLUTION_RH_12BIT_T_14_BIT);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: set resolution failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    si7021_interface_debug_print("si7021: set resolution rh 12bit temp 14bit.\n");
    res = si7021_get_resolution(&gs_handle, &resolution);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: get resolution failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* output */
    si7021_interface_debug_print("si7021: check resolution %s.\n", (resolution == SI7021_RESOLUTION_RH_12BIT_T_14_BIT) ? "ok" : "error");
    
    /* set resolution rh 8bit temp 12bit */
    res = si7021_set_resolution(&gs_handle, SI7021_RESOLUTION_RH_8BIT_T_12_BIT);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: set resolution failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    si7021_interface_debug_print("si7021: set resolution rh 8bit temp 12bit.\n");
    res = si7021_get_resolution(&gs_handle, &resolution);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: get resolution failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* output */
    si7021_interface_debug_print("si7021: check resolution %s.\n", (resolution == SI7021_RESOLUTION_RH_8BIT_T_12_BIT) ? "ok" : "error");
    
    /* set resolution rh 10bit temp 13bit */
    res = si7021_set_resolution(&gs_handle, SI7021_RESOLUTION_RH_10BIT_T_13_BIT);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: set resolution failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    si7021_interface_debug_print("si7021: set resolution rh 10bit temp 13bit.\n");
    res = si7021_get_resolution(&gs_handle, &resolution);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: get resolution failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* output */
    si7021_interface_debug_print("si7021: check resolution %s.\n", (resolution == SI7021_RESOLUTION_RH_10BIT_T_13_BIT) ? "ok" : "error");
    
    /* set resolution rh 11bit temp 11bit */
    res = si7021_set_resolution(&gs_handle, SI7021_RESOLUTION_RH_11BIT_T_11_BIT);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: set resolution failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    si7021_interface_debug_print("si7021: set resolution rh 11bit temp 11bit.\n");
    res = si7021_get_resolution(&gs_handle, &resolution);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: get resolution failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* output */
    si7021_interface_debug_print("si7021: check resolution %s.\n", (resolution == SI7021_RESOLUTION_RH_11BIT_T_11_BIT) ? "ok" : "error");
    
    /* si7021_set_heater/si7021_get_heater test */
    si7021_interface_debug_print("si7021: si7021_set_heater/si7021_get_heater test.\n");
    
    /* enable heater */
    res = si7021_set_heater(&gs_handle, SI7021_BOOL_TRUE);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: set heater failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    si7021_interface_debug_print("si7021: enable heater.\n");
    res = si7021_get_heater(&gs_handle, &enable);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: get heater failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* output */
    si7021_interface_debug_print("si7021: check heater %s.\n", (enable == SI7021_BOOL_TRUE) ? "ok" : "error");
    
    /* disable heater */
    res = si7021_set_heater(&gs_handle, SI7021_BOOL_FALSE);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: set heater failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    si7021_interface_debug_print("si7021: disable heater.\n");
    res = si7021_get_heater(&gs_handle, &enable);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: get heater failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* output */
    si7021_interface_debug_print("si7021: check heater %s.\n", (enable == SI7021_BOOL_FALSE) ? "ok" : "error");
    
    /* si7021_get_vdd_status test */
    si7021_interface_debug_print("si7021: si7021_get_vdd_status test.\n");
    
    /* get vdd status */
    res = si7021_get_vdd_status(&gs_handle, &status);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: get vdd status failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* output */
    si7021_interface_debug_print("si7021: vdd status is %s.\n", (status == SI7021_VDD_STATUS_OK) ? "ok" : "low");
    
    /* si7021_get_firmware_revision test */
    si7021_interface_debug_print("si7021: si7021_get_firmware_revision test.\n");
    
    /* get firmware revision */
    res = si7021_get_firmware_revision(&gs_handle, &version);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: get firmware revision failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* output */
    si7021_interface_debug_print("si7021: firmware revision is 0x%02X.\n", (uint8_t)version);
    
    /* si7021_get_serial_number test */
    si7021_interface_debug_print("si7021: si7021_get_serial_number test.\n");
    
    /* get serial number */
    res = si7021_get_serial_number(&gs_handle, number);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: get serial number failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* output */
    si7021_interface_debug_print("si7021: serial number is 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X.\n", 
                                 number[0], number[1], number[2], number[3], number[4], number[5], number[6], number[7]);
    
    /* si7021_soft_reset test */
    si7021_interface_debug_print("si7021: si7021_soft_reset test.\n");
    
    /* soft reset */
    res = si7021_soft_reset(&gs_handle);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: soft reset failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* output */
    si7021_interface_debug_print("si7021: check soft reset %s.\n", (res == 0) ? "ok" : "error");
    
    /* si7021_heater_current_convert_to_register/si7021_heater_current_convert_to_data test */
    si7021_interface_debug_print("si7021: si7021_heater_current_convert_to_register/si7021_heater_current_convert_to_data test.\n");
    
    ma = (float)(rand() % 90);
    res = si7021_heater_current_convert_to_register(&gs_handle, ma, &reg);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: heater current convert to register failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    si7021_interface_debug_print("si7021: set heater current %0.1fmA.\n", ma);
    res = si7021_heater_current_convert_to_data(&gs_handle, reg, &ma_check);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: heater current convert to data failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* output */
    si7021_interface_debug_print("si7021: check heater current %0.1fmA.\n", ma_check);
    
    /* finish register */
    si7021_interface_debug_print("si7021: finish register test.\n");
    (void)si7021_deinit(&gs_handle);
    
    return 0;
}
