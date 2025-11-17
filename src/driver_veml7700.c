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
 * @file      driver_veml7700.c
 * @brief     driver veml7700 source file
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

#include "driver_veml7700.h"

/**
 * @brief chip information definition
 */
#define CHIP_NAME                 "VISHAY VEML7700"        /**< chip name */
#define MANUFACTURER_NAME         "VISHAY"                 /**< manufacturer name */
#define SUPPLY_VOLTAGE_MIN        2.5f                     /**< chip min supply voltage */
#define SUPPLY_VOLTAGE_MAX        3.6f                     /**< chip max supply voltage */
#define MAX_CURRENT               0.045f                   /**< chip max current */
#define TEMPERATURE_MIN           -25.0f                   /**< chip min operating temperature */
#define TEMPERATURE_MAX           85.0f                    /**< chip max operating temperature */
#define DRIVER_VERSION            1000                     /**< driver version */

/**
 * @brief chip address definition
 */
#define VEML7700_ADDRESS        0x20        /**< iic device address */

/**
 * @brief chip register definition
 */
#define VEML7700_REG_ALS_CONF_0          0x00        /**< als gain, integration time, interrupt, and shutdown register */
#define VEML7700_REG_ALS_WH              0x01        /**< als high threshold window setting register */
#define VEML7700_REG_ALS_WL              0x02        /**< als low threshold window setting register */
#define VEML7700_REG_POWER_SAVING        0x03        /**< power saving register */
#define VEML7700_REG_ALS                 0x04        /**< als register */
#define VEML7700_REG_WHITE               0x05        /**< white register */
#define VEML7700_REG_ALS_INT             0x06        /**< als int register */
#define VEML7700_REG_ID                  0x07        /**< id register */

/**
 * @brief resolution definition
 */
static const double gsc_resolution[6][4] =
{
    {0.0042, 0.0084, 0.0336, 0.0672},
    {0.0084, 0.0168, 0.0672, 0.1344},
    {0.0168, 0.0336, 0.1344, 0.2688},
    {0.0336, 0.0672, 0.2688, 0.5376},
    {0.0672, 0.1344, 0.5376, 1.0752},
    {0.1344, 0.2688, 1.0752, 2.1504},
};

/**
 * @brief      read bytes
 * @param[in]  *handle pointer to a veml7700 handle structure
 * @param[in]  reg register address
 * @param[out] *data pointer to a data buffer
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 * @note       none
 */
static uint8_t a_veml7700_iic_read(veml7700_handle_t *handle, uint8_t reg, uint16_t *data)
{
    uint8_t res;
    uint8_t buf[2];
    
    res = handle->iic_read(VEML7700_ADDRESS, reg, buf, 2);        /* read data */
    if (res != 0)                                                 /* check the result */
    {
        return 1;                                                 /* return error */
    }
    *data = (((uint16_t)buf[1]) << 8) | buf[0];                   /* set data */
    
    return 0;                                                     /* success return 0 */
}

/**
 * @brief     write bytes
 * @param[in] *handle pointer to a veml7700 handle structure
 * @param[in] reg register address
 * @param[in] data set data
 * @return    status code
 *            - 0 success
 *            - 1 write failed
 * @note      none
 */
static uint8_t a_veml7700_iic_write(veml7700_handle_t *handle, uint8_t reg, uint16_t data)
{
    uint8_t res;
    uint8_t buf[2];
    
    buf[0] = (data >> 0) & 0xFF;
    buf[1] = (data >> 8) & 0xFF;
    res = handle->iic_write(VEML7700_ADDRESS, reg, buf, 2);        /* write data */
    if (res != 0)                                                  /* check the result */
    {
        return 1;                                                  /* return error */
    }
    
    return 0;                                                      /* success return 0 */
}

/**
 * @brief      calculate
 * @param[in]  *handle pointer to a veml7700 handle structure
 * @param[in]  raw raw data
 * @param[out] *lux pointer to a converted lux buffer
 * @return     status code
 *             - 0 success
 *             - 1 calculate failed
 * @note       none
 */
static uint8_t a_calculate(veml7700_handle_t *handle, uint16_t raw, double *lux)
{
    uint8_t res;
    uint8_t ind;
    uint8_t gain;
    uint8_t integration;
    uint16_t prev;
    double resolution;
    
    res = a_veml7700_iic_read(handle, VEML7700_REG_ALS_CONF_0, &prev);        /* read conf */
    if (res != 0)                                                             /* check error */
    {
        handle->debug_print("veml7700: read als conf0 failed.\n");            /* read als conf0 failed */
        
        return 1;                                                             /* return error */
    }
    
    ind = (prev >> 11) & 0x3;                                                 /* get param */
    if (ind == 0)                                                             /* gain 1 */
    {
        gain = 1;                                                             /* set index 1 */
    }
    else if (ind == 1)                                                        /* gain 2 */
    {
        gain = 0;                                                             /* set index 0 */
    }
    else if (ind == 2)                                                        /* gain 1/8 */
    {
        gain = 3;                                                             /* set index 3 */
    }
    else                                                                      /* gain 1/4 */
    {
        gain = 2;                                                             /* set index 2 */
    }
    
    ind = (prev >> 6) & 0xF;                                                  /* get param */
    if (ind == 0x0C)                                                          /* 25 ms */
    {
        integration = 5;                                                      /* set index 5 */
    }
    else if (ind == 0x08)                                                     /* 50 ms */
    {
        integration = 4;                                                      /* set index 4 */
    }
    else if (ind == 0x00)                                                     /* 100 ms*/
    {
        integration = 3;                                                      /* set index 3 */
    }
    else if (ind == 0x01)                                                     /* 200 ms */
    {
        integration = 2;                                                      /* set index 2 */
    }
    else if (ind == 0x02)                                                     /* 400 ms */
    {
        integration = 1;                                                      /* set index 1 */
    }
    else if (ind == 0x03)                                                     /* 800 ms */
    {
        integration = 0;                                                      /* set index 0 */
    }
    else
    {
        return 1;                                                             /* return error */
    }
    resolution = gsc_resolution[integration][gain];                           /* set resolution */
    resolution *= (double)(raw);                                              /* convert */
    *lux = (((6.0135e-13 * resolution - 9.3924e-9) *
              resolution + 8.1488e-5) *
              resolution + 1.0023) * resolution;                              /* convert */
    
    return 0;                                                                 /* success return 0 */
}

