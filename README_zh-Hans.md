[English](/README.md) | [ 简体中文](/README_zh-Hans.md) | [繁體中文](/README_zh-Hant.md) | [日本語](/README_ja.md) | [Deutsch](/README_de.md) | [한국어](/README_ko.md)

<div align=center>
<img src="/doc/image/logo.svg" width="400" height="150"/>
</div>

## LibDriver SI7021

[![MISRA](https://img.shields.io/badge/misra-compliant-brightgreen.svg)](/misra/README.md) [![API](https://img.shields.io/badge/api-reference-blue.svg)](https://www.libdriver.com/docs/si7021/index.html) [![License](https://img.shields.io/badge/license-MIT-brightgreen.svg)](/LICENSE)

Si7021 I2C湿度和温度传感器是一款单片CMOS集成电路，集成了湿度和温度传感器元件、模数转换器、信号处理、校准数据以及I2C接口。该传感器采用行业标准的低K聚合物电介质进行湿度感应，从而构建出低功耗、低漂移和低滞后、具有优异长期稳定性的单片CMOS传感器集成电路。湿度和温度传感器在出厂前经过校准，校准数据存储在片上非易失性存储器中。这确保了传感器具有完全的可互换性，无需重新校准或更改软件。Si7021采用3x3毫米DFN封装，可回流焊接。它可作为3x3毫米DFN-6封装中现有RH/温度传感器的硬件和软件兼容的即插即用升级版，具有更宽范围的精确感应和更低的功耗。可选的出厂安装盖板设计紧凑，方便在组装（如回流焊接）过程中以及产品整个使用寿命期间保护传感器，可防液体（疏水/疏油）和颗粒物侵入。Si7021提供了一种准确、低功耗、出厂校准的数字解决方案，非常适合用于测量湿度、露点和温度，应用范围涵盖暖通空调/制冷、资产跟踪以及工业和消费平台等领域。

LibDriver SI7021是LibDriver推出的SI7021全功能驱动，该驱动提供温度、相对湿度读取的功能并且它符合MISRA标准。

### 目录

  - [说明](#说明)
  - [安装](#安装)
  - [使用](#使用)
    - [example basic](#example-basic)
  - [文档](#文档)
  - [贡献](#贡献)
  - [版权](#版权)
  - [联系我们](#联系我们)

### 说明

/src目录包含了LibDriver SI7021的源文件。

/interface目录包含了LibDriver SI7021与平台无关的IIC总线模板。

/test目录包含了LibDriver SI7021驱动测试程序，该程序可以简单的测试芯片必要功能。

/example目录包含了LibDriver SI7021编程范例。

/doc目录包含了LibDriver SI7021离线文档。

/datasheet目录包含了SI7021数据手册。

/project目录包含了常用Linux与单片机开发板的工程样例。所有工程均采用shell脚本作为调试方法，详细内容可参考每个工程里面的README.md。

/misra目录包含了LibDriver MISRA代码扫描结果。

### 安装

参考/interface目录下与平台无关的IIC总线模板，完成指定平台的IIC总线驱动。

将/src目录，您使用平台的接口驱动和您开发的驱动加入工程，如果您想要使用默认的范例驱动，可以将/example目录加入您的工程。

### 使用

您可以参考/example目录下的编程范例完成适合您的驱动，如果您想要使用默认的编程范例，以下是它们的使用方法。

#### example basic

```C
#include "driver_si7021_basic.h"

uint8_t res;
uint32_t i;
float temperature;
float humidity;

/* basic init */
res = si7021_basic_init();
if (res != 0)
{
    return 1;
}

...
    
/* loop */
for (i = 0; i < times; i++)
{
    /* delay 2000ms */
    si7021_interface_delay_ms(2000);

    /* read data */
    res = si7021_basic_read((float *)&temperature, (float *)&humidity);
    if (res != 0)
    {
        (void)si7021_basic_deinit();

        return 1;
    }

    /* output */
    si7021_interface_debug_print("si7021: %d/%d.\n", (uint32_t)(i + 1), (uint32_t)times);
    si7021_interface_debug_print("si7021: temperature is %0.2fC.\n", temperature);
    si7021_interface_debug_print("si7021: humidity is %0.2f%%.\n", humidity); 
    
    ...
}

...
    
/* deinit */
(void)si7021_basic_deinit();

return 0;
```

### 文档

在线文档: [https://www.libdriver.com/docs/si7021/index.html](https://www.libdriver.com/docs/si7021/index.html)。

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