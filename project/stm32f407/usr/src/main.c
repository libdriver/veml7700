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
 * @file      main.c
 * @brief     main source file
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

#include "driver_veml7700_register_test.h"
#include "driver_veml7700_read_test.h"
#include "driver_veml7700_interrupt_test.h"
#include "driver_veml7700_basic.h"
#include "driver_veml7700_interrupt.h"
#include "shell.h"
#include "clock.h"
#include "delay.h"
#include "uart.h"
#include "getopt.h"
#include <stdlib.h>

/**
 * @brief global var definition
 */
uint8_t g_buf[256];        /**< uart buffer */
volatile uint16_t g_len;   /**< uart buffer length */

/**
 * @brief     veml7700 full function
 * @param[in] argc arg numbers
 * @param[in] **argv arg address
 * @return    status code
 *            - 0 success
 *            - 1 run failed
 *            - 5 param is invalid
 * @note      none
 */
uint8_t veml7700(uint8_t argc, char **argv)
{
    int c;
    int longindex = 0;
    const char short_options[] = "hipe:t:";
    const struct option long_options[] =
    {
        {"help", no_argument, NULL, 'h'},
        {"information", no_argument, NULL, 'i'},
        {"port", no_argument, NULL, 'p'},
        {"example", required_argument, NULL, 'e'},
        {"test", required_argument, NULL, 't'},
        {"auto-range", required_argument, NULL, 1},
        {"high-threshold", required_argument, NULL, 2},
        {"low-threshold", required_argument, NULL, 3},
        {"times", required_argument, NULL, 4},
        {NULL, 0, NULL, 0},
    };
    char type[33] = "unknown";
    uint16_t low_threshold = 1000;
    uint16_t high_threshold = 3000;
    uint32_t times = 3;
    veml7700_bool_t auto_range = VEML7700_BOOL_ENABLE;
    
    /* if no params */
    if (argc == 1)
    {
        /* goto the help */
        goto help;
    }
    
    /* init 0 */
    optind = 0;
    
    /* parse */
    do
    {
        /* parse the args */
        c = getopt_long(argc, argv, short_options, long_options, &longindex);
        
        /* judge the result */
        switch (c)
        {
            /* help */
            case 'h' :
            {
                /* set the type */
                memset(type, 0, sizeof(char) * 33);
                snprintf(type, 32, "h");
                
                break;
            }
            
            /* information */
            case 'i' :
            {
                /* set the type */
                memset(type, 0, sizeof(char) * 33);
                snprintf(type, 32, "i");
                
                break;
            }
            
            /* port */
            case 'p' :
            {
                /* set the type */
                memset(type, 0, sizeof(char) * 33);
                snprintf(type, 32, "p");
                
                break;
            }
            
            /* example */
            case 'e' :
            {
                /* set the type */
                memset(type, 0, sizeof(char) * 33);
                snprintf(type, 32, "e_%s", optarg);
                
                break;
            }
            
            /* test */
            case 't' :
            {
                /* set the type */
                memset(type, 0, sizeof(char) * 33);
                snprintf(type, 32, "t_%s", optarg);
                
                break;
            }
            
            /* addr */
            case 1 :
            {
                /* set the addr */
                if (strcmp("0", optarg) == 0)
                {
                    auto_range = VEML7700_BOOL_DISABLE;
                }
                else if (strcmp("1", optarg) == 0)
                {
                    auto_range = VEML7700_BOOL_ENABLE;
                }
                else
                {
                    return 5;
                }
                
                break;
            }
            
            /* high threshold */
            case 2 :
            {
                /* set high threshold */
                high_threshold = (uint16_t)atol(optarg);
                
                break;
            } 
            
            /* low threshold */
            case 3 :
            {
                /* set low threshold */
                low_threshold = (uint16_t)atol(optarg);
                
                break;
            } 
            
            /* running times */
            case 4 :
            {
                /* set the times */
                times = atol(optarg);
                
                break;
            } 
            
            /* the end */
            case -1 :
            {
                break;
            }
            
            /* others */
            default :
            {
                return 5;
            }
        }
    } while (c != -1);
    
    /* run the function */
    if (strcmp("t_reg", type) == 0)
    {
        /* run register test */
        if (veml7700_register_test() != 0)
        {
            return 1;
        }
        
        return 0;
    }
    else if (strcmp("t_read", type) == 0)
    {
        /* run read test */
        if (veml7700_read_test(times) != 0)
        {
            return 1;
        }
        
        return 0;
    }
    else if (strcmp("t_int", type) == 0)
    {
        /* run interrupt test */
        if (veml7700_interrupt_test(low_threshold, high_threshold, times) != 0)
        {
            return 1;
        }
        
        return 0;
    }
    else if (strcmp("e_read", type) == 0)
    {
        uint8_t res;
        uint32_t i;
        
        /* basic init */
        res = veml7700_basic_init(auto_range);
        if (res != 0)
        {
            return 1;
        }
        
        /* delay 1000ms */
        veml7700_interface_delay_ms(1000);
        
        /* loop */
        for (i = 0; i < times; i++)
        {
            uint16_t raw;
            double lux;
            
            /* basic read */
            res = veml7700_basic_read(&lux);
            if (res != 0)
            {
                (void)veml7700_basic_deinit();
                
                return 1;
            }
            
            /* basic read white */
            res = veml7700_basic_read_white(&raw);
            if (res != 0)
            {
                (void)veml7700_basic_deinit();
                
                return 1;
            }
            
            /* output */
            veml7700_interface_debug_print("%d/%d.\n", i + 1, times);
            veml7700_interface_debug_print("%.2f lux.\n", lux);
            veml7700_interface_debug_print("%d white raw.\n", raw);
            
            /* delay 1000ms */
            veml7700_interface_delay_ms(1000);
        }
        
        /* deinit */
        veml7700_basic_deinit();
        
        return 0;
    }
    else if (strcmp("e_int", type) == 0)
    {
        uint8_t res;
        uint32_t i;
        
        /* interrupt init */
        res = veml7700_interrupt_init(low_threshold, high_threshold);
        if (res != 0)
        {
            return 1;
        }
        
        /* 1000ms */
        veml7700_interface_delay_ms(1000);
        
        /* loop */
        for (i = 0; i < times; i++)
        {
            uint16_t raw;
            veml7700_bool_t low_bool;
            veml7700_bool_t high_bool;
            double lux;
            
            /* get interrupt status */
            res = veml7700_interrupt_get_interrupt_status(&low_bool, &high_bool);
            if (res != 0)
            {
                veml7700_interface_debug_print("veml7700: get interrupt status failed.\n");
                (void)veml7700_interrupt_deinit();
                
                return 1;
            }
            if (low_bool == VEML7700_BOOL_ENABLE)
            {
                veml7700_interface_debug_print("veml7700: find low threshold interrupt.\n");
            }
            if (high_bool == VEML7700_BOOL_ENABLE)
            {
                veml7700_interface_debug_print("veml7700: find high threshold interrupt.\n");
            }
            
            /* interrupt read */
            res = veml7700_interrupt_read(&lux);
            if (res != 0)
            {
                (void)veml7700_interrupt_deinit();
                
                return 1;
            }
            
            /* interrupt read white */
            res = veml7700_interrupt_read_white(&raw);
            if (res != 0)
            {
                (void)veml7700_interrupt_deinit();
                
                return 1;
            }
            
            /* output */
            veml7700_interface_debug_print("%d/%d.\n", i + 1, times);
            veml7700_interface_debug_print("%.2f lux.\n", lux);
            veml7700_interface_debug_print("%d white raw.\n", raw);
            
            /* delay 1000ms */
            veml7700_interface_delay_ms(1000);
        }
        
        /* deinit */
        veml7700_interrupt_deinit();
        
        return 0;
    }
    else if (strcmp("h", type) == 0)
    {
        help:
        veml7700_interface_debug_print("Usage:\n");
        veml7700_interface_debug_print("  veml7700 (-i | --information)\n");
        veml7700_interface_debug_print("  veml7700 (-h | --help)\n");
        veml7700_interface_debug_print("  veml7700 (-p | --port)\n");
        veml7700_interface_debug_print("  veml7700 (-t reg | --test=reg)\n");
        veml7700_interface_debug_print("  veml7700 (-t read | --test=read) [--times=<num>]\n");
        veml7700_interface_debug_print("  veml7700 (-t int | --test=int) [--low-threshold=<dec>] [--high-threshold=<dec>] [--times=<num>]\n");
        veml7700_interface_debug_print("  veml7700 (-e read | --example=read) [--auto-range=<0 | 1>] [--times=<num>]\n");
        veml7700_interface_debug_print("  veml7700 (-e int | --example=int) [--low-threshold=<dec>] [--high-threshold=<dec>] [--times=<num>]\n");
        veml7700_interface_debug_print("\n");
        veml7700_interface_debug_print("Options:\n");
        veml7700_interface_debug_print("    --auto-range=<0 | 1>          Enable or disable the auto range.([default: 1])\n");
        veml7700_interface_debug_print("  -e <read | int>, --example=<read | int>\n");
        veml7700_interface_debug_print("                                  Run the driver example.\n");
        veml7700_interface_debug_print("  -h, --help                      Show the help.\n");
        veml7700_interface_debug_print("      --high-threshold=<dec>      Set the high threshold.([default: 3000])\n");
        veml7700_interface_debug_print("  -i, --information               Show the chip information.\n");
        veml7700_interface_debug_print("      --low-threshold=<dec>       Set the low threshold.([default: 1000])\n");
        veml7700_interface_debug_print("  -p, --port                      Display the pin connections of the current board.\n");
        veml7700_interface_debug_print("  -t <reg | read | int>, --test=<reg | read | int>\n");
        veml7700_interface_debug_print("                                  Run the driver test.\n");
        veml7700_interface_debug_print("      --times=<num>               Set the running times.([default: 3])\n");
        
        return 0;
    }
    else if (strcmp("i", type) == 0)
    {
        veml7700_info_t info;
        
        /* print veml7700 info */
        veml7700_info(&info);
        veml7700_interface_debug_print("veml7700: chip is %s.\n", info.chip_name);
        veml7700_interface_debug_print("veml7700: manufacturer is %s.\n", info.manufacturer_name);
        veml7700_interface_debug_print("veml7700: interface is %s.\n", info.interface);
        veml7700_interface_debug_print("veml7700: driver version is %d.%d.\n", info.driver_version / 1000, (info.driver_version % 1000) / 100);
        veml7700_interface_debug_print("veml7700: min supply voltage is %0.1fV.\n", info.supply_voltage_min_v);
        veml7700_interface_debug_print("veml7700: max supply voltage is %0.1fV.\n", info.supply_voltage_max_v);
        veml7700_interface_debug_print("veml7700: max current is %0.2fmA.\n", info.max_current_ma);
        veml7700_interface_debug_print("veml7700: max temperature is %0.1fC.\n", info.temperature_max);
        veml7700_interface_debug_print("veml7700: min temperature is %0.1fC.\n", info.temperature_min);
        
        return 0;
    }
    else if (strcmp("p", type) == 0)
    {
        /* print pin connection */
        veml7700_interface_debug_print("veml7700: SCL connected to GPIOB PIN8.\n");
        veml7700_interface_debug_print("veml7700: SDA connected to GPIOB PIN9.\n");
        
        return 0;
    }
    else
    {
        return 5;
    }
}