/**
 * @brief     run auto range
 * @param[in] *handle pointer to a veml7700 handle structure
 * @param[in] raw raw data
 * @param[in] lux converted lux
 * @return    status code
 *            - 0 success
 *            - 1 run auto range failed
 * @note      none
 */
static uint8_t a_run_auto_range(veml7700_handle_t *handle, uint16_t raw, double lux)
{
    uint8_t res;
    uint16_t prev;
    uint8_t gain;
    uint8_t integration;
    
    if (raw < VEML7700_AUTO_RANGE_LOW_THRESHOLD)                                  /* check low threshold */
    {
        if (lux < 275.0)                                                          /* less than 275.0 */
        {
            gain = (uint8_t)VEML7700_ALS_GAIN_2;                                  /* set gain 2 */
            integration = (uint8_t)VEML7700_ALS_INTEGRATION_TIME_800MS;           /* set integration time 800ms */
        }
        else if (lux < 550.0)                                                     /* less than 550.0 */
        {
            gain = (uint8_t)VEML7700_ALS_GAIN_2;                                  /* set gain 2 */
            integration = (uint8_t)VEML7700_ALS_INTEGRATION_TIME_400MS;           /* set integration time 400ms */
        }
        else if (lux < 1101.0)                                                    /* less than 1101.0 */
        {
            gain = (uint8_t)VEML7700_ALS_GAIN_2;
            integration = (uint8_t)VEML7700_ALS_INTEGRATION_TIME_200MS;           /* set integration time 200ms */
        }
        else if (lux < 2202.0)                                                    /* less than 2202.0 */
        {
            gain = (uint8_t)VEML7700_ALS_GAIN_2;                                  /* set gain 2 */
            integration = (uint8_t)VEML7700_ALS_INTEGRATION_TIME_100MS;           /* set integration time 100ms */
        }
        else if (lux < 4404.0)                                                    /* less than 4404.0 */
        {
            gain = (uint8_t)VEML7700_ALS_GAIN_2;                                  /* set gain 2 */
            integration = (uint8_t)VEML7700_ALS_INTEGRATION_TIME_50MS;            /* set integration time 50ms */
        }
        else if (lux < 8808.0)                                                    /* less than 8808.0 */
        {
            gain = (uint8_t)VEML7700_ALS_GAIN_2;                                  /* set gain 2 */
            integration = (uint8_t)VEML7700_ALS_INTEGRATION_TIME_25MS;            /* set integration time 25ms */
        }
        else if (lux < 17616.0)                                                   /* less than 17616.0 */
        {
            gain = (uint8_t)VEML7700_ALS_GAIN_1;                                  /* set gain 1 */
            integration = (uint8_t)VEML7700_ALS_INTEGRATION_TIME_25MS;            /* set integration time 25ms */
        }
        else if (lux < 35232.0)                                                   /* less than 35232.0 */
        {
            gain = (uint8_t)VEML7700_ALS_GAIN_1_DIV_4;                            /* set gain 1/4 */
            integration = (uint8_t)VEML7700_ALS_INTEGRATION_TIME_50MS;            /* set integration time 50ms */
        }
        else if (lux < 70463.0)                                                   /* less than 70463.0 */
        {
            gain = (uint8_t)VEML7700_ALS_GAIN_1_DIV_4;                            /* set gain 1/4 */
            integration = (uint8_t)VEML7700_ALS_INTEGRATION_TIME_25MS;            /* set integration time 25ms */
        }
        else                                                                      /* 140926.0 */
        {
            gain = (uint8_t)VEML7700_ALS_GAIN_1_DIV_8;                            /* set gain 1/8 */
            integration = (uint8_t)VEML7700_ALS_INTEGRATION_TIME_25MS;            /* set integration time 25ms */
        }
        
        res = a_veml7700_iic_read(handle, VEML7700_REG_ALS_CONF_0, &prev);        /* read conf */
        if (res != 0)                                                             /* check error */
        {
            handle->debug_print("veml7700: read als conf0 failed.\n");            /* read als conf0 failed */
            
            return 1;                                                             /* return error */
        }
        prev &= ~(3 << 11);                                                       /* clear settings */
        prev |= gain << 11;                                                       /* set gain */
        prev &= ~(0xF << 6);                                                      /* clear settings */
        prev |= integration << 6;                                                 /* set integration time */
        res = a_veml7700_iic_write(handle, VEML7700_REG_ALS_CONF_0, prev);        /* write conf */
        if (res != 0)                                                             /* check error */
        {
            handle->debug_print("veml7700: write als conf0 failed.\n");           /* write als conf0 failed */
            
            return 1;                                                             /* return error */
        }
        
        return 0;                                                                 /* success return 0 */
    }
    else if (raw > VEML7700_AUTO_RANGE_HIGH_THRESHOLD)                            /* check high threshold */
    {
        if (lux > 70463.0)                                                        /* over 70463.0 */
        {
            gain = (uint8_t)VEML7700_ALS_GAIN_1_DIV_8;                            /* set gain 1/8 */
            integration = (uint8_t)VEML7700_ALS_INTEGRATION_TIME_25MS;            /* set integration time 25ms */
        }
        else if (lux > 35232.0)                                                   /* over 35232.0 */
        {
            gain = (uint8_t)VEML7700_ALS_GAIN_1_DIV_4;                            /* set gain 1/4 */
            integration = (uint8_t)VEML7700_ALS_INTEGRATION_TIME_25MS;            /* set integration time 25ms */
        }
        else if (lux > 17616.0)                                                   /* over 17616.0 */
        {
            gain = (uint8_t)VEML7700_ALS_GAIN_1_DIV_4;                            /* set gain 1/4 */
            integration = (uint8_t)VEML7700_ALS_INTEGRATION_TIME_50MS;            /* set integration time 50ms */
        }
        else if (lux > 8808.0)                                                    /* over 8808.0 */
        {
            gain = (uint8_t)VEML7700_ALS_GAIN_1;                                  /* set gain 1 */
            integration = (uint8_t)VEML7700_ALS_INTEGRATION_TIME_25MS;            /* set integration time 25ms */
        }
        else if (lux > 4404.0)                                                    /* over 4404.0 */
        {
            gain = (uint8_t)VEML7700_ALS_GAIN_2;                                  /* set gain 2 */
            integration = (uint8_t)VEML7700_ALS_INTEGRATION_TIME_25MS;            /* set integration time 25ms */
        }
        else if (lux > 2202.0)                                                    /* over 2202.0 */
        {
            gain = (uint8_t)VEML7700_ALS_GAIN_2;                                  /* set gain 2 */
            integration = (uint8_t)VEML7700_ALS_INTEGRATION_TIME_50MS;            /* set integration time 50ms */
        }
        else if (lux > 1101.0)                                                    /* over 1101.0 */
        {
            gain = (uint8_t)VEML7700_ALS_GAIN_2;                                  /* set gain 2 */
            integration = (uint8_t)VEML7700_ALS_INTEGRATION_TIME_100MS;           /* set integration time 100ms */
        }
        else if (lux > 550.0)                                                     /* over 550.0 */
        {
            gain = (uint8_t)VEML7700_ALS_GAIN_2;                                  /* set gain 2 */
            integration = (uint8_t)VEML7700_ALS_INTEGRATION_TIME_200MS;           /* set integration time 200ms */
        }
        else if (lux > 275.0)                                                     /* over 275.0 */
        {
            gain = (uint8_t)VEML7700_ALS_GAIN_2;                                  /* set gain 2 */
            integration = (uint8_t)VEML7700_ALS_INTEGRATION_TIME_400MS;           /* set integration time 400ms */
        }
        else                                                                      /* 275.0 */
        {
            gain = (uint8_t)VEML7700_ALS_GAIN_2;                                  /* set gain 2 */
            integration = (uint8_t)VEML7700_ALS_INTEGRATION_TIME_800MS;           /* set integration time 800ms */
        }
        
        res = a_veml7700_iic_read(handle, VEML7700_REG_ALS_CONF_0, &prev);        /* read conf */
        if (res != 0)                                                             /* check error */
        {
            handle->debug_print("veml7700: read als conf0 failed.\n");            /* read als conf0 failed */
            
            return 1;                                                             /* return error */
        }
        prev &= ~(3 << 11);                                                       /* clear settings */
        prev |= gain << 11;                                                       /* set gain */
        prev &= ~(0xF << 6);                                                      /* clear settings */
        prev |= integration << 6;                                                 /* set integration time */
        res = a_veml7700_iic_write(handle, VEML7700_REG_ALS_CONF_0, prev);        /* write conf */
        if (res != 0)                                                             /* check error */
        {
            handle->debug_print("veml7700: write als conf0 failed.\n");           /* write als conf0 failed */
            
            return 1;                                                             /* return error */
        }
        
        return 0;                                                                 /* success return 0 */
    }
    else                                                                          /* do nothing */
    {
        return 0;                                                                 /* success return 0 */
    }
}

