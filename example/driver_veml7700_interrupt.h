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
 * @file      driver_veml7700_interrupt.h
 * @brief     driver veml7700 interrupt header file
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

#ifndef DRIVER_VEML7700_INTERRUPT_H
#define DRIVER_VEML7700_INTERRUPT_H

#include "driver_veml7700_interface.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
 * @addtogroup veml7700_example_driver
 * @{
 */

/**
 * @brief veml7700 interrupt example default definition
 */
#define VEML7700_INTERRUPT_DEFAULT_ALS_GAIN                    VEML7700_ALS_GAIN_1                        /**< gain 1 */
#define VEML7700_INTERRUPT_DEFAULT_ALS_INTEGRATION_TIME        VEML7700_ALS_INTEGRATION_TIME_400MS        /**< 400ms */
#define VEML7700_INTERRUPT_DEFAULT_ALS_PERSISTENCE             VEML7700_ALS_PERSISTENCE_1                 /**< persistence protect number 1 */
#define VEML7700_INTERRUPT_DEFAULT_POWER_SAVING_MODE           VEML7700_POWER_SAVING_MODE1                /**< mode 1 */
#define VEML7700_INTERRUPT_DEFAULT_POWER_SAVING                VEML7700_BOOL_DISABLE                      /**< disable power mode */

/**
 * @brief     interrupt example init
 * @param[in] low_threshold interrupt low threshold
 * @param[in] high_threshold interrupt high threshold
 * @return    status code
 *            - 0 success
 *            - 1 init failed
 * @note      none
 */
uint8_t veml7700_interrupt_init(uint16_t low_threshold, uint16_t high_threshold);

/**
 * @brief  interrupt example deinit
 * @return status code
 *         - 0 success
 *         - 1 deinit failed
 * @note   none
 */
uint8_t veml7700_interrupt_deinit(void);

/**
 * @brief      interrupt example read
 * @param[out] *lux pointer to a converted lux buffer
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 * @note       none
 */
uint8_t veml7700_interrupt_read(double *lux);

/**
 * @brief      interrupt example read white
 * @param[out] *raw pointer to a raw lux buffer
 * @return     status code
 *             - 0 success
 *             - 1 read white failed
 * @note       none
 */
uint8_t veml7700_interrupt_read_white(uint16_t *raw);

/**
 * @brief      interrupt example get interrupt status
 * @param[out] *low_threshold pointer to a low threshold buffer
 * @param[out] *high_threshold pointer to a high threshold buffer
 * @return     status code
 *             - 0 success
 *             - 1 get interrupt status failed
 * @note       none
 */
uint8_t veml7700_interrupt_get_interrupt_status(veml7700_bool_t *low_threshold, veml7700_bool_t *high_threshold);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif
