[English](/README.md) | [ 简体中文](/README_zh-Hans.md) | [繁體中文](/README_zh-Hant.md) | [日本語](/README_ja.md) | [Deutsch](/README_de.md) | [한국어](/README_ko.md)

<div align=center>
<img src="/doc/image/logo.svg" width="400" height="150"/>
</div>

## LibDriver VEML7700

[![MISRA](https://img.shields.io/badge/misra-compliant-brightgreen.svg)](/misra/README.md) [![API](https://img.shields.io/badge/api-reference-blue.svg)](https://www.libdriver.com/docs/veml7700/index.html) [![License](https://img.shields.io/badge/license-MIT-brightgreen.svg)](/LICENSE)

VEML7700是一款高精度环境光数字16位分辨率传感器，采用微型透明6.8 mm x 2.35 mm x 3.0 mm封装。它包括一个高灵敏度光电二极管、一个低噪声放大器、一个16位A/D转换器，并支持易于使用的I2C总线通信接口。

LibDriver VEML7700是LibDriver推出的VEML7700全功能驱动，该驱动提供数据读取、阈值中断和自动范围切换等功能并且它符合MISRA标准。

### 目录

  - [说明](#说明)
  - [安装](#安装)
  - [使用](#使用)
    - [example basic](#example-basic)
    - [example interrupt](#example-interrupt)
  - [文档](#文档)
  - [贡献](#贡献)
  - [版权](#版权)
  - [联系我们](#联系我们)

### 说明

/src目录包含了LibDriver VEML7700的源文件。

/interface目录包含了LibDriver VEML7700与平台无关的IIC总线模板。

/test目录包含了LibDriver VEML7700驱动测试程序，该程序可以简单的测试芯片必要功能。

/example目录包含了LibDriver VEML7700编程范例。

/doc目录包含了LibDriver VEML7700离线文档。

/datasheet目录包含了VEML7700数据手册。

/project目录包含了常用Linux与单片机开发板的工程样例。所有工程均采用shell脚本作为调试方法，详细内容可参考每个工程里面的README.md。

/misra目录包含了LibDriver MISRA代码扫描结果。

### 安装

参考/interface目录下与平台无关的IIC总线模板，完成指定平台的IIC总线驱动。

将/src目录，您使用平台的接口驱动和您开发的驱动加入工程，如果您想要使用默认的范例驱动，可以将/example目录加入您的工程。

### 使用

您可以参考/example目录下的编程范例完成适合您的驱动，如果您想要使用默认的编程范例，以下是它们的使用方法。

#### example basic

```C
#include "driver_veml7700_basic.h"

uint8_t res;
uint32_t i;
veml7700_bool_t auto_range = VEML7700_BOOL_ENABLE;

/* basic init */
res = veml7700_basic_init(auto_range);
if (res != 0)
{
    return 1;
}

/* delay 1000ms */
veml7700_interface_delay_ms(1000);

...
    
/* loop */
for (i = 0; i < 3; i++)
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
    veml7700_interface_debug_print("%d/%d.\n", i + 1, 3);
    veml7700_interface_debug_print("%.2f lux.\n", lux);
    veml7700_interface_debug_print("%d white raw.\n", raw);

    /* delay 1000ms */
    veml7700_interface_delay_ms(1000);
    
    ...
}

...
    
/* deinit */
veml7700_basic_deinit();

return 0;
```

#### example interrupt

```C
#include "driver_veml7700_interrupt.h"

uint8_t res;
uint32_t i;
uint16_t low_threshold = 1000;
uint16_t high_threshold = 3000;

/* interrupt init */
res = veml7700_interrupt_init(low_threshold, high_threshold);
if (res != 0)
{
    return 1;
}

/* 1000ms */
veml7700_interface_delay_ms(1000);

....
    
/* loop */
for (i = 0; i < 3; i++)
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
    veml7700_interface_debug_print("%d/%d.\n", i + 1, 3);
    veml7700_interface_debug_print("%.2f lux.\n", lux);
    veml7700_interface_debug_print("%d white raw.\n", raw);

    /* delay 1000ms */
    veml7700_interface_delay_ms(1000);
    
    ...
}

...
    
/* deinit */
veml7700_interrupt_deinit();

return 0;
```

### 文档

在线文档: [https://www.libdriver.com/docs/veml7700/index.html](https://www.libdriver.com/docs/veml7700/index.html)。

离线文档: /doc/html/index.html。

### 贡献

请参考CONTRIBUTING.md。

### 版权

版权 (c) 2015 - 现在 LibDriver 版权所有

MIT 许可证（MIT）

特此免费授予任何获得本软件副本和相关文档文件（下称“软件”）的人不受限制地处置该软件的权利，包括不受限制地使用、复制、修改、合并、发布、分发、转授许可和/或出售该软件副本，以及再授权被配发了本软件的人如上的权利，须在下列条件下：

上述版权声明和本许可声明应包含在该软件的所有副本或实质成分中。

本软件是“如此”提供的，没有任何形式的明示或暗示的保证，包括但不限于对适销性、特定用途的适用性和不侵权的保证。在任何情况下，作者或版权持有人都不对任何索赔、损害或其他责任负责，无论这些追责来自合同、侵权或其它行为中，还是产生于、源于或有关于本软件以及本软件的使用或其它处置。

### 联系我们

请联系lishifenging@outlook.com。