/**
 * @brief     set als gain
 * @param[in] *handle pointer to a veml7700 handle structure
 * @param[in] gain als gain
 * @return    status code
 *            - 0 success
 *            - 1 set als gain failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t veml7700_set_als_gain(veml7700_handle_t *handle, veml7700_als_gain_t gain)
{
    uint8_t res;
    uint16_t prev;
    
    if (handle == NULL)                                                       /* check handle */
    {
        return 2;                                                             /* return error */
    }
    if (handle->inited != 1)                                                  /* check handle initialization */
    {
        return 3;                                                             /* return error */
    }
    
    res = a_veml7700_iic_read(handle, VEML7700_REG_ALS_CONF_0, &prev);        /* read conf */
    if (res != 0)                                                             /* check error */
    {
        handle->debug_print("veml7700: read als conf0 failed.\n");            /* read als conf0 failed */
        
        return 1;                                                             /* return error */
    }
    prev &= ~(3 << 11);                                                       /* clear settings */
    prev |= gain << 11;                                                       /* set gain */
    res = a_veml7700_iic_write(handle, VEML7700_REG_ALS_CONF_0, prev);        /* write conf */
    if (res != 0)                                                             /* check error */
    {
        handle->debug_print("veml7700: write als conf0 failed.\n");           /* write als conf0 failed */
        
        return 1;                                                             /* return error */
    }
    
    return 0;                                                                 /* success return 0 */
}

/**
 * @brief      get als gain
 * @param[in]  *handle pointer to a veml7700 handle structure
 * @param[out] *gain pointer to an als gain buffer
 * @return     status code
 *             - 0 success
 *             - 1 get als gain failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t veml7700_get_als_gain(veml7700_handle_t *handle, veml7700_als_gain_t *gain)
{
    uint8_t res;
    uint16_t prev;
    
    if (handle == NULL)                                                       /* check handle */
    {
        return 2;                                                             /* return error */
    }
    if (handle->inited != 1)                                                  /* check handle initialization */
    {
        return 3;                                                             /* return error */
    }
    
    res = a_veml7700_iic_read(handle, VEML7700_REG_ALS_CONF_0, &prev);        /* read conf */
    if (res != 0)                                                             /* check error */
    {
        handle->debug_print("veml7700: read als conf0 failed.\n");            /* read als conf0 failed */
        
        return 1;                                                             /* return error */
    }
    *gain = (veml7700_als_gain_t)((prev >> 11) & 0x03);                       /* set gain */
    
    return 0;                                                                 /* success return 0 */
}

