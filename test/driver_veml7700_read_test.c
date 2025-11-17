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
 * @file      driver_veml7700_read_test.c
 * @brief     driver veml7700 read test source file
 * @version   1.0.0
 * @author    Shifeng Li
 * @date      2025-11-30
 *
 * <h3>history</h3>
 * <table>
 * <tr><th>Date        <th>Version  <th>Author      <th>Description
 * <tr><td>2025/11/30  <td>1.0      <td>Shifeng Li  <td>first upload
 * </table>
 */

#include "driver_veml7700_read_test.h"

static veml7700_handle_t gs_handle;        /**< veml7700 handle */

/**
 * @brief     read test
 * @param[in] times test times
 * @return    status code
 *            - 0 success
 *            - 1 test failed
 * @note      none
 */
uint8_t veml7700_read_test(uint32_t times)
{
    uint8_t res;
    uint16_t raw;
    uint16_t raw2;
    uint32_t i;
    double lux;
    veml7700_info_t info;
    veml7700_als_gain_t gain;
    veml7700_als_integration_time_t t;
    
    /* link interface function */
    DRIVER_VEML7700_LINK_INIT(&gs_handle, veml7700_handle_t); 
    DRIVER_VEML7700_LINK_IIC_INIT(&gs_handle, veml7700_interface_iic_init);
    DRIVER_VEML7700_LINK_IIC_DEINIT(&gs_handle, veml7700_interface_iic_deinit);
    DRIVER_VEML7700_LINK_IIC_READ(&gs_handle, veml7700_interface_iic_read);
    DRIVER_VEML7700_LINK_IIC_WRITE(&gs_handle, veml7700_interface_iic_write);
    DRIVER_VEML7700_LINK_DELAY_MS(&gs_handle, veml7700_interface_delay_ms);
    DRIVER_VEML7700_LINK_DEBUG_PRINT(&gs_handle, veml7700_interface_debug_print);
    
    /* get information */
    res = veml7700_info(&info);
    if (res != 0)
    {
        veml7700_interface_debug_print("veml7700: get info failed.\n");
       
        return 1;
    }
    else
    {
        /* print chip info */
        veml7700_interface_debug_print("veml7700: chip is %s.\n", info.chip_name);
        veml7700_interface_debug_print("veml7700: manufacturer is %s.\n", info.manufacturer_name);
        veml7700_interface_debug_print("veml7700: interface is %s.\n", info.interface);
        veml7700_interface_debug_print("veml7700: driver version is %d.%d.\n", info.driver_version / 1000, (info.driver_version % 1000) / 100);
        veml7700_interface_debug_print("veml7700: min supply voltage is %0.1fV.\n", info.supply_voltage_min_v);
        veml7700_interface_debug_print("veml7700: max supply voltage is %0.1fV.\n", info.supply_voltage_max_v);
        veml7700_interface_debug_print("veml7700: max current is %0.2fmA.\n", info.max_current_ma);
        veml7700_interface_debug_print("veml7700: max temperature is %0.1fC.\n", info.temperature_max);
        veml7700_interface_debug_print("veml7700: min temperature is %0.1fC.\n", info.temperature_min);
    }
    
    /* start read test */
    veml7700_interface_debug_print("veml7700: start read test.\n");
    
    /* init */
    res = veml7700_init(&gs_handle);
    if (res != 0)
    {
        veml7700_interface_debug_print("veml7700: init failed.\n");
       
        return 1;
    }
    
    /* set als gain1 */
    res = veml7700_set_als_gain(&gs_handle, VEML7700_ALS_GAIN_1);
    if (res != 0)
    {
        veml7700_interface_debug_print("veml7700: set als gain failed.\n");
        (void)veml7700_deinit(&gs_handle);
        
        return 1;
    }
    
    /* set als integration time 400ms */
    res = veml7700_set_als_integration_time(&gs_handle, VEML7700_ALS_INTEGRATION_TIME_400MS);
    if (res != 0)
    {
        veml7700_interface_debug_print("veml7700: set als integration time failed.\n");
        (void)veml7700_deinit(&gs_handle);
        
        return 1;
    }
    
    /* set als persistence 1 */
    res = veml7700_set_als_persistence(&gs_handle, VEML7700_ALS_PERSISTENCE_1);
    if (res != 0)
    {
        veml7700_interface_debug_print("veml7700: set als persistence failed.\n");
        (void)veml7700_deinit(&gs_handle);
        
        return 1;
    }
    
    /* set power saving mode1 */
    res = veml7700_set_power_saving_mode(&gs_handle, VEML7700_POWER_SAVING_MODE1);
    if (res != 0)
    {
        veml7700_interface_debug_print("veml7700: set power saving mode failed.\n");
        (void)veml7700_deinit(&gs_handle);
        
        return 1;
    }
    
    /* disable power saving */
    res = veml7700_set_power_saving(&gs_handle, VEML7700_BOOL_DISABLE);
    if (res != 0)
    {
        veml7700_interface_debug_print("veml7700: set power saving failed.\n");
        (void)veml7700_deinit(&gs_handle);
        
        return 1;
    }
    
    /* disable als interrupt */
    res = veml7700_set_als_interrupt(&gs_handle, VEML7700_BOOL_DISABLE);
    if (res != 0)
    {
        veml7700_interface_debug_print("veml7700: set als interrupt failed.\n");
        (void)veml7700_deinit(&gs_handle);
        
        return 1;
    }
    
    /* power on */
    res = veml7700_set_als_mode(&gs_handle, VEML7700_ALS_MODE_POWER_ON);
    if (res != 0)
    {
        veml7700_interface_debug_print("veml7700: set als mode failed.\n");
        (void)veml7700_deinit(&gs_handle);
        
        return 1;
    }
    
    /* disable auto range */
    res = veml7700_set_auto_range(&gs_handle, VEML7700_BOOL_DISABLE);
    if (res != 0)
    {
        veml7700_interface_debug_print("veml7700: set auto range failed.\n");
        (void)veml7700_deinit(&gs_handle);
        
        return 1;
    }
    
    /* normal reading */
    veml7700_interface_debug_print("veml7700: normal reading.\n");
    
    /* 1000ms */
    veml7700_interface_delay_ms(1000);
    
    /* loop */
    for (i = 0; i < times; i++)
    {
        /* read als */
        res = veml7700_read_als(&gs_handle, &raw, &lux);
        if (res != 0)
        {
            veml7700_interface_debug_print("veml7700: read als failed.\n");
            (void)veml7700_deinit(&gs_handle);
            
            return 1;
        }
        
        /* output */
        veml7700_interface_debug_print("veml7700: als is %0.2flux.\n", lux);
        
        /* read white */
        res = veml7700_read_white(&gs_handle, &raw2);
        if (res != 0)
        {
            veml7700_interface_debug_print("veml7700: read white failed.\n");
            (void)veml7700_deinit(&gs_handle);
            
            return 1;
        }
        
        /* output */
        veml7700_interface_debug_print("veml7700: white is %d.\n", raw2);
        
        /* 1000ms */
        veml7700_interface_delay_ms(1000);
    }
    
    /* power saving reading */
    veml7700_interface_debug_print("veml7700: power saving reading.\n");
    
    /* enable power saving */
    res = veml7700_set_power_saving(&gs_handle, VEML7700_BOOL_ENABLE);
    if (res != 0)
    {
        veml7700_interface_debug_print("veml7700: set power saving failed.\n");
        (void)veml7700_deinit(&gs_handle);
        
        return 1;
    }
    
    /* loop */
    for (i = 0; i < times; i++)
    {
        /* read als */
        res = veml7700_read_als(&gs_handle, &raw, &lux);
        if (res != 0)
        {
            veml7700_interface_debug_print("veml7700: read als failed.\n");
            (void)veml7700_deinit(&gs_handle);
            
            return 1;
        }
        
        /* output */
        veml7700_interface_debug_print("veml7700: als is %0.2flux.\n", lux);
        
        /* read white */
        res = veml7700_read_white(&gs_handle, &raw2);
        if (res != 0)
        {
            veml7700_interface_debug_print("veml7700: read white failed.\n");
            (void)veml7700_deinit(&gs_handle);
            
            return 1;
        }
        
        /* output */
        veml7700_interface_debug_print("veml7700: white is %d.\n", raw2);
        
        /* 1000ms */
        veml7700_interface_delay_ms(1000);
    }
    
    /* auto range reading */
    veml7700_interface_debug_print("veml7700: auto range reading.\n");
    
    /* disable power saving */
    res = veml7700_set_power_saving(&gs_handle, VEML7700_BOOL_DISABLE);
    if (res != 0)
    {
        veml7700_interface_debug_print("veml7700: set power saving failed.\n");
        (void)veml7700_deinit(&gs_handle);
        
        return 1;
    }
    
    /* enable auto range */
    res = veml7700_set_auto_range(&gs_handle, VEML7700_BOOL_ENABLE);
    if (res != 0)
    {
        veml7700_interface_debug_print("veml7700: set auto range failed.\n");
        (void)veml7700_deinit(&gs_handle);
        
        return 1;
    }
    
    /* loop */
    for (i = 0; i < times; i++)
    {
        /* get als gain */
        res = veml7700_get_als_gain(&gs_handle, &gain);
        if (res != 0)
        {
            veml7700_interface_debug_print("veml7700: get als gain failed.\n");
            (void)veml7700_deinit(&gs_handle);
            
            return 1;
        }
        
        /* get als integration time */
        res = veml7700_get_als_integration_time(&gs_handle, &t);
        if (res != 0)
        {
            veml7700_interface_debug_print("veml7700: get als integration time failed.\n");
            (void)veml7700_deinit(&gs_handle);
            
            return 1;
        }
        
        /* output */
        if (gain == VEML7700_ALS_GAIN_1)
        {
            veml7700_interface_debug_print("veml7700: als gain is 1.\n");
        }
        else if (gain == VEML7700_ALS_GAIN_2)
        {
            veml7700_interface_debug_print("veml7700: als gain is 2.\n");
        }
        else if (gain == VEML7700_ALS_GAIN_1_DIV_8)
        {
            veml7700_interface_debug_print("veml7700: als gain is 1/8.\n");
        }
        else
        {
            veml7700_interface_debug_print("veml7700: als gain is 1/4.\n");
        }
        
        /* output */
        if (t == VEML7700_ALS_INTEGRATION_TIME_25MS)
        {
            veml7700_interface_debug_print("veml7700: als integration time is 25ms.\n");
        }
        else if (t == VEML7700_ALS_INTEGRATION_TIME_50MS)
        {
            veml7700_interface_debug_print("veml7700: als integration time is 50ms.\n");
        }
        else if (t == VEML7700_ALS_INTEGRATION_TIME_100MS)
        {
            veml7700_interface_debug_print("veml7700: als integration time is 100ms.\n");
        }
        else if (t == VEML7700_ALS_INTEGRATION_TIME_200MS)
        {
            veml7700_interface_debug_print("veml7700: als integration time is 200ms.\n");
        }
        else if (t == VEML7700_ALS_INTEGRATION_TIME_400MS)
        {
            veml7700_interface_debug_print("veml7700: als integration time is 400ms.\n");
        }
        else
        {
            veml7700_interface_debug_print("veml7700: als integration time is 800ms.\n");
        }
        
        /* read als */
        res = veml7700_read_als(&gs_handle, &raw, &lux);
        if (res != 0)
        {
            veml7700_interface_debug_print("veml7700: read als failed.\n");
            (void)veml7700_deinit(&gs_handle);
            
            return 1;
        }
        
        /* output */
        veml7700_interface_debug_print("veml7700: als is %0.2flux.\n", lux);
        
        /* read white */
        res = veml7700_read_white(&gs_handle, &raw2);
        if (res != 0)
        {
            veml7700_interface_debug_print("veml7700: read white failed.\n");
            (void)veml7700_deinit(&gs_handle);
            
            return 1;
        }
        
        /* output */
        veml7700_interface_debug_print("veml7700: white is %d.\n", raw2);
        
        /* 1000ms */
        veml7700_interface_delay_ms(1000);
    }
    
    /* finish read test */
    veml7700_interface_debug_print("veml7700: finish read test.\n");
    (void)veml7700_deinit(&gs_handle);
    
    return 0;
}
