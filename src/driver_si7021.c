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
 * @file      driver_si7021.c
 * @brief     driver si7021 source file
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

#include "driver_si7021.h"

/**
 * @brief chip information definition
 */
#define CHIP_NAME                 "Silicon Labs SI7021"        /**< chip name */
#define MANUFACTURER_NAME         "Silicon Labs"               /**< manufacturer name */
#define SUPPLY_VOLTAGE_MIN        1.9f                         /**< chip min supply voltage */
#define SUPPLY_VOLTAGE_MAX        3.6f                         /**< chip max supply voltage */
#define MAX_CURRENT               94.2f                        /**< chip max current */
#define TEMPERATURE_MIN           -40.0f                       /**< chip min operating temperature */
#define TEMPERATURE_MAX           85.0f                        /**< chip max operating temperature */
#define DRIVER_VERSION            1000                         /**< driver version */

/**
 * @brief chip address definition
 */
#define SI7021_ADDRESS             0x80        /**< iic device address */

/**
 * @brief chip command definition
 */
#define SI7021_COMMAND_MEASURE_RH_HOLD_MASTER           0xE5U          /**< measure relative humidity, hold master mode command */
#define SI7021_COMMAND_MEASURE_RH_NO_HOLD_MASTER        0xF5U          /**< measure relative humidity, no hold master mode command */
#define SI7021_COMMAND_MEASURE_T_HOLD_MASTER            0xE3U          /**< measure temperature, hold master mode command */
#define SI7021_COMMAND_MEASURE_T_NO_HOLD_MASTER         0xF3U          /**< measure temperature, no hold master mode command */
#define SI7021_COMMAND_READ_PREV                        0xE0U          /**< read temperature value from previous rh measurement command */
#define SI7021_COMMAND_RESET                            0xFEU          /**< reset command */
#define SI7021_COMMAND_WRITE_RH_T_USER_1                0xE6U          /**< write rh/t user register 1 command */
#define SI7021_COMMAND_READ_RH_T_USER_1                 0xE7U          /**< read rh/t user register 1 command */
#define SI7021_COMMAND_WRITE_HEATER_CONTROL             0x51U          /**< write heater control register command */
#define SI7021_COMMAND_READ_HEATER_CONTROL              0x11U          /**< read heater control register command */
#define SI7021_COMMAND_READ_ID_1ST                      0xFA0FU        /**< read electronic id 1st byte command */
#define SI7021_COMMAND_READ_ID_2ED                      0xFCC9U        /**< read electronic id 2nd byte command */
#define SI7021_COMMAND_READ_FW_VERSION                  0x84B8U        /**< read firmware revision command */

/**
 * @brief      read data with wait
 * @param[in]  *handle pointer to a si7021 handle structure
 * @param[in]  reg register address
 * @param[out] *buf pointer to a data buffer
 * @param[in]  len data buffer length
 * @param[in]  ms delay in ms
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 * @note       none
 */
static uint8_t a_si7021_iic_read_with_delay(si7021_handle_t *handle, uint8_t reg, uint8_t *buf, uint16_t len, uint16_t ms)
{
    if (handle->iic_read_with_delay(SI7021_ADDRESS, reg, buf, len, ms) != 0)        /* read the register */
    {
        return 1;                                                                   /* return error */
    }
    
    return 0;                                                                       /* success return 0 */
}

/**
 * @brief      read data
 * @param[in]  *handle pointer to a si7021 handle structure
 * @param[in]  reg register address
 * @param[out] *buf pointer to a data buffer
 * @param[in]  len data buffer length
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 * @note       none
 */
static uint8_t a_si7021_iic_read(si7021_handle_t *handle, uint8_t reg, uint8_t *buf, uint16_t len)
{
    if (handle->iic_read(SI7021_ADDRESS, reg, buf, len) != 0)        /* read the register */
    {
        return 1;                                                    /* return error */
    }
    
    return 0;                                                        /* success return 0 */
}

/**
 * @brief      read data address16
 * @param[in]  *handle pointer to a si7021 handle structure
 * @param[in]  reg register address
 * @param[out] *buf pointer to a data buffer
 * @param[in]  len data buffer length
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 * @note       none
 */
static uint8_t a_si7021_iic_read_address16(si7021_handle_t *handle, uint16_t reg, uint8_t *buf, uint16_t len)
{
    if (handle->iic_read_address16(SI7021_ADDRESS, reg, buf, len) != 0)        /* read the register */
    {
        return 1;                                                              /* return error */
    }
    
    return 0;                                                                  /* success return 0 */
}