/**
 * @brief     set als integration time
 * @param[in] *handle pointer to a veml7700 handle structure
 * @param[in] t als integration time
 * @return    status code
 *            - 0 success
 *            - 1 set als integration time failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t veml7700_set_als_integration_time(veml7700_handle_t *handle, veml7700_als_integration_time_t t)
{
    uint8_t res;
    uint16_t prev;
    
    if (handle == NULL)                                                       /* check handle */
    {
        return 2;                                                             /* return error */
    }
    if (handle->inited != 1)                                                  /* check handle initialization */
    {
        return 3;                                                             /* return error */
    }
    
    res = a_veml7700_iic_read(handle, VEML7700_REG_ALS_CONF_0, &prev);        /* read conf */
    if (res != 0)                                                             /* check error */
    {
        handle->debug_print("veml7700: read als conf0 failed.\n");            /* read als conf0 failed */
        
        return 1;                                                             /* return error */
    }
    prev &= ~(0xF << 6);                                                      /* clear settings */
    prev |= t << 6;                                                           /* set time */
    res = a_veml7700_iic_write(handle, VEML7700_REG_ALS_CONF_0, prev);        /* write conf */
    if (res != 0)                                                             /* check error */
    {
        handle->debug_print("veml7700: write als conf0 failed.\n");           /* write als conf0 failed */
        
        return 1;                                                             /* return error */
    }
    
    return 0;                                                                 /* success return 0 */
}

/**
 * @brief      get als integration time
 * @param[in]  *handle pointer to a veml7700 handle structure
 * @param[out] *t pointer to an als integration time buffer
 * @return     status code
 *             - 0 success
 *             - 1 get als integration time failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t veml7700_get_als_integration_time(veml7700_handle_t *handle, veml7700_als_integration_time_t *t)
{
    uint8_t res;
    uint16_t prev;
    
    if (handle == NULL)                                                       /* check handle */
    {
        return 2;                                                             /* return error */
    }
    if (handle->inited != 1)                                                  /* check handle initialization */
    {
        return 3;                                                             /* return error */
    }
    
    res = a_veml7700_iic_read(handle, VEML7700_REG_ALS_CONF_0, &prev);        /* read conf */
    if (res != 0)                                                             /* check error */
    {
        handle->debug_print("veml7700: read als conf0 failed.\n");            /* read als conf0 failed */
        
        return 1;                                                             /* return error */
    }
    *t = (veml7700_als_integration_time_t)((prev >> 6) & 0xF);                /* set time */
    
    return 0;                                                                 /* success return 0 */
}

/**
 * @brief     set als persistence
 * @param[in] *handle pointer to a veml7700 handle structure
 * @param[in] persistence als persistence
 * @return    status code
 *            - 0 success
 *            - 1 set als persistence failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t veml7700_set_als_persistence(veml7700_handle_t *handle, veml7700_als_persistence_t persistence)
{
    uint8_t res;
    uint16_t prev;
    
    if (handle == NULL)                                                       /* check handle */
    {
        return 2;                                                             /* return error */
    }
    if (handle->inited != 1)                                                  /* check handle initialization */
    {
        return 3;                                                             /* return error */
    }
    
    res = a_veml7700_iic_read(handle, VEML7700_REG_ALS_CONF_0, &prev);        /* read conf */
    if (res != 0)                                                             /* check error */
    {
        handle->debug_print("veml7700: read als conf0 failed.\n");            /* read als conf0 failed */
        
        return 1;                                                             /* return error */
    }
    prev &= ~(3 << 4);                                                        /* clear settings */
    prev |= persistence << 4;                                                 /* set als_persistence */
    res = a_veml7700_iic_write(handle, VEML7700_REG_ALS_CONF_0, prev);        /* write conf */
    if (res != 0)                                                             /* check error */
    {
        handle->debug_print("veml7700: write als conf0 failed.\n");           /* write als conf0 failed */
        
        return 1;                                                             /* return error */
    }
    
    return 0;                                                                 /* success return 0 */
}

/**
 * @brief      get als persistence
 * @param[in]  *handle pointer to a veml7700 handle structure
 * @param[out] *persistence pointer to an als persistence buffer
 * @return     status code
 *             - 0 success
 *             - 1 get als persistence failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t veml7700_get_als_persistence(veml7700_handle_t *handle, veml7700_als_persistence_t *persistence)
{
    uint8_t res;
    uint16_t prev;
    
    if (handle == NULL)                                                       /* check handle */
    {
        return 2;                                                             /* return error */
    }
    if (handle->inited != 1)                                                  /* check handle initialization */
    {
        return 3;                                                             /* return error */
    }
    
    res = a_veml7700_iic_read(handle, VEML7700_REG_ALS_CONF_0, &prev);        /* read conf */
    if (res != 0)                                                             /* check error */
    {
        handle->debug_print("veml7700: read als conf0 failed.\n");            /* read als conf0 failed */
        
        return 1;                                                             /* return error */
    }
    *persistence = (veml7700_als_persistence_t)((prev >> 4) & 0x3);           /* set als_persistence */
    
    return 0;                                                                 /* success return 0 */
}

/**
 * @brief     enable or disable als interrupt
 * @param[in] *handle pointer to a veml7700 handle structure
 * @param[in] enable bool value
 * @return    status code
 *            - 0 success
 *            - 1 set als interrupt failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t veml7700_set_als_interrupt(veml7700_handle_t *handle, veml7700_bool_t enable)
{
    uint8_t res;
    uint16_t prev;
    
    if (handle == NULL)                                                       /* check handle */
    {
        return 2;                                                             /* return error */
    }
    if (handle->inited != 1)                                                  /* check handle initialization */
    {
        return 3;                                                             /* return error */
    }
    
    res = a_veml7700_iic_read(handle, VEML7700_REG_ALS_CONF_0, &prev);        /* read conf */
    if (res != 0)                                                             /* check error */
    {
        handle->debug_print("veml7700: read als conf0 failed.\n");            /* read als conf0 failed */
        
        return 1;                                                             /* return error */
    }
    prev &= ~(1 << 1);                                                        /* clear settings */
    prev |= enable << 1;                                                      /* set bool */
    res = a_veml7700_iic_write(handle, VEML7700_REG_ALS_CONF_0, prev);        /* write conf */
    if (res != 0)                                                             /* check error */
    {
        handle->debug_print("veml7700: write als conf0 failed.\n");           /* write als conf0 failed */
        
        return 1;                                                             /* return error */
    }
    
    return 0;                                                                 /* success return 0 */
}

