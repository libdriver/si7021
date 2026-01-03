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
 * @file      driver_si7021_read_test.c
 * @brief     driver si7021 read test source file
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

#include "driver_si7021_read_test.h"

static si7021_handle_t gs_handle;        /**< si7021 handle */

/**
 * @brief     read test
 * @param[in] times test times
 * @return    status code
 *            - 0 success
 *            - 1 read failed
 * @note      none
 */
uint8_t si7021_read_test(uint32_t times)
{
    uint8_t res;
    uint8_t reg;
    uint32_t i;
    si7021_info_t info;
   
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

    /* get si7021 information */
    res = si7021_info(&info);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: get info failed.\n");
       
        return 1;
    }
    else
    {
        /* print si7021 information */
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
    
    /* start basic read test */
    si7021_interface_debug_print("si7021: start read test.\n");
    
    /* si7021 init */
    res = si7021_init(&gs_handle);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: init failed.\n");
       
        return 1;
    }
    
    /* disable heater */
    res = si7021_set_heater(&gs_handle, SI7021_BOOL_FALSE);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: set heater failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* 3.09mA */
    res = si7021_heater_current_convert_to_register(&gs_handle, 3.09f, &reg);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: heater current convert to register failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* set heater current */
    res = si7021_set_heater_current(&gs_handle, reg);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: set heater current failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* output */
    si7021_interface_debug_print("si7021: hold master mode test.\n");
    
    /* set hold master mode */
    res = si7021_set_mode(&gs_handle, SI7021_MODE_HOLD_MASTER);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: set mode failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* output */
    si7021_interface_debug_print("si7021: set rh 12bit temp 14bit.\n");
    
    /* set rh 12bit temp 14bit */
    res = si7021_set_resolution(&gs_handle, SI7021_RESOLUTION_RH_12BIT_T_14_BIT);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: set resolution failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* loop */
    for (i = 0; i < times; i++)
    {
        uint16_t temperature_raw;
        float temperature_s;
        uint16_t humidity_raw;
        float humidity_s;
        
        /* delay 1000ms */
        si7021_interface_delay_ms(1000);
        
        res = si7021_read(&gs_handle, &temperature_raw, &temperature_s, &humidity_raw, &humidity_s);
        if (res != 0)
        {
            si7021_interface_debug_print("si7021: read temperature humidity failed.\n");
            (void)si7021_deinit(&gs_handle);
            
            return 1;
        }
        
        /* output */
        si7021_interface_debug_print("si7021: temperature is %0.2fC, humidity is %0.2f%%.\n", temperature_s, humidity_s);
        
        /* read temperature */
        res = si7021_read_temperature(&gs_handle, &temperature_raw, &temperature_s);
        if (res != 0)
        {
            si7021_interface_debug_print("si7021: read temperature failed.\n");
            (void)si7021_deinit(&gs_handle);
            
            return 1;
        }
        
        /* output */
        si7021_interface_debug_print("si7021: only temperature is %0.2fC.\n", temperature_s);
    }
    
    /* output */
    si7021_interface_debug_print("si7021: set rh 8bit temp 12bit.\n");
    
    /* set rh 8bit temp 12bit */
    res = si7021_set_resolution(&gs_handle, SI7021_RESOLUTION_RH_8BIT_T_12_BIT);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: set resolution failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* loop */
    for (i = 0; i < times; i++)
    {
        uint16_t temperature_raw;
        float temperature_s;
        uint16_t humidity_raw;
        float humidity_s;
        
        /* delay 1000ms */
        si7021_interface_delay_ms(1000);
        
        res = si7021_read(&gs_handle, &temperature_raw, &temperature_s, &humidity_raw, &humidity_s);
        if (res != 0)
        {
            si7021_interface_debug_print("si7021: read temperature humidity failed.\n");
            (void)si7021_deinit(&gs_handle);
            
            return 1;
        }
        
        /* output */
        si7021_interface_debug_print("si7021: temperature is %0.2fC, humidity is %0.2f%%.\n", temperature_s, humidity_s);
        
        /* read temperature */
        res = si7021_read_temperature(&gs_handle, &temperature_raw, &temperature_s);
        if (res != 0)
        {
            si7021_interface_debug_print("si7021: read temperature failed.\n");
            (void)si7021_deinit(&gs_handle);
            
            return 1;
        }
        
        /* output */
        si7021_interface_debug_print("si7021: only temperature is %0.2fC.\n", temperature_s);
    }
    
    /* output */
    si7021_interface_debug_print("si7021: set rh 10bit temp 13bit.\n");
    
    /* set rh 10bit temp 13bit */
    res = si7021_set_resolution(&gs_handle, SI7021_RESOLUTION_RH_10BIT_T_13_BIT);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: set resolution failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* loop */
    for (i = 0; i < times; i++)
    {
        uint16_t temperature_raw;
        float temperature_s;
        uint16_t humidity_raw;
        float humidity_s;
        
        /* delay 1000ms */
        si7021_interface_delay_ms(1000);
        
        res = si7021_read(&gs_handle, &temperature_raw, &temperature_s, &humidity_raw, &humidity_s);
        if (res != 0)
        {
            si7021_interface_debug_print("si7021: read temperature humidity failed.\n");
            (void)si7021_deinit(&gs_handle);
            
            return 1;
        }
        
        /* output */
        si7021_interface_debug_print("si7021: temperature is %0.2fC, humidity is %0.2f%%.\n", temperature_s, humidity_s);
        
        /* read temperature */
        res = si7021_read_temperature(&gs_handle, &temperature_raw, &temperature_s);
        if (res != 0)
        {
            si7021_interface_debug_print("si7021: read temperature failed.\n");
            (void)si7021_deinit(&gs_handle);
            
            return 1;
        }
        
        /* output */
        si7021_interface_debug_print("si7021: only temperature is %0.2fC.\n", temperature_s);
    }
    
    /* output */
    si7021_interface_debug_print("si7021: set rh 11bit temp 11bit.\n");
    
    /* set rh 11bit temp 11bit */
    res = si7021_set_resolution(&gs_handle, SI7021_RESOLUTION_RH_11BIT_T_11_BIT);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: set resolution failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* loop */
    for (i = 0; i < times; i++)
    {
        uint16_t temperature_raw;
        float temperature_s;
        uint16_t humidity_raw;
        float humidity_s;
        
        /* delay 1000ms */
        si7021_interface_delay_ms(1000);
        
        res = si7021_read(&gs_handle, &temperature_raw, &temperature_s, &humidity_raw, &humidity_s);
        if (res != 0)
        {
            si7021_interface_debug_print("si7021: read temperature humidity failed.\n");
            (void)si7021_deinit(&gs_handle);
            
            return 1;
        }
        
        /* output */
        si7021_interface_debug_print("si7021: temperature is %0.2fC, humidity is %0.2f%%.\n", temperature_s, humidity_s);
        
        /* read temperature */
        res = si7021_read_temperature(&gs_handle, &temperature_raw, &temperature_s);
        if (res != 0)
        {
            si7021_interface_debug_print("si7021: read temperature failed.\n");
            (void)si7021_deinit(&gs_handle);
            
            return 1;
        }
        
        /* output */
        si7021_interface_debug_print("si7021: only temperature is %0.2fC.\n", temperature_s);
    }
    
#ifndef SI7021_DISABLE_NO_HOLD_MASTER_MODE_READ_TEST
    /* output */
    si7021_interface_debug_print("si7021: no hold master mode test.\n");
    
    /* set no hold master mode */
    res = si7021_set_mode(&gs_handle, SI7021_MODE_NO_HOLD_MASTER);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: set mode failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* output */
    si7021_interface_debug_print("si7021: set rh 12bit temp 14bit.\n");
    
    /* set rh 12bit temp 14bit */
    res = si7021_set_resolution(&gs_handle, SI7021_RESOLUTION_RH_12BIT_T_14_BIT);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: set resolution failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* loop */
    for (i = 0; i < times; i++)
    {
        uint16_t temperature_raw;
        float temperature_s;
        uint16_t humidity_raw;
        float humidity_s;
        
        /* delay 1000ms */
        si7021_interface_delay_ms(1000);
        
        res = si7021_read(&gs_handle, &temperature_raw, &temperature_s, &humidity_raw, &humidity_s);
        if (res != 0)
        {
            si7021_interface_debug_print("si7021: read temperature humidity failed.\n");
            (void)si7021_deinit(&gs_handle);
            
            return 1;
        }
        
        /* output */
        si7021_interface_debug_print("si7021: temperature is %0.2fC, humidity is %0.2f%%.\n", temperature_s, humidity_s);
        
        /* read temperature */
        res = si7021_read_temperature(&gs_handle, &temperature_raw, &temperature_s);
        if (res != 0)
        {
            si7021_interface_debug_print("si7021: read temperature failed.\n");
            (void)si7021_deinit(&gs_handle);
            
            return 1;
        }
        
        /* output */
        si7021_interface_debug_print("si7021: only temperature is %0.2fC.\n", temperature_s);
    }
    
    /* output */
    si7021_interface_debug_print("si7021: set rh 8bit temp 12bit.\n");
    
    /* set rh 8bit temp 12bit */
    res = si7021_set_resolution(&gs_handle, SI7021_RESOLUTION_RH_8BIT_T_12_BIT);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: set resolution failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* loop */
    for (i = 0; i < times; i++)
    {
        uint16_t temperature_raw;
        float temperature_s;
        uint16_t humidity_raw;
        float humidity_s;
        
        /* delay 1000ms */
        si7021_interface_delay_ms(1000);
        
        res = si7021_read(&gs_handle, &temperature_raw, &temperature_s, &humidity_raw, &humidity_s);
        if (res != 0)
        {
            si7021_interface_debug_print("si7021: read temperature humidity failed.\n");
            (void)si7021_deinit(&gs_handle);
            
            return 1;
        }
        
        /* output */
        si7021_interface_debug_print("si7021: temperature is %0.2fC, humidity is %0.2f%%.\n", temperature_s, humidity_s);
        
        /* read temperature */
        res = si7021_read_temperature(&gs_handle, &temperature_raw, &temperature_s);
        if (res != 0)
        {
            si7021_interface_debug_print("si7021: read temperature failed.\n");
            (void)si7021_deinit(&gs_handle);
            
            return 1;
        }
        
        /* output */
        si7021_interface_debug_print("si7021: only temperature is %0.2fC.\n", temperature_s);
    }
    
    /* output */
    si7021_interface_debug_print("si7021: set rh 10bit temp 13bit.\n");
    
    /* set rh 10bit temp 13bit */
    res = si7021_set_resolution(&gs_handle, SI7021_RESOLUTION_RH_10BIT_T_13_BIT);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: set resolution failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* loop */
    for (i = 0; i < times; i++)
    {
        uint16_t temperature_raw;
        float temperature_s;
        uint16_t humidity_raw;
        float humidity_s;
        
        /* delay 1000ms */
        si7021_interface_delay_ms(1000);
        
        res = si7021_read(&gs_handle, &temperature_raw, &temperature_s, &humidity_raw, &humidity_s);
        if (res != 0)
        {
            si7021_interface_debug_print("si7021: read temperature humidity failed.\n");
            (void)si7021_deinit(&gs_handle);
            
            return 1;
        }
        
        /* output */
        si7021_interface_debug_print("si7021: temperature is %0.2fC, humidity is %0.2f%%.\n", temperature_s, humidity_s);
        
        /* read temperature */
        res = si7021_read_temperature(&gs_handle, &temperature_raw, &temperature_s);
        if (res != 0)
        {
            si7021_interface_debug_print("si7021: read temperature failed.\n");
            (void)si7021_deinit(&gs_handle);
            
            return 1;
        }
        
        /* output */
        si7021_interface_debug_print("si7021: only temperature is %0.2fC.\n", temperature_s);
    }
    
    /* output */
    si7021_interface_debug_print("si7021: set rh 11bit temp 11bit.\n");
    
    /* set rh 11bit temp 11bit */
    res = si7021_set_resolution(&gs_handle, SI7021_RESOLUTION_RH_11BIT_T_11_BIT);
    if (res != 0)
    {
        si7021_interface_debug_print("si7021: set resolution failed.\n");
        (void)si7021_deinit(&gs_handle);
        
        return 1;
    }
    
    /* loop */
    for (i = 0; i < times; i++)
    {
        uint16_t temperature_raw;
        float temperature_s;
        uint16_t humidity_raw;
        float humidity_s;
        
        /* delay 1000ms */
        si7021_interface_delay_ms(1000);
        
        res = si7021_read(&gs_handle, &temperature_raw, &temperature_s, &humidity_raw, &humidity_s);
        if (res != 0)
        {
            si7021_interface_debug_print("si7021: read temperature humidity failed.\n");
            (void)si7021_deinit(&gs_handle);
            
            return 1;
        }
        
        /* output */
        si7021_interface_debug_print("si7021: temperature is %0.2fC, humidity is %0.2f%%.\n", temperature_s, humidity_s);
        
        /* read temperature */
        res = si7021_read_temperature(&gs_handle, &temperature_raw, &temperature_s);
        if (res != 0)
        {
            si7021_interface_debug_print("si7021: read temperature failed.\n");
            (void)si7021_deinit(&gs_handle);
            
            return 1;
        }
        
        /* output */
        si7021_interface_debug_print("si7021: only temperature is %0.2fC.\n", temperature_s);
    }
#endif
    
    /* finish basic read test and exit */
    si7021_interface_debug_print("si7021: finish read test.\n");
    (void)si7021_deinit(&gs_handle);
    
    return 0;
}