/**
 * @brief main function
 * @note  none
 */
int main(void)
{
    uint8_t res;
    
    /* stm32f407 clock init and hal init */
    clock_init();
    
    /* delay init */
    delay_init();
    
    /* uart init */
    uart_init(115200);
    
    /* shell init && register veml7700 function */
    shell_init();
    shell_register("veml7700", veml7700);
    uart_print("veml7700: welcome to libdriver veml7700.\n");
    
    while (1)
    {
        /* read uart */
        g_len = uart_read(g_buf, 256);
        if (g_len != 0)
        {
            /* run shell */
            res = shell_parse((char *)g_buf, g_len);
            if (res == 0)
            {
                /* run success */
            }
            else if (res == 1)
            {
                uart_print("veml7700: run failed.\n");
            }
            else if (res == 2)
            {
                uart_print("veml7700: unknown command.\n");
            }
            else if (res == 3)
            {
                uart_print("veml7700: length is too long.\n");
            }
            else if (res == 4)
            {
                uart_print("veml7700: pretreat failed.\n");
            }
            else if (res == 5)
            {
                uart_print("veml7700: param is invalid.\n");
            }
            else
            {
                uart_print("veml7700: unknown status code.\n");
            }
            uart_flush();
        }
        delay_ms(100);
    }
}
