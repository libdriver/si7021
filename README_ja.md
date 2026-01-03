[English](/README.md) | [ 简体中文](/README_zh-Hans.md) | [繁體中文](/README_zh-Hant.md) | [日本語](/README_ja.md) | [Deutsch](/README_de.md) | [한국어](/README_ko.md)

<div align=center>
<img src="/doc/image/logo.svg" width="400" height="150"/>
</div>

## LibDriver SI7021

[![MISRA](https://img.shields.io/badge/misra-compliant-brightgreen.svg)](/misra/README.md) [![API](https://img.shields.io/badge/api-reference-blue.svg)](https://www.libdriver.com/docs/si7021/index.html) [![License](https://img.shields.io/badge/license-MIT-brightgreen.svg)](/LICENSE)

Si7021 I2C湿度温度センサーは、湿度および温度センサー素子、アナログ-デジタルコンバータ、信号処理、キャリブレーションデータ、およびI2Cインターフェースを統合したモノリシックCMOS集積回路です。このセンサーは、湿度検知に業界標準の低誘電率ポリマー誘電体を使用することで、優れた長期安定性を備えた低消費電力、低ドリフト、低ヒステリシスのモノリシックCMOSセンサー集積回路を実現しています。湿度および温度センサーは工場出荷前にキャリブレーションされ、キャリブレーションデータはオンチップの不揮発性メモリに保存されます。これにより、再キャリブレーションやソフトウェアの変更を必要とせず、センサーの完全な互換性が保証されます。Si7021は3x3 mmのDFNパッケージに収められており、リフローはんだ付けが可能です。既存の3x3 mmのDFN-6パッケージの湿度/温度センサーをハードウェアとソフトウェアの互換性を持つプラグアンドプレイ方式でアップグレードでき、より広範囲の高精度な検知と低消費電力を実現します。オプションのコンパクトな工場製取り付けカバーは、組み立て時（リフローはんだ付けなど）および製品寿命全体を通して、液体（疎水性／疎油性）および微粒子の侵入からセンサーを保護します。Si7021は、湿度、露点、温度の測定に最適な、高精度で低消費電力、工場で校正済みのデジタルソリューションを提供します。HVAC/冷蔵、資産追跡、産業用および民生用プラットフォームなど、幅広い用途に対応します。

LibDriver SI7021 は、LibDriver によって起動される SI7021 のフル機能ドライバーです。温度と相対湿度を読み取る機能を提供します。 LibDriver は MISRA 準拠です。

### 目次

  - [説明](#説明)
  - [インストール](#インストール)
  - [使用](#使用)
    - [example basic](#example-basic)
  - [ドキュメント](#ドキュメント)
  - [貢献](#貢献)
  - [著作権](#著作権)
  - [連絡して](#連絡して)

### 説明

/ srcディレクトリには、LibDriver SI7021のソースファイルが含まれています。

/ interfaceディレクトリには、LibDriver SI7021用のプラットフォームに依存しないIICバステンプレートが含まれています。

/ testディレクトリには、チップの必要な機能を簡単にテストできるLibDriver SI7021ドライバーテストプログラムが含まれています。

/ exampleディレクトリには、LibDriver SI7021プログラミング例が含まれています。

/ docディレクトリには、LibDriver SI7021オフラインドキュメントが含まれています。

/ datasheetディレクトリには、SI7021データシートが含まれています。

/ projectディレクトリには、一般的に使用されるLinuxおよびマイクロコントローラー開発ボードのプロジェクトサンプルが含まれています。 すべてのプロジェクトは、デバッグ方法としてシェルスクリプトを使用しています。詳細については、各プロジェクトのREADME.mdを参照してください。

/ misraはLibDriver misraコードスキャン結果を含む。

### インストール

/ interfaceディレクトリにあるプラットフォームに依存しないIICバステンプレートを参照して、指定したプラットフォームのIICバスドライバを完成させます。

/src ディレクトリ、プラットフォームのインターフェイス ドライバー、および独自のドライバーをプロジェクトに追加します。デフォルトのサンプル ドライバーを使用する場合は、/example ディレクトリをプロジェクトに追加します。

### 使用

/example ディレクトリ内のサンプルを参照して、独自のドライバーを完成させることができます。 デフォルトのプログラミング例を使用したい場合の使用方法は次のとおりです。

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

### ドキュメント

オンラインドキュメント: [https://www.libdriver.com/docs/si7021/index.html](https://www.libdriver.com/docs/si7021/index.html)。

オフラインドキュメント: /doc/html/index.html。

### 貢献

CONTRIBUTING.mdを参照してください。

### 著作権

著作権（c）2015-今 LibDriver 全著作権所有

MITライセンス（MIT）

このソフトウェアおよび関連するドキュメントファイル（「ソフトウェア」）のコピーを取得した人は、無制限の使用、複製、変更、組み込み、公開、配布、サブライセンスを含む、ソフトウェアを処分する権利を制限なく付与されます。ソフトウェアのライセンスおよび/またはコピーの販売、および上記のようにソフトウェアが配布された人の権利のサブライセンスは、次の条件に従うものとします。

上記の著作権表示およびこの許可通知は、このソフトウェアのすべてのコピーまたは実体に含まれるものとします。

このソフトウェアは「現状有姿」で提供され、商品性、特定目的への適合性、および非侵害の保証を含むがこれらに限定されない、明示または黙示を問わず、いかなる種類の保証もありません。 いかなる場合も、作者または著作権所有者は、契約、不法行為、またはその他の方法で、本ソフトウェアおよび本ソフトウェアの使用またはその他の廃棄に起因または関連して、請求、損害、またはその他の責任を負わないものとします。

### 連絡して

お問い合わせくださいlishifenging@outlook.com。