/**
 * @brief      get als interrupt status
 * @param[in]  *handle pointer to a veml7700 handle structure
 * @param[out] *enable pointer to a bool value buffer
 * @return     status code
 *             - 0 success
 *             - 1 get als interrupt failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t veml7700_get_als_interrupt(veml7700_handle_t *handle, veml7700_bool_t *enable)
{
    uint8_t res;
    uint16_t prev;
    
    if (handle == NULL)                                                       /* check handle */
    {
        return 2;                                                             /* return error */
    }
    if (handle->inited != 1)                                                  /* check handle initialization */
    {
        return 3;                                                             /* return error */
    }
    
    res = a_veml7700_iic_read(handle, VEML7700_REG_ALS_CONF_0, &prev);        /* read conf */
    if (res != 0)                                                             /* check error */
    {
        handle->debug_print("veml7700: read als conf0 failed.\n");            /* read als conf0 failed */
        
        return 1;                                                             /* return error */
    }
    *enable = (veml7700_bool_t)((prev >> 1) & 0x01);                          /* set bool */
    
    return 0;                                                                 /* success return 0 */
}

/**
 * @brief     set als mode
 * @param[in] *handle pointer to a veml7700 handle structure
 * @param[in] mode als mode
 * @return    status code
 *            - 0 success
 *            - 1 set als mode failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t veml7700_set_als_mode(veml7700_handle_t *handle, veml7700_als_mode_t mode)
{
    uint8_t res;
    uint16_t prev;
    
    if (handle == NULL)                                                       /* check handle */
    {
        return 2;                                                             /* return error */
    }
    if (handle->inited != 1)                                                  /* check handle initialization */
    {
        return 3;                                                             /* return error */
    }
    
    res = a_veml7700_iic_read(handle, VEML7700_REG_ALS_CONF_0, &prev);        /* read conf */
    if (res != 0)                                                             /* check error */
    {
        handle->debug_print("veml7700: read als conf0 failed.\n");            /* read als conf0 failed */
        
        return 1;                                                             /* return error */
    }
    prev &= ~(1 << 0);                                                        /* clear settings */
    prev |= mode << 0;                                                        /* set mode */
    res = a_veml7700_iic_write(handle, VEML7700_REG_ALS_CONF_0, prev);        /* write conf */
    if (res != 0)                                                             /* check error */
    {
        handle->debug_print("veml7700: write als conf0 failed.\n");           /* write als conf0 failed */
        
        return 1;                                                             /* return error */
    }
    
    return 0;                                                                 /* success return 0 */
}

/**
 * @brief      get als mode
 * @param[in]  *handle pointer to a veml7700 handle structure
 * @param[out] *mode pointer to an als mode buffer
 * @return     status code
 *             - 0 success
 *             - 1 get als mode failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t veml7700_get_als_mode(veml7700_handle_t *handle, veml7700_als_mode_t *mode)
{
    uint8_t res;
    uint16_t prev;
    
    if (handle == NULL)                                                       /* check handle */
    {
        return 2;                                                             /* return error */
    }
    if (handle->inited != 1)                                                  /* check handle initialization */
    {
        return 3;                                                             /* return error */
    }
    
    res = a_veml7700_iic_read(handle, VEML7700_REG_ALS_CONF_0, &prev);        /* read conf */
    if (res != 0)                                                             /* check error */
    {
        handle->debug_print("veml7700: read als conf0 failed.\n");            /* read als conf0 failed */
        
        return 1;                                                             /* return error */
    }
    *mode = (veml7700_als_mode_t)((prev >> 0) & 0x01);                        /* set mode */
    
    return 0;                                                                 /* success return 0 */
}

/**
 * @brief     set als high threshold
 * @param[in] *handle pointer to a veml7700 handle structure
 * @param[in] threshold high threshold
 * @return    status code
 *            - 0 success
 *            - 1 set als high threshold failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t veml7700_set_als_high_threshold(veml7700_handle_t *handle, uint16_t threshold)
{
    uint8_t res;
    
    if (handle == NULL)                                                             /* check handle */
    {
        return 2;                                                                   /* return error */
    }
    if (handle->inited != 1)                                                        /* check handle initialization */
    {
        return 3;                                                                   /* return error */
    }
    
    res = a_veml7700_iic_write(handle, VEML7700_REG_ALS_WH, threshold);             /* write conf */
    if (res != 0)                                                                   /* check error */
    {
        handle->debug_print("veml7700: write als high threshold failed.\n");        /* write als high threshold failed */
        
        return 1;                                                                   /* return error */
    }
    
    return 0;                                                                       /* success return 0 */
}

/**
 * @brief      get als high threshold
 * @param[in]  *handle pointer to a veml7700 handle structure
 * @param[out] *threshold pointer to a high threshold buffer
 * @return     status code
 *             - 0 success
 *             - 1 get als high threshold failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t veml7700_get_als_high_threshold(veml7700_handle_t *handle, uint16_t *threshold)
{
    uint8_t res;
    
    if (handle == NULL)                                                            /* check handle */
    {
        return 2;                                                                  /* return error */
    }
    if (handle->inited != 1)                                                       /* check handle initialization */
    {
        return 3;                                                                  /* return error */
    }
    
    res = a_veml7700_iic_read(handle, VEML7700_REG_ALS_WH, threshold);             /* read conf */
    if (res != 0)                                                                  /* check error */
    {
        handle->debug_print("veml7700: read als high threshold failed.\n");        /* read als high threshold failed */
        
        return 1;                                                                  /* return error */
    }
    
    return 0;                                                                      /* success return 0 */
}

