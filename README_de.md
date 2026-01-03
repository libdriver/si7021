[English](/README.md) | [ 简体中文](/README_zh-Hans.md) | [繁體中文](/README_zh-Hant.md) | [日本語](/README_ja.md) | [Deutsch](/README_de.md) | [한국어](/README_ko.md)

<div align=center>
<img src="/doc/image/logo.svg" width="400" height="150"/>
</div>

## LibDriver SI7021
[![MISRA](https://img.shields.io/badge/misra-compliant-brightgreen.svg)](/misra/README.md) [![API](https://img.shields.io/badge/api-reference-blue.svg)](https://www.libdriver.com/docs/si7021/index.html) [![License](https://img.shields.io/badge/license-MIT-brightgreen.svg)](/LICENSE) 

Der Si7021 I2C-Feuchte- und Temperatursensor ist ein monolithischer CMOS-IC, der Feuchtigkeits- und Temperatursensorelemente, einen Analog-Digital-Wandler, Signalverarbeitung, Kalibrierdaten und eine I2C-Schnittstelle integriert. Dieser Sensor verwendet ein branchenübliches Low-k-Polymer-Dielektrikum zur Feuchtigkeitsmessung. Das Ergebnis ist ein energiesparender, driftarmer und hysteresearmer monolithischer CMOS-Sensor-IC mit exzellenter Langzeitstabilität. Der Sensor wird vor Auslieferung kalibriert, und die Kalibrierdaten werden im On-Chip-Speicher gespeichert. Dies gewährleistet die vollständige Austauschbarkeit des Sensors ohne erneute Kalibrierung oder Softwareänderungen. Der Si7021 ist in einem 3x3 mm DFN-Gehäuse untergebracht und reflowlötbar. Er dient als hardware- und softwarekompatibles Plug-and-Play-Upgrade für bestehende RH/Temperatursensoren im 3x3 mm DFN-6-Gehäuse und bietet einen größeren Messbereich mit präziser Erfassung bei gleichzeitig geringerem Stromverbrauch. Eine optionale, kompakte Werksmontageabdeckung schützt den Sensor während der Montage (z. B. beim Reflow-Löten) und über die gesamte Lebensdauer des Produkts vor dem Eindringen von Flüssigkeiten (hydrophob/oleophob) und Partikeln. Der Si7021 bietet eine präzise, energiesparende und werkskalibrierte digitale Lösung, ideal zur Messung von Luftfeuchtigkeit, Taupunkt und Temperatur. Seine Anwendungsbereiche reichen von HLK/Kältetechnik über Anlagenverfolgung bis hin zu industriellen und Konsumgüterplattformen.

LibDriver SI7021 ist der Treiber mit vollem Funktionsumfang von SI7021, der von LibDriver gestartet wurde. Er bietet die Funktion zum Lesen von Temperatur und relativer Luftfeuchtigkeit. LibDriver ist MISRA-konform.

### Inhaltsverzeichnis

  - [Anweisung](#Anweisung)
  - [Installieren](#Installieren)
  - [Nutzung](#Nutzung)
    - [example basic](#example-basic)
  - [Dokument](#Dokument)
  - [Beitrag](#Beitrag)
  - [Lizenz](#Lizenz)
  - [Kontaktieren Sie uns](#Kontaktieren-Sie-uns)

### Anweisung

/src enthält LibDriver SI7021-Quelldateien.

/interface enthält die plattformunabhängige Vorlage LibDriver SI7021 IIC.

/test enthält den Testcode des LibDriver SI7021-Treibers und dieser Code kann die erforderliche Funktion des Chips einfach testen.

/example enthält LibDriver SI7021-Beispielcode.

/doc enthält das LibDriver SI7021-Offlinedokument.

/Datenblatt enthält SI7021-Datenblatt.

/project enthält den allgemeinen Beispielcode für Linux- und MCU-Entwicklungsboards. Alle Projekte verwenden das Shell-Skript, um den Treiber zu debuggen, und die detaillierten Anweisungen finden Sie in der README.md jedes Projekts.

/misra enthält die Ergebnisse des LibDriver MISRA Code Scans.

### Installieren

Verweisen Sie auf eine plattformunabhängige IIC-Schnittstellenvorlage und stellen Sie Ihren Plattform-IIC-Treiber fertig.

Fügen Sie das Verzeichnis /src, den Schnittstellentreiber für Ihre Plattform und Ihre eigenen Treiber zu Ihrem Projekt hinzu. Wenn Sie die Standardbeispieltreiber verwenden möchten, fügen Sie das Verzeichnis /example zu Ihrem Projekt hinzu.

### Nutzung

Sie können auf die Beispiele im Verzeichnis /example zurückgreifen, um Ihren eigenen Treiber zu vervollständigen. Wenn Sie die Standardprogrammierbeispiele verwenden möchten, erfahren Sie hier, wie Sie diese verwenden.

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

### Dokument

Online-Dokumente: [https://www.libdriver.com/docs/si7021/index.html](https://www.libdriver.com/docs/si7021/index.html).

Offline-Dokumente: /doc/html/index.html.

### Beitrag

Bitte beachten Sie CONTRIBUTING.md.

### Lizenz

Urheberrechte © (c) 2015 - Gegenwart LibDriver Alle Rechte vorbehalten



Die MIT-Lizenz (MIT)



Hiermit wird jeder Person kostenlos die Erlaubnis erteilt, eine Kopie zu erhalten

dieser Software und zugehörigen Dokumentationsdateien (die „Software“) zu behandeln

in der Software ohne Einschränkung, einschließlich, aber nicht beschränkt auf die Rechte

zu verwenden, zu kopieren, zu modifizieren, zusammenzuführen, zu veröffentlichen, zu verteilen, unterzulizenzieren und/oder zu verkaufen

Kopien der Software und Personen, denen die Software gehört, zu gestatten

dazu eingerichtet werden, unter folgenden Bedingungen:



Der obige Urheberrechtshinweis und dieser Genehmigungshinweis müssen in allen enthalten sein

Kopien oder wesentliche Teile der Software.



DIE SOFTWARE WIRD "WIE BESEHEN" BEREITGESTELLT, OHNE JEGLICHE GEWÄHRLEISTUNG, AUSDRÜCKLICH ODER

STILLSCHWEIGEND, EINSCHLIESSLICH, ABER NICHT BESCHRÄNKT AUF DIE GEWÄHRLEISTUNG DER MARKTGÄNGIGKEIT,

EIGNUNG FÜR EINEN BESTIMMTEN ZWECK UND NICHTVERLETZUNG VON RECHTEN DRITTER. IN KEINEM FALL DARF DAS

AUTOREN ODER URHEBERRECHTSINHABER HAFTEN FÜR JEGLICHE ANSPRÜCHE, SCHÄDEN ODER ANDERE

HAFTUNG, OB AUS VERTRAG, DELIKT ODER ANDERWEITIG, ENTSTEHEND AUS,

AUS ODER IM ZUSAMMENHANG MIT DER SOFTWARE ODER DER VERWENDUNG ODER ANDEREN HANDLUNGEN MIT DER

SOFTWARE.

### Kontaktieren Sie uns

Bitte senden Sie eine E-Mail an lishifenging@outlook.com.