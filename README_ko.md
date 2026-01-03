[English](/README.md) | [ 简体中文](/README_zh-Hans.md) | [繁體中文](/README_zh-Hant.md) | [日本語](/README_ja.md) | [Deutsch](/README_de.md) | [한국어](/README_ko.md)

<div align=center>
<img src="/doc/image/logo.svg" width="400" height="150"/>
</div>

## LibDriver SI7021

[![MISRA](https://img.shields.io/badge/misra-compliant-brightgreen.svg)](/misra/README.md) [![API](https://img.shields.io/badge/api-reference-blue.svg)](https://www.libdriver.com/docs/si7021/index.html) [![License](https://img.shields.io/badge/license-MIT-brightgreen.svg)](/LICENSE)

Si7021 I2C 습도 및 온도 센서는 습도 및 온도 센서 소자, 아날로그-디지털 변환기(ADC), 신호 처리, 교정 데이터 및 I2C 인터페이스를 통합한 모놀리식 CMOS 집적 회로입니다. 이 센서는 업계 표준 저유전율(low-k) 폴리머 유전체를 사용하여 습도를 감지하므로 저전력, 저지프트, 저히스테리시스 특성을 갖춘 모놀리식 CMOS 센서 집적 회로이며 장기 안정성이 뛰어납니다. 습도 및 온도 센서는 출고 전에 교정되며, 교정 데이터는 온칩 비휘발성 메모리에 저장됩니다. 따라서 재교정이나 소프트웨어 변경 없이 센서를 완벽하게 호환하여 사용할 수 있습니다. Si7021은 3x3mm DFN 패키지로 제공되며 리플로우 솔더링이 가능합니다. 기존의 3x3mm DFN-6 패키지 습도/온도 센서를 하드웨어 및 소프트웨어 호환 플러그 앤 플레이 방식으로 업그레이드하여 더욱 넓은 범위의 정확한 감지와 낮은 전력 소비를 제공합니다. 컴팩트한 디자인의 옵션 사양인 공장 장착 커버는 조립 과정(예: 리플로우 솔더링) 및 제품 수명 기간 동안 액체(소수성/소유성) 및 미립자 유입으로부터 센서를 보호합니다. Si7021은 습도, 이슬점 및 온도를 측정하는 데 이상적인 정확하고 저전력의 공장 교정 디지털 솔루션으로, HVAC/냉동, 자산 추적, 산업 및 소비자 플랫폼 등 다양한 분야에 적용할 수 있습니다.

LibDriver SI7021은 LibDriver에서 출시한 SI7021의 전체 기능 드라이버입니다. 온도 및 상대 습도를 읽는 기능을 제공합니다. LibDriver는 MISRA를 준수합니다.

### 콘텐츠

  - [설명](#설명)
  - [설치](#설치)
  - [사용](#사용)
    - [example basic](#example-basic)
  - [문서](#문서)
  - [기고](#기고)
  - [저작권](#저작권)
  - [문의하기](#문의하기)

### 설명

/src 디렉토리에는 LibDriver SI7021의 소스 파일이 포함되어 있습니다.

/interface 디렉토리에는 LibDriver SI7021용 플랫폼 독립적인 IIC버스 템플릿이 포함되어 있습니다.

/test 디렉토리에는 LibDriver SI7021드라이버 테스트 프로그램이 포함되어 있어 칩의 필요한 기능을 간단히 테스트할 수 있습니다.

/example 디렉토리에는 LibDriver SI7021프로그래밍 예제가 포함되어 있습니다.

/doc 디렉토리에는 LibDriver SI7021오프라인 문서가 포함되어 있습니다.

/datasheet 디렉토리에는 SI7021데이터시트가 있습니다.

/project 디렉토리에는 일반적으로 사용되는 Linux 및 마이크로컨트롤러 개발 보드의 프로젝트 샘플이 포함되어 있습니다. 모든 프로젝트는 디버깅 방법으로 셸 스크립트를 사용하며, 자세한 내용은 각 프로젝트의 README.md를 참조하십시오.

/misra 에는 LibDriver misra 코드 검색 결과가 포함됩니다.

### 설치

/interface 디렉토리에서 플랫폼 독립적인 IIC버스 템플릿을 참조하여 지정된 플랫폼에 대한 IIC버스 드라이버를 완성하십시오.

/src 디렉터리, 플랫폼용 인터페이스 드라이버 및 자체 드라이버를 프로젝트에 추가합니다. 기본 예제 드라이버를 사용하려면 /example 디렉터리를 프로젝트에 추가합니다.

### 사용

/example 디렉터리의 예제를 참조하여 자신만의 드라이버를 완성할 수 있습니다. 기본 프로그래밍 예제를 사용하려는 경우 사용 방법은 다음과 같습니다.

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

### 문서

온라인 문서: [https://www.libdriver.com/docs/si7021/index.html](https://www.libdriver.com/docs/si7021/index.html).

오프라인 문서: /doc/html/index.html.

### 기고

CONTRIBUTING.md 를 참조하십시오.

### 저작권

저작권 (c) 2015 - 지금 LibDriver 판권 소유

MIT 라이선스(MIT)

이 소프트웨어 및 관련 문서 파일("소프트웨어")의 사본을 얻은 모든 사람은 이에 따라 무제한 사용, 복제, 수정, 통합, 출판, 배포, 2차 라이선스를 포함하여 소프트웨어를 처분할 수 있는 권리가 부여됩니다. 소프트웨어의 사본에 대한 라이선스 및/또는 판매, 그리고 소프트웨어가 위와 같이 배포된 사람의 권리에 대한 2차 라이선스는 다음 조건에 따릅니다.

위의 저작권 표시 및 이 허가 표시는 이 소프트웨어의 모든 사본 또는 내용에 포함됩니다.

이 소프트웨어는 상품성, 특정 목적에의 적합성 및 비침해에 대한 보증을 포함하되 이에 국한되지 않는 어떠한 종류의 명시적 또는 묵시적 보증 없이 "있는 그대로" 제공됩니다. 어떤 경우에도 저자 또는 저작권 소유자는 계약, 불법 행위 또는 기타 방식에 관계없이 소프트웨어 및 기타 소프트웨어 사용으로 인해 발생하거나 이와 관련하여 발생하는 청구, 손해 또는 기타 책임에 대해 책임을 지지 않습니다.

### 문의하기

연락주세요lishifenging@outlook.com.