/**
 * @brief     set als low threshold
 * @param[in] *handle pointer to a veml7700 handle structure
 * @param[in] threshold low threshold
 * @return    status code
 *            - 0 success
 *            - 1 set als low threshold failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t veml7700_set_als_low_threshold(veml7700_handle_t *handle, uint16_t threshold)
{
    uint8_t res;
    
    if (handle == NULL)                                                            /* check handle */
    {
        return 2;                                                                  /* return error */
    }
    if (handle->inited != 1)                                                       /* check handle initialization */
    {
        return 3;                                                                  /* return error */
    }
    
    res = a_veml7700_iic_write(handle, VEML7700_REG_ALS_WL, threshold);            /* write conf */
    if (res != 0)                                                                  /* check error */
    {
        handle->debug_print("veml7700: write als low threshold failed.\n");        /* write als low threshold failed */
        
        return 1;                                                                  /* return error */
    }
    
    return 0;                                                                      /* success return 0 */
}

/**
 * @brief      get als low threshold
 * @param[in]  *handle pointer to a veml7700 handle structure
 * @param[out] *threshold pointer to a low threshold buffer
 * @return     status code
 *             - 0 success
 *             - 1 get als low threshold failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t veml7700_get_als_low_threshold(veml7700_handle_t *handle, uint16_t *threshold)
{
    uint8_t res;
    
    if (handle == NULL)                                                           /* check handle */
    {
        return 2;                                                                 /* return error */
    }
    if (handle->inited != 1)                                                      /* check handle initialization */
    {
        return 3;                                                                 /* return error */
    }
    
    res = a_veml7700_iic_read(handle, VEML7700_REG_ALS_WL, threshold);            /* read conf */
    if (res != 0)                                                                 /* check error */
    {
        handle->debug_print("veml7700: read als low threshold failed.\n");        /* read als low threshold failed */
        
        return 1;                                                                 /* return error */
    }
    
    return 0;                                                                     /* success return 0 */
}

/**
 * @brief     set power saving mode
 * @param[in] *handle pointer to a veml7700 handle structure
 * @param[in] mode power saving mode
 * @return    status code
 *            - 0 success
 *            - 1 set power saving mode failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t veml7700_set_power_saving_mode(veml7700_handle_t *handle, veml7700_power_saving_mode_t mode)
{
    uint8_t res;
    uint16_t prev;
    
    if (handle == NULL)                                                           /* check handle */
    {
        return 2;                                                                 /* return error */
    }
    if (handle->inited != 1)                                                      /* check handle initialization */
    {
        return 3;                                                                 /* return error */
    }
    
    res = a_veml7700_iic_read(handle, VEML7700_REG_POWER_SAVING, &prev);          /* read conf */
    if (res != 0)                                                                 /* check error */
    {
        handle->debug_print("veml7700: read power saving mode failed.\n");        /* read power saving mode failed */
        
        return 1;                                                                 /* return error */
    }
    prev &= ~(3 << 1);                                                            /* clear settings */
    prev |= mode << 1;                                                            /* set mode */
    res = a_veml7700_iic_write(handle, VEML7700_REG_POWER_SAVING, prev);          /* write conf */
    if (res != 0)                                                                 /* check error */
    {
        handle->debug_print("veml7700: write power saving mode failed.\n");       /* write power saving mode failed */
        
        return 1;                                                                 /* return error */
    }
    
    return 0;                                                                     /* success return 0 */
}

/**
 * @brief      get power saving mode
 * @param[in]  *handle pointer to a veml7700 handle structure
 * @param[out] *mode pointer to a power saving mode buffer
 * @return     status code
 *             - 0 success
 *             - 1 get power saving mode failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t veml7700_get_power_saving_mode(veml7700_handle_t *handle, veml7700_power_saving_mode_t *mode)
{
    uint8_t res;
    uint16_t prev;
    
    if (handle == NULL)                                                           /* check handle */
    {
        return 2;                                                                 /* return error */
    }
    if (handle->inited != 1)                                                      /* check handle initialization */
    {
        return 3;                                                                 /* return error */
    }
    
    res = a_veml7700_iic_read(handle, VEML7700_REG_POWER_SAVING, &prev);          /* read conf */
    if (res != 0)                                                                 /* check error */
    {
        handle->debug_print("veml7700: read power saving mode failed.\n");        /* read power saving mode failed */
        
        return 1;                                                                 /* return error */
    }
    *mode = (veml7700_power_saving_mode_t)((prev >> 1) & 0x3);                    /* set mode */
    
    return 0;                                                                     /* success return 0 */
}

/**
 * @brief     enable or disable power saving
 * @param[in] *handle pointer to a veml7700 handle structure
 * @param[in] enable bool value
 * @return    status code
 *            - 0 success
 *            - 1 set power saving failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t veml7700_set_power_saving(veml7700_handle_t *handle, veml7700_bool_t enable)
{
    uint8_t res;
    uint16_t prev;
    
    if (handle == NULL)                                                           /* check handle */
    {
        return 2;                                                                 /* return error */
    }
    if (handle->inited != 1)                                                      /* check handle initialization */
    {
        return 3;                                                                 /* return error */
    }
    
    res = a_veml7700_iic_read(handle, VEML7700_REG_POWER_SAVING, &prev);          /* read conf */
    if (res != 0)                                                                 /* check error */
    {
        handle->debug_print("veml7700: read power saving mode failed.\n");        /* read power saving mode failed */
        
        return 1;                                                                 /* return error */
    }
    prev &= ~(1 << 0);                                                            /* clear settings */
    prev |= enable << 0;                                                          /* set bool */
    res = a_veml7700_iic_write(handle, VEML7700_REG_POWER_SAVING, prev);          /* write conf */
    if (res != 0)                                                                 /* check error */
    {
        handle->debug_print("veml7700: write power saving mode failed.\n");       /* write power saving mode failed */
        
        return 1;                                                                 /* return error */
    }
    
    return 0;                                                                     /* success return 0 */
}

