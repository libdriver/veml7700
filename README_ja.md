[English](/README.md) | [ 简体中文](/README_zh-Hans.md) | [繁體中文](/README_zh-Hant.md) | [日本語](/README_ja.md) | [Deutsch](/README_de.md) | [한국어](/README_ko.md)

<div align=center>
<img src="/doc/image/logo.svg" width="400" height="150"/>
</div>

## LibDriver VEML7700

[![MISRA](https://img.shields.io/badge/misra-compliant-brightgreen.svg)](/misra/README.md) [![API](https://img.shields.io/badge/api-reference-blue.svg)](https://www.libdriver.com/docs/veml7700/index.html) [![License](https://img.shields.io/badge/license-MIT-brightgreen.svg)](/LICENSE)

VEML7700は、6.8mm x 2.35mm x 3.0mmの小型透明パッケージに収められた、高精度16ビット分解能の周囲光デジタルセンサーです。高感度フォトダイオード、低ノイズアンプ、16ビットA/Dコンバータを搭載し、使いやすいI2Cバス通信インターフェースをサポートしています。

LibDriver VEML7700は、LibDriverがリリースしたVEML7700用のフル機能ドライバです。データ読み取り、割り込みしきい値、自動範囲設定などの追加機能を提供します。LibDriverはMISRAに準拠しています。

### 目次

  - [説明](#説明)
  - [インストール](#インストール)
  - [使用](#使用)
    - [example basic](#example-basic)
    - [example interrupt](#example-interrupt)
  - [ドキュメント](#ドキュメント)
  - [貢献](#貢献)
  - [著作権](#著作権)
  - [連絡して](#連絡して)

### 説明

/ srcディレクトリには、LibDriver VEML7700のソースファイルが含まれています。

/ interfaceディレクトリには、LibDriver VEML7700用のプラットフォームに依存しないIICバステンプレートが含まれています。

/ testディレクトリには、チップの必要な機能を簡単にテストできるLibDriver VEML7700ドライバーテストプログラムが含まれています。

/ exampleディレクトリには、LibDriver VEML7700プログラミング例が含まれています。

/ docディレクトリには、LibDriver VEML7700オフラインドキュメントが含まれています。

/ datasheetディレクトリには、VEML7700データシートが含まれています。

/ projectディレクトリには、一般的に使用されるLinuxおよびマイクロコントローラー開発ボードのプロジェクトサンプルが含まれています。 すべてのプロジェクトは、デバッグ方法としてシェルスクリプトを使用しています。詳細については、各プロジェクトのREADME.mdを参照してください。

/ misraはLibDriver misraコードスキャン結果を含む。

### インストール

/ interfaceディレクトリにあるプラットフォームに依存しないIICバステンプレートを参照して、指定したプラットフォームのIICバスドライバを完成させます。

/src ディレクトリ、プラットフォームのインターフェイス ドライバー、および独自のドライバーをプロジェクトに追加します。デフォルトのサンプル ドライバーを使用する場合は、/example ディレクトリをプロジェクトに追加します。

### 使用

/example ディレクトリ内のサンプルを参照して、独自のドライバーを完成させることができます。 デフォルトのプログラミング例を使用したい場合の使用方法は次のとおりです。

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

```c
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

### ドキュメント

オンラインドキュメント: [https://www.libdriver.com/docs/veml7700/index.html](https://www.libdriver.com/docs/veml7700/index.html)。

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