/**
 * @brief     write data
 * @param[in] *handle pointer to a si7021 handle structure
 * @param[in] reg register address
 * @param[in] *buf pointer to a data buffer
 * @param[in] len data buffer length
 * @return    status code
 *            - 0 success
 *            - 1 write failed
 * @note      none
 */
static uint8_t a_si7021_iic_write(si7021_handle_t *handle, uint8_t reg, uint8_t *buf, uint16_t len)
{
    if (handle->iic_write(SI7021_ADDRESS, reg, buf, len) != 0)        /* write the register */
    {
        return 1;                                                     /* return error */
    }
    
    return 0;                                                         /* success return 0 */
}

/**
 * @brief     calculate the crc
 * @param[in] *data pointer to a data buffer
 * @param[in] len data length
 * @return    crc
 * @note      none
 */
static uint8_t a_si7021_crc(uint8_t *data, uint16_t len)
{
    const uint8_t POLYNOMIAL = 0x31;
    uint8_t crc = 0x00;
    uint16_t i, j;
  
    for (j = len; j != 0; --j)                                              /* length-- */
    {
        crc ^= *data++;                                                     /* xor */
        for (i = 8; i != 0; --i)                                            /* 8 times */
        {
            crc = (crc & 0x80) ? (crc << 1) ^ POLYNOMIAL : (crc << 1);      /* calculate crc */
        }
    }
  
    return crc;                                                             /* return crc */
}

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
uint8_t si7021_set_heater_current(si7021_handle_t *handle, uint8_t current)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                     /* check handle */
    {
        return 2;                                                                           /* return error */
    }
    if (handle->inited != 1)                                                                /* check handle initialization */
    {
        return 3;                                                                           /* return error */
    }
    if (current > 0x0F)                                                                     /* check current */
    {
        handle->debug_print("si7021: current > 0x0F.\n");                                   /* current > 0x0F */
        
        return 4;                                                                           /* return error */
    }
    
    res = a_si7021_iic_read(handle, SI7021_COMMAND_READ_HEATER_CONTROL, &prev, 1);          /* read config */
    if (res != 0)                                                                           /* check the result */
    {
        handle->debug_print("si7021: read config failed.\n");                               /* read config failed */
        
        return 1;                                                                           /* return error */
    }
    prev &= ~(0xF << 0);                                                                    /* clear settings */
    prev |= current << 0;                                                                   /* set current */
    res = a_si7021_iic_write(handle, SI7021_COMMAND_WRITE_HEATER_CONTROL, &prev, 1);        /* write config */
    if (res != 0)                                                                           /* check the result */
    {
        handle->debug_print("si7021: write config failed.\n");                              /* write config failed */
        
        return 1;                                                                           /* return error */
    }
    
    return 0;                                                                               /* success return 0 */
}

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
uint8_t si7021_get_heater_current(si7021_handle_t *handle, uint8_t *current)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                   /* check handle */
    {
        return 2;                                                                         /* return error */
    }
    if (handle->inited != 1)                                                              /* check handle initialization */
    {
        return 3;                                                                         /* return error */
    }
    
    res = a_si7021_iic_read(handle, SI7021_COMMAND_READ_HEATER_CONTROL, &prev, 1);        /* read config */
    if (res != 0)                                                                         /* check the result */
    {
        handle->debug_print("si7021: read config failed.\n");                             /* read config failed */
        
        return 1;                                                                         /* return error */
    }
    *current = prev & 0xF;                                                                /* set current */
    
    return 0;                                                                             /* success return 0 */
}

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
uint8_t si7021_set_resolution(si7021_handle_t *handle, si7021_resolution_t resolution)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                  /* check handle */
    {
        return 2;                                                                        /* return error */
    }
    if (handle->inited != 1)                                                             /* check handle initialization */
    {
        return 3;                                                                        /* return error */
    }
    
    res = a_si7021_iic_read(handle, SI7021_COMMAND_READ_RH_T_USER_1, &prev, 1);          /* read config */
    if (res != 0)                                                                        /* check the result */
    {
        handle->debug_print("si7021: read config failed.\n");                            /* read config failed */
        
        return 1;                                                                        /* return error */
    }
    prev &= ~(1 << 0);                                                                   /* clear settings */
    prev &= ~(1 << 7);                                                                   /* clear settings */
    prev |= ((resolution >> 0) & 0x01) << 0;                                             /* set resolution */
    prev |= ((resolution >> 1) & 0x01) << 7;                                             /* set resolution */
    res = a_si7021_iic_write(handle, SI7021_COMMAND_WRITE_RH_T_USER_1, &prev, 1);        /* write config */
    if (res != 0)                                                                        /* check the result */
    {
        handle->debug_print("si7021: write config failed.\n");                           /* write config failed */
        
        return 1;                                                                        /* return error */
    }
    
    return 0;                                                                            /* success return 0 */
}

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
uint8_t si7021_get_resolution(si7021_handle_t *handle, si7021_resolution_t *resolution)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                  /* check handle */
    {
        return 2;                                                                        /* return error */
    }
    if (handle->inited != 1)                                                             /* check handle initialization */
    {
        return 3;                                                                        /* return error */
    }
    
    res = a_si7021_iic_read(handle, SI7021_COMMAND_READ_RH_T_USER_1, &prev, 1);          /* read config */
    if (res != 0)                                                                        /* check the result */
    {
        handle->debug_print("si7021: read config failed.\n");                            /* read config failed */
        
        return 1;                                                                        /* return error */
    }
    *resolution = (si7021_resolution_t)((((prev >> 7) & 0x01) << 1) | 
                                        (((prev >> 0) & 0x01) << 0));                    /* set resolution */
    
    return 0;                                                                            /* success return 0 */
}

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
uint8_t si7021_set_heater(si7021_handle_t *handle, si7021_bool_t enable)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                  /* check handle */
    {
        return 2;                                                                        /* return error */
    }
    if (handle->inited != 1)                                                             /* check handle initialization */
    {
        return 3;                                                                        /* return error */
    }
    
    res = a_si7021_iic_read(handle, SI7021_COMMAND_READ_RH_T_USER_1, &prev, 1);          /* read config */
    if (res != 0)                                                                        /* check the result */
    {
        handle->debug_print("si7021: read config failed.\n");                            /* read config failed */
        
        return 1;                                                                        /* return error */
    }
    prev &= ~(1 << 2);                                                                   /* clear settings */
    prev |= enable << 2;                                                                 /* set bool */
    res = a_si7021_iic_write(handle, SI7021_COMMAND_WRITE_RH_T_USER_1, &prev, 1);        /* write config */
    if (res != 0)                                                                        /* check the result */
    {
        handle->debug_print("si7021: write config failed.\n");                           /* write config failed */
        
        return 1;                                                                        /* return error */
    }
    
    return 0;                                                                            /* success return 0 */
}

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
uint8_t si7021_get_heater(si7021_handle_t *handle, si7021_bool_t *enable)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                /* check handle */
    {
        return 2;                                                                      /* return error */
    }
    if (handle->inited != 1)                                                           /* check handle initialization */
    {
        return 3;                                                                      /* return error */
    }
    
    res = a_si7021_iic_read(handle, SI7021_COMMAND_READ_RH_T_USER_1, &prev, 1);        /* read config */
    if (res != 0)                                                                      /* check the result */
    {
        handle->debug_print("si7021: read config failed.\n");                          /* read config failed */
        
        return 1;                                                                      /* return error */
    }
    *enable = (si7021_bool_t)((prev >> 2) & 0x01);                                     /* set bool */
    
    return 0;                                                                          /* success return 0 */
}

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
uint8_t si7021_get_vdd_status(si7021_handle_t *handle, si7021_vdd_status_t *status)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                /* check handle */
    {
        return 2;                                                                      /* return error */
    }
    if (handle->inited != 1)                                                           /* check handle initialization */
    {
        return 3;                                                                      /* return error */
    }
    
    res = a_si7021_iic_read(handle, SI7021_COMMAND_READ_RH_T_USER_1, &prev, 1);        /* read config */
    if (res != 0)                                                                      /* check the result */
    {
        handle->debug_print("si7021: read config failed.\n");                          /* read config failed */
        
        return 1;                                                                      /* return error */
    }
    *status = (si7021_vdd_status_t)((prev >> 6) & 0x01);                               /* set bool */
    
    return 0;                                                                          /* success return 0 */
}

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
uint8_t si7021_get_firmware_revision(si7021_handle_t *handle, si7021_version_t *version)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                         /* check handle */
    {
        return 2;                                                                               /* return error */
    }
    if (handle->inited != 1)                                                                    /* check handle initialization */
    {
        return 3;                                                                               /* return error */
    }
    
    res = a_si7021_iic_read_address16(handle, SI7021_COMMAND_READ_FW_VERSION, &prev, 1);        /* read config */
    if (res != 0)                                                                               /* check the result */
    {
        handle->debug_print("si7021: read config failed.\n");                                   /* read config failed */
        
        return 1;                                                                               /* return error */
    }
    if (prev == 0xFFU)                                                                          /* 0xFF */
    {
        *version = SI7021_VERSION_1;                                                            /* set version1 */
    }
    else if (prev == 0x20)                                                                      /* 0x20 */
    {
        *version = SI7021_VERSION_2;                                                            /* set version2 */
    }
    else
    {
        handle->debug_print("si7021: version is invalid.\n");                                   /* version is invalid  */
        
        return 4;                                                                               /* return error */
    }
    
    return 0;                                                                                   /* success return 0 */
}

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
uint8_t si7021_get_serial_number(si7021_handle_t *handle, uint8_t number[8])
{
    uint8_t res;
    uint8_t buf[8];
    
    if (handle == NULL)                                                                   /* check handle */
    {
        return 2;                                                                         /* return error */
    }
    if (handle->inited != 1)                                                              /* check handle initialization */
    {
        return 3;                                                                         /* return error */
    }
    
    res = a_si7021_iic_read_address16(handle, SI7021_COMMAND_READ_ID_1ST, buf, 8);        /* read config */
    if (res != 0)                                                                         /* check the result */
    {
        handle->debug_print("si7021: read config failed.\n");                             /* read config failed */
        
        return 1;                                                                         /* return error */
    }
    number[0] = buf[0];                                                                   /* set number 0 */
    number[1] = buf[2];                                                                   /* set number 1 */
    number[2] = buf[4];                                                                   /* set number 2 */
    number[3] = buf[6];                                                                   /* set number 3 */
    res = a_si7021_iic_read_address16(handle, SI7021_COMMAND_READ_ID_2ED, buf, 6);        /* read config */
    if (res != 0)                                                                         /* check the result */
    {
        handle->debug_print("si7021: read config failed.\n");                             /* read config failed */
        
        return 1;                                                                         /* return error */
    }
    number[4] = buf[0];                                                                   /* set number 4 */
    number[5] = buf[1];                                                                   /* set number 5 */
    number[6] = buf[3];                                                                   /* set number 6 */
    number[7] = buf[4];                                                                   /* set number 7 */
    
    return 0;                                                                             /* success return 0 */
}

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
uint8_t si7021_soft_reset(si7021_handle_t *handle)
{
    uint8_t res;
    
    if (handle == NULL)                                                     /* check handle */
    {
        return 2;                                                           /* return error */
    }
    if (handle->inited != 1)                                                /* check handle initialization */
    {
        return 3;                                                           /* return error */
    }

    res = a_si7021_iic_write(handle, SI7021_COMMAND_RESET, NULL, 0);        /* write config */
    if (res != 0)                                                           /* check the result */
    {
        handle->debug_print("si7021: write config failed.\n");              /* write config failed */
        
        return 1;                                                           /* return error */
    }
    handle->delay_ms(16);                                                   /* delay 16ms */
    
    return 0;                                                               /* success return 0 */
}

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
uint8_t si7021_set_mode(si7021_handle_t *handle, si7021_mode_t mode)
{
    if (handle == NULL)                  /* check handle */
    {
        return 2;                        /* return error */
    }
    if (handle->inited != 1)             /* check handle initialization */
    {
        return 3;                        /* return error */
    }

    handle->mode = (uint8_t)mode;        /* set mode */
    
    return 0;                            /* success return 0 */
}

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
uint8_t si7021_get_mode(si7021_handle_t *handle, si7021_mode_t *mode)
{
    if (handle == NULL)                           /* check handle */
    {
        return 2;                                 /* return error */
    }
    if (handle->inited != 1)                      /* check handle initialization */
    {
        return 3;                                 /* return error */
    }

    *mode = (si7021_mode_t)(handle->mode);        /* set mode */
    
    return 0;                                     /* success return 0 */
}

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
uint8_t si7021_init(si7021_handle_t *handle)
{
    uint8_t res;
    uint8_t buf[6];
    
    if (handle == NULL)                                                                   /* check handle */
    {
        return 2;                                                                         /* return error */
    }
    if (handle->debug_print == NULL)                                                      /* check debug_print */
    {
        return 3;                                                                         /* return error */
    }
    if (handle->iic_init == NULL)                                                         /* check iic_init */
    {
        handle->debug_print("si7021: iic_init is null.\n");                               /* iic_init is null */
        
        return 3;                                                                         /* return error */
    }
    if (handle->iic_deinit == NULL)                                                       /* check iic_deinit */
    {
        handle->debug_print("si7021: iic_deinit is null.\n");                             /* iic_deinit is null */
        
        return 3;                                                                         /* return error */
    }
    if (handle->iic_read == NULL)                                                         /* check iic_read */
    {
        handle->debug_print("si7021: iic_read is null.\n");                               /* iic_read is null */
        
        return 3;                                                                         /* return error */
    }
    if (handle->iic_read_address16 == NULL)                                               /* check iic_read_address16 */
    {
        handle->debug_print("si7021: iic_read_address16 is null.\n");                     /* iic_read_address16 is null */
        
        return 3;                                                                         /* return error */
    }
    if (handle->iic_read_with_delay == NULL)                                              /* check iic_read_with_delay */
    {
        handle->debug_print("si7021: iic_read_with_delay is null.\n");                    /* iic_read_with_delay is null */
        
        return 3;                                                                         /* return error */
    }
    if (handle->iic_write == NULL)                                                        /* check iic_write */
    {
        handle->debug_print("si7021: iic_write is null.\n");                              /* iic_write is null */
        
        return 3;                                                                         /* return error */
    }
    if (handle->delay_ms == NULL)                                                         /* check delay_ms */
    {
        handle->debug_print("si7021: delay_ms is null.\n");                               /* delay_ms is null */
        
        return 3;                                                                         /* return error */
    }
    
    if (handle->iic_init() != 0)                                                          /* iic init */
    {
        handle->debug_print("si7021: iic init failed.\n");                                /* iic init failed */
        
        return 1;                                                                         /* return error */
    }

    res = a_si7021_iic_read_address16(handle, SI7021_COMMAND_READ_ID_2ED, buf, 6);        /* read config */
    if (res != 0)                                                                         /* check the result */
    {
        handle->debug_print("si7021: read config failed.\n");                             /* read config failed */
        (void)handle->iic_deinit();                                                       /* iic deinit */
        
        return 4;                                                                         /* return error */
    }
    if (buf[0] != 0x15)                                                                   /* check id */
    {
        handle->debug_print("si7021: id is invalid.\n");                                  /* id is invalid */
        (void)handle->iic_deinit();                                                       /* iic deinit */
        
        return 5;                                                                         /* return error */
    }
    
    res = a_si7021_iic_write(handle, SI7021_COMMAND_RESET, NULL, 0);                      /* write config */
    if (res != 0)                                                                         /* check the result */
    {
        handle->debug_print("si7021: write config failed.\n");                            /* write config failed */
        (void)handle->iic_deinit();                                                       /* iic deinit */
        
        return 6;                                                                         /* return error */
    }
    handle->delay_ms(16);                                                                 /* delay 16ms */
    handle->inited = 1;                                                                   /* flag finish initialization */
    
    return 0;                                                                             /* success return 0 */
}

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
uint8_t si7021_deinit(si7021_handle_t *handle)
{
    uint8_t res;
    
    if (handle == NULL)                                                     /* check handle */
    {
        return 2;                                                           /* return error */
    }
    if (handle->inited != 1)                                                /* check handle initialization */
    {
        return 3;                                                           /* return error */
    }
    
    res = a_si7021_iic_write(handle, SI7021_COMMAND_RESET, NULL, 0);        /* write config */
    if (res != 0)                                                           /* check the result */
    {
        handle->debug_print("si7021: write config failed.\n");              /* write config failed */
        
        return 4;                                                           /* return error */
    }
    handle->delay_ms(16);                                                   /* delay 16ms */
    
    if (handle->iic_deinit() != 0)                                          /* iic deinit */
    {
        handle->debug_print("si7021: iic deinit failed.\n");                /* iic deinit failed */
        
        return 1;                                                           /* return error */
    }
    handle->inited = 0;                                                     /* set closed flag */
    
    return 0;                                                               /* success return 0 */
}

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
                    uint16_t *humidity_raw, float *humidity_percentage)
{
    uint8_t res;
    uint8_t prev;
    uint8_t resolution;
    uint8_t buf[3];
    
    if (handle == NULL)                                                                        /* check handle */
    {
        return 2;                                                                              /* return error */
    }
    if (handle->inited != 1)                                                                   /* check handle initialization */
    {
        return 3;                                                                              /* return error */
    }
    
    if (handle->mode != 0)                                                                     /* no hold master mode */
    {
        uint16_t ms;
        
        res = a_si7021_iic_read(handle, SI7021_COMMAND_READ_RH_T_USER_1, &prev, 1);            /* read config */
        if (res != 0)                                                                          /* check the result */
        {
            handle->debug_print("si7021: read config failed.\n");                              /* read config failed */
            
            return 1;                                                                          /* return error */
        }
        resolution = (si7021_resolution_t)((((prev >> 7) & 0x01) << 1) | 
                                           (((prev >> 0) & 0x01) << 0));                       /* set resolution */
        
        if (resolution == 0)                                                                   /* rh 12bit temp 14bit */
        {
            ms = 13 + 11;                                                                      /* set delay time */
        }
        else if (resolution == 1)                                                              /* rh 8bit temp 12bit */
        {
            ms = 4 + 4;                                                                        /* set delay time */
        }
        else if (resolution == 2)                                                              /* rh 10bit temp 13bit */
        {
            ms = 5 + 7;                                                                        /* set delay time */
        }
        else                                                                                   /* rh 11bit temp 11bit */
        {
            ms = 8 + 3;                                                                        /* set delay time */
        }
        
        res = a_si7021_iic_read_with_delay(handle,
                                           SI7021_COMMAND_MEASURE_RH_NO_HOLD_MASTER,
                                           buf, 3, ms);                                        /* read data */
        if (res != 0)                                                                          /* check the result */
        {
            handle->debug_print("si7021: read humidity failed.\n");                            /* read humidity failed */
            
            return 1;                                                                          /* return error */
        }
        
        if (a_si7021_crc(&buf[0], 2) != buf[2])                                                /* check crc */
        {
            handle->debug_print("si7021: crc check error.\n");                                 /* crc check error */
            (void)handle->iic_deinit();                                                        /* iic deinit */
            
            return 4;                                                                          /* return error */
        }
    }
    else                                                                                       /* hold master mode */
    {
        uint16_t ms;
        
        res = a_si7021_iic_read(handle, SI7021_COMMAND_READ_RH_T_USER_1, &prev, 1);            /* read config */
        if (res != 0)                                                                          /* check the result */
        {
            handle->debug_print("si7021: read config failed.\n");                              /* read config failed */
            
            return 1;                                                                          /* return error */
        }
        resolution = (si7021_resolution_t)((((prev >> 7) & 0x01) << 1) | 
                                           (((prev >> 0) & 0x01) << 0));                       /* set resolution */
        
        if (resolution == 0)                                                                   /* rh 12bit temp 14bit */
        {
            ms = 13 + 11;                                                                      /* set delay time */
        }
        else if (resolution == 1)                                                              /* rh 8bit temp 12bit */
        {
            ms = 4 + 4;                                                                        /* set delay time */
        }
        else if (resolution == 2)                                                              /* rh 10bit temp 13bit */
        {
            ms = 5 + 7;                                                                        /* set delay time */
        }
        else                                                                                   /* rh 11bit temp 11bit */
        {
            ms = 8 + 3;                                                                        /* set delay time */
        }
        
        res = a_si7021_iic_read_with_delay(handle, SI7021_COMMAND_MEASURE_RH_HOLD_MASTER, 
                                           buf, 3, ms);                                        /* read data */
        if (res != 0)                                                                          /* check the result */
        {
            handle->debug_print("si7021: read humidity failed.\n");                            /* read humidity failed */
            
            return 1;                                                                          /* return error */
        }
        if (a_si7021_crc(&buf[0], 2) != buf[2])                                                /* check crc */
        {
            handle->debug_print("si7021: crc check error.\n");                                 /* crc check error */
            (void)handle->iic_deinit();                                                        /* iic deinit */
            
            return 4;                                                                          /* return error */
        }
    }
    *humidity_raw = (uint16_t)(((uint16_t)buf[0]) << 8) | buf[1];                              /* set humidity raw */
    *humidity_percentage = (float)(*humidity_raw ) / 65536.0f * 125.0f - 6.0f;                 /* set converted humidity */
    res = a_si7021_iic_read(handle, SI7021_COMMAND_READ_PREV, buf, 2);                         /* read data */
    if (res != 0)                                                                              /* check the result */
    {
        handle->debug_print("si7021: read temperature failed.\n");                             /* read temperature failed */
        
        return 1;                                                                              /* return error */
    }
    *temperature_raw = (uint16_t)(((uint16_t)buf[0]) << 8) | buf[1];                           /* set temperature raw */
    *temperature_deg = (float)(*temperature_raw ) / 65536.0f * 175.72f - 46.85f;               /* set converted temperature */
    
    return 0;                                                                                  /* success return 0 */
}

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
uint8_t si7021_read_temperature(si7021_handle_t *handle, uint16_t *temperature_raw, float *temperature_deg)
{
    uint8_t res;
    uint8_t prev;
    uint8_t resolution;
    uint8_t buf[3];
    
    if (handle == NULL)                                                                        /* check handle */
    {
        return 2;                                                                              /* return error */
    }
    if (handle->inited != 1)                                                                   /* check handle initialization */
    {
        return 3;                                                                              /* return error */
    }
    
    if (handle->mode != 0)                                                                     /* no hold master mode */
    {
        uint16_t ms;
        
        res = a_si7021_iic_read(handle, SI7021_COMMAND_READ_RH_T_USER_1, &prev, 1);            /* read config */
        if (res != 0)                                                                          /* check the result */
        {
            handle->debug_print("si7021: read config failed.\n");                              /* read config failed */
            
            return 1;                                                                          /* return error */
        }
        resolution = (si7021_resolution_t)((((prev >> 7) & 0x01) << 1) | 
                                           (((prev >> 0) & 0x01) << 0));                       /* set resolution */
        
        if (resolution == 0)                                                                   /* rh 12bit temp 14bit */
        {
            ms = 11;                                                                           /* set delay time */
        }
        else if (resolution == 1)                                                              /* rh 8bit temp 12bit */
        {
            ms = 4;                                                                            /* set delay time */
        }
        else if (resolution == 2)                                                              /* rh 10bit temp 13bit */
        {
            ms = 7;                                                                            /* set delay time */
        }
        else                                                                                   /* rh 11bit temp 11bit */
        {
            ms = 3;                                                                            /* set delay time */
        }
        
        res = a_si7021_iic_read_with_delay(handle,
                                           SI7021_COMMAND_MEASURE_T_NO_HOLD_MASTER,
                                           buf, 3, ms);                                        /* read data */
        if (res != 0)                                                                          /* check the result */
        {
            handle->debug_print("si7021: read humidity failed.\n");                            /* read humidity failed */
            
            return 1;                                                                          /* return error */
        }
        
        if (a_si7021_crc(&buf[0], 2) != buf[2])                                                /* check crc */
        {
            handle->debug_print("si7021: crc check error.\n");                                 /* crc check error */
            (void)handle->iic_deinit();                                                        /* iic deinit */
            
            return 4;                                                                          /* return error */
        }
    }
    else                                                                                       /* hold master mode */
    {
        uint16_t ms;
        
        res = a_si7021_iic_read(handle, SI7021_COMMAND_READ_RH_T_USER_1, &prev, 1);            /* read config */
        if (res != 0)                                                                          /* check the result */
        {
            handle->debug_print("si7021: read config failed.\n");                              /* read config failed */
            
            return 1;                                                                          /* return error */
        }
        resolution = (si7021_resolution_t)((((prev >> 7) & 0x01) << 1) | 
                                           (((prev >> 0) & 0x01) << 0));                       /* set resolution */
        
        if (resolution == 0)                                                                   /* rh 12bit temp 14bit */
        {
            ms = 11;                                                                           /* set delay time */
        }
        else if (resolution == 1)                                                              /* rh 8bit temp 12bit */
        {
            ms = 4;                                                                            /* set delay time */
        }
        else if (resolution == 2)                                                              /* rh 10bit temp 13bit */
        {
            ms = 7;                                                                            /* set delay time */
        }
        else                                                                                   /* rh 11bit temp 11bit */
        {
            ms = 3;                                                                            /* set delay time */
        }
        
        res = a_si7021_iic_read_with_delay(handle,
                                           SI7021_COMMAND_MEASURE_T_HOLD_MASTER,
                                           buf, 3, ms);                                        /* read data */
        if (res != 0)                                                                          /* check the result */
        {
            handle->debug_print("si7021: read humidity failed.\n");                            /* read humidity failed */
            
            return 1;                                                                          /* return error */
        }
        
        if (a_si7021_crc(&buf[0], 2) != buf[2])                                                /* check crc */
        {
            handle->debug_print("si7021: crc check error.\n");                                 /* crc check error */
            (void)handle->iic_deinit();                                                        /* iic deinit */
            
            return 4;                                                                          /* return error */
        }
    }
    *temperature_raw = (uint16_t)(((uint16_t)buf[0]) << 8) | buf[1];                           /* set temperature raw */
    *temperature_deg = (float)(*temperature_raw ) / 65536.0f * 175.72f - 46.85f;               /* set converted temperature */
    
    return 0;                                                                                  /* success return 0 */
}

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
uint8_t si7021_heater_current_convert_to_register(si7021_handle_t *handle, float ma, uint8_t *reg)
{
    if (handle == NULL)                          /* check handle */
    {
        return 2;                                /* return error */
    }
    if (handle->inited != 1)                     /* check handle initialization */
    {
        return 3;                                /* return error */
    }
    
    *reg = (uint8_t)((ma - 3.09f) / 6.09f);      /* convert real data to register data */
    
    return 0;                                    /* success return 0 */
}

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
uint8_t si7021_heater_current_convert_to_data(si7021_handle_t *handle, uint8_t reg, float *ma)
{
    if (handle == NULL)                        /* check handle */
    {
        return 2;                              /* return error */
    }
    if (handle->inited != 1)                   /* check handle initialization */
    {
        return 3;                              /* return error */
    }
    
    *ma = (float)(reg) * 6.09f + 3.09f;        /* convert raw data to real data */
    
    return 0;                                  /* success return 0 */
}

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
uint8_t si7021_set_reg(si7021_handle_t *handle, uint8_t reg, uint8_t *buf, uint16_t len)
{
    if (handle == NULL)                                        /* check handle */
    {
        return 2;                                              /* return error */
    }
    if (handle->inited != 1)                                   /* check handle initialization */
    {
        return 3;                                              /* return error */
    } 
    
    if (a_si7021_iic_write(handle, reg, buf, len) != 0)        /* write data */
    {
        return 1;                                              /* return error */
    }
    
    return 0;                                                  /* success return 0 */
}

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
uint8_t si7021_get_reg(si7021_handle_t *handle, uint8_t reg, uint8_t *buf, uint16_t len)
{
    if (handle == NULL)                                       /* check handle */
    {
        return 2;                                             /* return error */
    }
    if (handle->inited != 1)                                  /* check handle initialization */
    {
        return 3;                                             /* return error */
    } 
    
    if (a_si7021_iic_read(handle, reg, buf, len) != 0)        /* read data */
    {
        return 1;                                             /* return error */
    }
    
    return 0;                                                 /* success return 0 */
}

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
uint8_t si7021_get_reg16(si7021_handle_t *handle, uint16_t reg, uint8_t *buf, uint16_t len)
{
    if (handle == NULL)                                                 /* check handle */
    {
        return 2;                                                       /* return error */
    }
    if (handle->inited != 1)                                            /* check handle initialization */
    {
        return 3;                                                       /* return error */
    } 
    
    if (a_si7021_iic_read_address16(handle, reg, buf, len) != 0)        /* read data */
    {
        return 1;                                                       /* return error */
    }
    
    return 0;                                                           /* success return 0 */
}

/**
 * @brief      get chip's information
 * @param[out] *info pointer to an si7021 info structure
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 * @note       none
 */
uint8_t si7021_info(si7021_info_t *info)
{
    if (info == NULL)                                               /* check handle */
    {
        return 2;                                                   /* return error */
    }
    
    memset(info, 0, sizeof(si7021_info_t));                        /* initialize si7021 info structure */
    strncpy(info->chip_name, CHIP_NAME, 32);                        /* copy chip name */
    strncpy(info->manufacturer_name, MANUFACTURER_NAME, 32);        /* copy manufacturer name */
    strncpy(info->interface, "IIC", 8);                             /* copy interface name */
    info->supply_voltage_min_v = SUPPLY_VOLTAGE_MIN;                /* set minimal supply voltage */
    info->supply_voltage_max_v = SUPPLY_VOLTAGE_MAX;                /* set maximum supply voltage */
    info->max_current_ma = MAX_CURRENT;                             /* set maximum current */
    info->temperature_max = TEMPERATURE_MAX;                        /* set minimal temperature */
    info->temperature_min = TEMPERATURE_MIN;                        /* set maximum temperature */
    info->driver_version = DRIVER_VERSION;                          /* set driver version */
    
    return 0;                                                       /* success return 0 */
}