/**
 * @brief      get power saving status
 * @param[in]  *handle pointer to a veml7700 handle structure
 * @param[out] *enable pointer to a bool value buffer
 * @return     status code
 *             - 0 success
 *             - 1 get power saving failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t veml7700_get_power_saving(veml7700_handle_t *handle, veml7700_bool_t *enable)
{
    uint8_t res;
    uint16_t prev;
    
    if (handle == NULL)                                                           /* check handle */
    {
        return 2;                                                                 /* return error */
    }
    if (handle->inited != 1)                                                      /* check handle initialization */
    {
        return 3;                                                                 /* return error */
    }
    
    res = a_veml7700_iic_read(handle, VEML7700_REG_POWER_SAVING, &prev);          /* read conf */
    if (res != 0)                                                                 /* check error */
    {
        handle->debug_print("veml7700: read power saving mode failed.\n");        /* read power saving mode failed */
        
        return 1;                                                                 /* return error */
    }
    *enable = (veml7700_bool_t)((prev >> 0) & 0x01);                              /* set bool */
    
    return 0;                                                                     /* success return 0 */
}

/**
 * @brief      get interrupt status
 * @param[in]  *handle pointer to a veml7700 handle structure
 * @param[out] *low_threshold pointer to a low threshold buffer
 * @param[out] *high_threshold pointer to a high threshold buffer
 * @return     status code
 *             - 0 success
 *             - 1 get interrupt status failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t veml7700_get_interrupt_status(veml7700_handle_t *handle, veml7700_bool_t *low_threshold, veml7700_bool_t *high_threshold)
{
    uint8_t res;
    uint16_t prev;
    
    if (handle == NULL)                                                    /* check handle */
    {
        return 2;                                                          /* return error */
    }
    if (handle->inited != 1)                                               /* check handle initialization */
    {
        return 3;                                                          /* return error */
    }
    
    res = a_veml7700_iic_read(handle, VEML7700_REG_ALS_INT, &prev);        /* read conf */
    if (res != 0)                                                          /* check error */
    {
        handle->debug_print("veml7700: read als int failed.\n");           /* read als int failed */
        
        return 1;                                                          /* return error */
    }
    *low_threshold = (veml7700_bool_t)((prev >> 15) & 0x01);               /* set bool */
    *high_threshold = (veml7700_bool_t)((prev >> 14) & 0x01);              /* set bool */
    
    return 0;                                                              /* success return 0 */
}

/**
 * @brief     initialize the chip
 * @param[in] *handle pointer to a veml7700 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 iic failed
 *            - 2 handle is NULL
 *            - 3 linked functions is NULL
 *            - 4 id is invalid
 * @note      none
 */
uint8_t veml7700_init(veml7700_handle_t *handle)
{
    uint8_t res;
    uint8_t id;
    uint16_t prev;
    
    if (handle == NULL)                                               /* check handle */
    {
        return 2;                                                     /* return error */
    }
    if (handle->debug_print == NULL)                                  /* check debug_print */
    {
        return 3;                                                     /* return error */
    }
    if (handle->iic_init == NULL)                                     /* check iic_init */
    {
        handle->debug_print("veml7700: iic_init is null.\n");         /* iic_init is null */
        
        return 3;                                                     /* return error */
    }
    if (handle->iic_deinit == NULL)                                   /* check iic_deinit */
    {
        handle->debug_print("veml7700: iic_deinit is null.\n");       /* iic_deinit is null */
        
        return 3;                                                     /* return error */
    }
    if (handle->iic_read == NULL)                                     /* check iic_read */
    {
        handle->debug_print("veml7700: iic_read is null.\n");         /* iic_read is null */
        
        return 3;                                                     /* return error */
    }
    if (handle->iic_write == NULL)                                    /* check iic_write */
    {
        handle->debug_print("veml7700: iic_write is null.\n");        /* iic_write is null */
        
        return 3;                                                     /* return error */
    }
    if (handle->delay_ms == NULL)                                     /* check delay_ms */
    {
        handle->debug_print("veml7700: delay_ms is null.\n");         /* delay_ms is null */
        
        return 3;                                                     /* return error */
    }
    
    if (handle->iic_init() != 0)                                      /* iic init */
    {
        handle->debug_print("veml7700: iic init failed.\n");          /* iic init failed */
        
        return 1;                                                     /* return error */
    }
    
    res = a_veml7700_iic_read(handle, VEML7700_REG_ID, &prev);        /* read conf */
    if (res != 0)                                                     /* check error */
    {
        handle->debug_print("veml7700: read id failed.\n");           /* read id failed */
        (void)handle->iic_deinit();                                   /* iid deinit */
        
        return 4;                                                     /* return error */
    }
    id = prev & 0xFF;                                                 /* set id */
    if (id != 0x81)                                                   /* check id */
    {
        handle->debug_print("veml7700: id is invalid.\n");            /* id is invalid */
        (void)handle->iic_deinit();                                   /* iid deinit */
        
        return 4;                                                     /* return error */
    }
    handle->inited = 1;                                               /* flag finish initialization */
    
    return 0;                                                         /* success return 0 */
}

/**
 * @brief     close the chip
 * @param[in] *handle pointer to a veml7700 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 iic deinit failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 power down failed
 * @note      none
 */
uint8_t veml7700_deinit(veml7700_handle_t *handle)
{
    uint8_t res;
    uint16_t prev;
    
    if (handle == NULL)                                                       /* check handle */
    {
        return 2;                                                             /* return error */
    }
    if (handle->inited != 1)                                                  /* check handle initialization */
    {
        return 3;                                                             /* return error */
    }
    
    res = a_veml7700_iic_read(handle, VEML7700_REG_ALS_CONF_0, &prev);        /* read conf */
    if (res != 0)                                                             /* check error */
    {
        handle->debug_print("veml7700: read als conf0 failed.\n");            /* read als conf0 failed */
        
        return 4;                                                             /* return error */
    }
    prev |= 1 << 0;                                                           /* set als shut down */
    res = a_veml7700_iic_write(handle, VEML7700_REG_ALS_CONF_0, prev);        /* write conf */
    if (res != 0)                                                             /* check error */
    {
        handle->debug_print("veml7700: write als conf0 failed.\n");           /* write als conf0 failed */
        
        return 4;                                                             /* return error */
    }
    res = handle->iic_deinit();                                               /* iic deinit */
    if (res != 0)                                                             /* check error */
    {
        handle->debug_print("veml7700: iic deinit failed.\n");                /* iic deinit failed */
        
        return 1;                                                             /* return error */
    }
    handle->inited = 0;                                                       /* flag closed */
    
    return 0;                                                                 /* success return 0 */
}

/**
 * @brief     set auto range
 * @param[in] *handle pointer to a veml7700 handle structure
 * @param[in] enable bool value
 * @return    status code
 *            - 0 success
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t veml7700_set_auto_range(veml7700_handle_t *handle, veml7700_bool_t enable)
{
    if (handle == NULL)                         /* check handle */
    {
        return 2;                               /* return error */
    }
    if (handle->inited != 1)                    /* check handle initialization */
    {
        return 3;                               /* return error */
    }
    handle->auto_mode = (uint8_t)enable;        /* set auto mode */
    
    return 0;                                   /* success return 0 */
}

/**
 * @brief      get auto range
 * @param[in]  *handle pointer to a veml7700 handle structure
 * @param[out] *enable pointer to a bool value buffer
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t veml7700_get_auto_range(veml7700_handle_t *handle, veml7700_bool_t *enable)
{
    if (handle == NULL)                                    /* check handle */
    {
        return 2;                                          /* return error */
    }
    if (handle->inited != 1)                               /* check handle initialization */
    {
        return 3;                                          /* return error */
    }
    *enable = (veml7700_bool_t)(handle->auto_mode);        /* set auto mode */
    
    return 0;                                              /* success return 0 */
}

/**
 * @brief      read white channel
 * @param[in]  *handle pointer to a veml7700 handle structure
 * @param[out] *raw pointer to a raw lux buffer
 * @return     status code
 *             - 0 success
 *             - 1 read white failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t veml7700_read_white(veml7700_handle_t *handle, uint16_t *raw)
{
    uint8_t res;
    
    if (handle == NULL)                                                /* check handle */
    {
        return 2;                                                      /* return error */
    }
    if (handle->inited != 1)                                           /* check handle initialization */
    {
        return 3;                                                      /* return error */
    }
    
    res = a_veml7700_iic_read(handle, VEML7700_REG_WHITE, raw);        /* read conf */
    if (res != 0)                                                      /* check error */
    {
        handle->debug_print("veml7700: read white failed.\n");         /* read white failed */
        
        return 1;                                                      /* return error */
    }
    
    return 0;                                                          /* success return 0 */
}

/**
 * @brief      read als channel
 * @param[in]  *handle pointer to a veml7700 handle structure
 * @param[out] *raw pointer to a raw lux buffer
 * @param[out] *lux pointer to a converted lux buffer
 * @return     status code
 *             - 0 success
 *             - 1 read als failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 calculate failed
 *             - 5 run auto range failed
 * @note       none
 */
uint8_t veml7700_read_als(veml7700_handle_t *handle, uint16_t *raw, double *lux)
{
    uint8_t res;
    
    if (handle == NULL)                                                       /* check handle */
    {
        return 2;                                                             /* return error */
    }
    if (handle->inited != 1)                                                  /* check handle initialization */
    {
        return 3;                                                             /* return error */
    }
    
    res = a_veml7700_iic_read(handle, VEML7700_REG_ALS, raw);                 /* read conf */
    if (res != 0)                                                             /* check error */
    {
        handle->debug_print("veml7700: read als failed.\n");                  /* read als failed */
        
        return 1;                                                             /* return error */
    }
    res = a_calculate(handle, *raw, lux);                                     /* calculate */
    if (res != 0)                                                             /* check error */
    {
        handle->debug_print("veml7700: calculate failed.\n");                 /* calculate failed */
        
        return 4;                                                             /* return error */
    }
    if (handle->auto_mode != 0)                                               /* check auto mode */
    {
        res = a_run_auto_range(handle, *raw, *lux);                           /* run auto range */
        if (res != 0)                                                         /* check error */
        {
            handle->debug_print("veml7700: run auto range failed.\n");        /* run auto range */
            
            return 5;                                                         /* return error */
        }
    }
    
    return 0;                                                                 /* success return 0 */
}

/**
 * @brief     set the chip register
 * @param[in] *handle pointer to a veml7700 handle structure
 * @param[in] reg register address
 * @param[in] data set data
 * @return    status code
 *            - 0 success
 *            - 1 write failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t veml7700_set_reg(veml7700_handle_t *handle, uint8_t reg, uint16_t data)
{
    if (handle == NULL)                                    /* check handle */
    {
        return 2;                                          /* return error */
    }
    if (handle->inited != 1)                               /* check handle initialization */
    {
        return 3;                                          /* return error */
    }
    
    return a_veml7700_iic_write(handle, reg, data);        /* write command */
}

/**
 * @brief      get the chip register
 * @param[in]  *handle pointer to a veml7700 handle structure
 * @param[in]  reg register address
 * @param[out] *data pointer to a data buffer
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t veml7700_get_reg(veml7700_handle_t *handle, uint8_t reg, uint16_t *data)
{
    if (handle == NULL)                                   /* check handle */
    {
        return 2;                                         /* return error */
    }
    if (handle->inited != 1)                              /* check handle initialization */
    {
        return 3;                                         /* return error */
    }
    
    return a_veml7700_iic_read(handle, reg, data);        /* read command */
}

/**
 * @brief      get chip's information
 * @param[out] *info pointer to a veml7700 info structure
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 * @note       none
 */
uint8_t veml7700_info(veml7700_info_t *info)
{
    if (info == NULL)                                               /* check handle */
    {
        return 2;                                                   /* return error */
    }
    
    memset(info, 0, sizeof(veml7700_info_t));                       /* initialize veml7700 info structure */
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
