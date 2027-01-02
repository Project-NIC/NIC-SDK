<div align="center">

<img src="pictures/NIC-SDK.jpg" width="600" alt="SDK"/>

★ N.I.C. ★

# NIC-SDK

[English](README.md) · **Čeština** · [Русский](README.ru.md)

**Sdílené knihovny, formáty a nástroje Project-NIC** — jedno místo pro to, co používá víc než
jeden projekt, aby se to napsalo jednou a nikdy nekopírovalo: každý projekt si vezme verzi a
pevně ji drží.

[![License: MIT](https://img.shields.io/badge/License-MIT-red.svg)](https://opensource.org/licenses/MIT)
![Version: 0.5.5 — concept](https://img.shields.io/badge/version-0.5.5%20concept-blue.svg)

</div>

> ⚠️ **Koncept 0.5.5:** formáty, jejich knihovny a nástroje jsou napsané a testy na počítači drží
> C a Python jeden proti druhému; moduly pro Nordic nRF54 a nPM1300 jsou sestavené jen pro
> jednotku a na hardwaru neběžely.

## Co to je

Knihovny, formáty a nástroje, které používá víc než jeden projekt: formáty záznamu MUF a MLF,
kodek NRC, boot log, exporty do CSV, GPX, miniSEED a IAGA-2002, čtečka pro stránku v prohlížeči,
průzkumník souborů VMFE a moduly pro jednotku na Nordic nRF54 a nPM1300. SDK nejmenuje žádný
projekt; každý projekt si vezme verzi a pevně ji drží.

## Víte to?

Formáty jsou mladé, takže je odpověď ještě může změnit. Stačí jedna věta. GitHub chce účet, e-mail
ne.

- **Ukládáte data z malého zařízení na kartu?** V jakém formátu a co vás na něm štve?
  → [odpovědět na GitHubu](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20Ukl%C3%A1d%C3%A1te%20data%20z%20mal%C3%A9ho%20za%C5%99%C3%ADzen%C3%AD%20na%20kartu%3F&body=Ukl%C3%A1d%C3%A1te%20data%20z%20mal%C3%A9ho%20za%C5%99%C3%ADzen%C3%AD%20na%20kartu%3F%20V%20jak%C3%A9m%20form%C3%A1tu%20a%20co%20v%C3%A1s%20na%20n%C4%9Bm%20%C5%A1tve%3F%0A%0AOdpov%C4%9B%C4%8F%3A%20) · [e-mailem](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20Ukl%C3%A1d%C3%A1te%20data%20z%20mal%C3%A9ho%20za%C5%99%C3%ADzen%C3%AD%20na%20kartu%3F&body=Ukl%C3%A1d%C3%A1te%20data%20z%20mal%C3%A9ho%20za%C5%99%C3%ADzen%C3%AD%20na%20kartu%3F%20V%20jak%C3%A9m%20form%C3%A1tu%20a%20co%20v%C3%A1s%20na%20n%C4%9Bm%20%C5%A1tve%3F%0A%0AOdpov%C4%9B%C4%8F%3A%20)
- **Otevíráte naměřená data v jiném programu?** Který převod vám chybí: ULog, EDF, C3D, nebo něco
  jiného?
  → [odpovědět na GitHubu](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20Otev%C3%ADr%C3%A1te%20nam%C4%9B%C5%99en%C3%A1%20data%20v%20jin%C3%A9m%20programu%3F&body=Otev%C3%ADr%C3%A1te%20nam%C4%9B%C5%99en%C3%A1%20data%20v%20jin%C3%A9m%20programu%3F%20Kter%C3%BD%20p%C5%99evod%20v%C3%A1m%20chyb%C3%AD%3A%20ULog%2C%20EDF%2C%20C3D%2C%20nebo%20n%C4%9Bco%20jin%C3%A9ho%3F%0A%0AOdpov%C4%9B%C4%8F%3A%20) · [e-mailem](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20Otev%C3%ADr%C3%A1te%20nam%C4%9B%C5%99en%C3%A1%20data%20v%20jin%C3%A9m%20programu%3F&body=Otev%C3%ADr%C3%A1te%20nam%C4%9B%C5%99en%C3%A1%20data%20v%20jin%C3%A9m%20programu%3F%20Kter%C3%BD%20p%C5%99evod%20v%C3%A1m%20chyb%C3%AD%3A%20ULog%2C%20EDF%2C%20C3D%2C%20nebo%20n%C4%9Bco%20jin%C3%A9ho%3F%0A%0AOdpov%C4%9B%C4%8F%3A%20)
- **Máte dlouhou řadu měření?** Můžeme na ní vyzkoušet svou bezeztrátovou kompresi?
  → [odpovědět na GitHubu](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20M%C3%A1te%20dlouhou%20%C5%99adu%20m%C4%9B%C5%99en%C3%AD%3F&body=M%C3%A1te%20dlouhou%20%C5%99adu%20m%C4%9B%C5%99en%C3%AD%3F%20M%C5%AF%C5%BEeme%20na%20n%C3%AD%20vyzkou%C5%A1et%20svou%20bezeztr%C3%A1tovou%20kompresi%3F%0A%0AOdpov%C4%9B%C4%8F%3A%20) · [e-mailem](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20M%C3%A1te%20dlouhou%20%C5%99adu%20m%C4%9B%C5%99en%C3%AD%3F&body=M%C3%A1te%20dlouhou%20%C5%99adu%20m%C4%9B%C5%99en%C3%AD%3F%20M%C5%AF%C5%BEeme%20na%20n%C3%AD%20vyzkou%C5%A1et%20svou%20bezeztr%C3%A1tovou%20kompresi%3F%0A%0AOdpov%C4%9B%C4%8F%3A%20)

<details>
<summary><b>Další otázky</b></summary>

- **Přišli jste o data, když vypadlo napájení?** Co z karty ještě šlo přečíst?
  → [odpovědět na GitHubu](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20P%C5%99i%C5%A1li%20jste%20o%20data%2C%20kdy%C5%BE%20vypadlo%20nap%C3%A1jen%C3%AD%3F&body=P%C5%99i%C5%A1li%20jste%20o%20data%2C%20kdy%C5%BE%20vypadlo%20nap%C3%A1jen%C3%AD%3F%20Co%20z%20karty%20je%C5%A1t%C4%9B%20%C5%A1lo%20p%C5%99e%C4%8D%C3%ADst%3F%0A%0AOdpov%C4%9B%C4%8F%3A%20) · [e-mailem](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20P%C5%99i%C5%A1li%20jste%20o%20data%2C%20kdy%C5%BE%20vypadlo%20nap%C3%A1jen%C3%AD%3F&body=P%C5%99i%C5%A1li%20jste%20o%20data%2C%20kdy%C5%BE%20vypadlo%20nap%C3%A1jen%C3%AD%3F%20Co%20z%20karty%20je%C5%A1t%C4%9B%20%C5%A1lo%20p%C5%99e%C4%8D%C3%ADst%3F%0A%0AOdpov%C4%9B%C4%8F%3A%20)
- **Otevřeli jste po letech stará data?** Který údaj v souboru chyběl?
  → [odpovědět na GitHubu](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20Otev%C5%99eli%20jste%20po%20letech%20star%C3%A1%20data%3F&body=Otev%C5%99eli%20jste%20po%20letech%20star%C3%A1%20data%3F%20Kter%C3%BD%20%C3%BAdaj%20v%20souboru%20chyb%C4%9Bl%3F%0A%0AOdpov%C4%9B%C4%8F%3A%20) · [e-mailem](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20Otev%C5%99eli%20jste%20po%20letech%20star%C3%A1%20data%3F&body=Otev%C5%99eli%20jste%20po%20letech%20star%C3%A1%20data%3F%20Kter%C3%BD%20%C3%BAdaj%20v%20souboru%20chyb%C4%9Bl%3F%0A%0AOdpov%C4%9B%C4%8F%3A%20)
- **Čtete naměřená data vlastním programem?** V jakém jazyce? Máme C a Python.
  → [odpovědět na GitHubu](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20%C4%8Ctete%20nam%C4%9B%C5%99en%C3%A1%20data%20vlastn%C3%ADm%20programem%3F&body=%C4%8Ctete%20nam%C4%9B%C5%99en%C3%A1%20data%20vlastn%C3%ADm%20programem%3F%20V%20jak%C3%A9m%20jazyce%3F%20M%C3%A1me%20C%20a%20Python.%0A%0AOdpov%C4%9B%C4%8F%3A%20) · [e-mailem](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20%C4%8Ctete%20nam%C4%9B%C5%99en%C3%A1%20data%20vlastn%C3%ADm%20programem%3F&body=%C4%8Ctete%20nam%C4%9B%C5%99en%C3%A1%20data%20vlastn%C3%ADm%20programem%3F%20V%20jak%C3%A9m%20jazyce%3F%20M%C3%A1me%20C%20a%20Python.%0A%0AOdpov%C4%9B%C4%8F%3A%20)
- **Prohlížíte si dlouhé záznamy?** Co chcete po otevření souboru vidět jako první?
  → [odpovědět na GitHubu](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20Prohl%C3%AD%C5%BE%C3%ADte%20si%20dlouh%C3%A9%20z%C3%A1znamy%3F&body=Prohl%C3%AD%C5%BE%C3%ADte%20si%20dlouh%C3%A9%20z%C3%A1znamy%3F%20Co%20chcete%20po%20otev%C5%99en%C3%AD%20souboru%20vid%C4%9Bt%20jako%20prvn%C3%AD%3F%0A%0AOdpov%C4%9B%C4%8F%3A%20) · [e-mailem](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20Prohl%C3%AD%C5%BE%C3%ADte%20si%20dlouh%C3%A9%20z%C3%A1znamy%3F&body=Prohl%C3%AD%C5%BE%C3%ADte%20si%20dlouh%C3%A9%20z%C3%A1znamy%3F%20Co%20chcete%20po%20otev%C5%99en%C3%AD%20souboru%20vid%C4%9Bt%20jako%20prvn%C3%AD%3F%0A%0AOdpov%C4%9B%C4%8F%3A%20)
- **Předáváte data ve formátu miniSEED nebo IAGA-2002?** Kvůli čemu vám je archiv vrátil?
  → [odpovědět na GitHubu](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20P%C5%99ed%C3%A1v%C3%A1te%20data%20ve%20form%C3%A1tu%20miniSEED%20nebo%20IAGA-2002%3F&body=P%C5%99ed%C3%A1v%C3%A1te%20data%20ve%20form%C3%A1tu%20miniSEED%20nebo%20IAGA-2002%3F%20Kv%C5%AFli%20%C4%8Demu%20v%C3%A1m%20je%20archiv%20vr%C3%A1til%3F%0A%0AOdpov%C4%9B%C4%8F%3A%20) · [e-mailem](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20P%C5%99ed%C3%A1v%C3%A1te%20data%20ve%20form%C3%A1tu%20miniSEED%20nebo%20IAGA-2002%3F&body=P%C5%99ed%C3%A1v%C3%A1te%20data%20ve%20form%C3%A1tu%20miniSEED%20nebo%20IAGA-2002%3F%20Kv%C5%AFli%20%C4%8Demu%20v%C3%A1m%20je%20archiv%20vr%C3%A1til%3F%0A%0AOdpov%C4%9B%C4%8F%3A%20)

</details>

<details>
<summary><b>Technické otázky</b></summary>

Pět věcí, které v žádném návodu nejsou, pro toho, kdo je už dělal. I tady stačí jedna věta,
klidně [e-mailem](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20technick%C3%A1%20ot%C3%A1zka) a česky.

- **Soubor s místem zabraným předem a výpadek napájení:** co vám FAT nechala?
  → [odpovědět na GitHubu](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20A%20record%20file%20with%20its%20room%20taken%20in%20advance%2C%20and%20the%20power%20cut%20in%20the%20middle%3A%20what%20did%20FAT%20leave%20you%3F&body=A%20record%20file%20with%20its%20room%20taken%20in%20advance%2C%20and%20the%20power%20cut%20in%20the%20middle%3A%20what%20did%20FAT%20leave%20you%3F%0A%0AAnswer%3A%20)
- **Bezeztrátová komprese 24bitových dat:** co u vás poráží Steim-2?
  → [odpovědět na GitHubu](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20Lossless%20coding%20of%2024-bit%20seismic%20data%20on%20a%20small%20processor%3A%20what%20beats%20Steim-2%20for%20you%3F&body=Lossless%20coding%20of%2024-bit%20seismic%20data%20on%20a%20small%20processor%3A%20what%20beats%20Steim-2%20for%20you%3F%0A%0AAnswer%3A%20)
- **Lineární predikce daleko od nuly:** poslat průměr, nebo nejdřív rozdíly?
  → [odpovědět na GitHubu](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20Linear%20prediction%20on%20a%20series%20far%20from%20zero%3A%20do%20you%20carry%20the%20mean%2C%20or%20take%20differences%20first%3F&body=Linear%20prediction%20on%20a%20series%20far%20from%20zero%3A%20do%20you%20carry%20the%20mean%2C%20or%20take%20differences%20first%3F%0A%0AAnswer%3A%20)
- **Stránka, která pracuje ve složce:** co děláte ve Firefoxu a Safari?
  → [odpovědět na GitHubu](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20A%20web%20page%20that%20works%20in%20a%20folder%3A%20what%20do%20you%20do%20in%20Firefox%20and%20Safari%3F&body=A%20web%20page%20that%20works%20in%20a%20folder%3A%20what%20do%20you%20do%20in%20Firefox%20and%20Safari%3F%0A%0AAnswer%3A%20)
- **Záznam startů po 64 bajtech:** co vám v tom vašem chybělo?
  → [odpovědět na GitHubu](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20A%20boot%20log%20in%2064%20bytes%20a%20start%3A%20what%20do%20you%20wish%20yours%20had%20recorded%3F&body=A%20boot%20log%20in%2064%20bytes%20a%20start%3A%20what%20do%20you%20wish%20yours%20had%20recorded%3F%0A%0AAnswer%3A%20)

</details>

## Části

| část | co to je |
|---|---|
| [**MUF**](MUF.md) | formát záznamu: bloky o velikosti sektoru, každý se svým CRC; proudy každý svou rychlostí; každý proud a hodnota popsané v hlavě souboru |
| [**MLF**](MLF.md) | Matroshka Log File, dynamický kontejner vedle MUF: záznamy libovolné délky, jak přicházejí, kodek zvolený pro každý segment |
| [**NRC**](NRC.md) | NIC Rice Codec: bezeztrátové celočíselné řady do jednoho bitového proudu, bez tabulky |
| [**Boot log**](BOOTLOG.md) | jeden záznam pro každou jednotku, 64 B na start, posledních 64 drží i bez napájení, všude čtený jako stejný text |
| **Exporty** | MUF a MLF do CSV; MUF do GPX; MUF a MLF do miniSEED 2.4 a IAGA-2002 |
| **Čtečka pro prohlížeč** | čtečka MUF pro stránku v prohlížeči, ve WebAssembly |
| [**VMFE**](VMFE.md) | Volkov Matroshka File Explorer: jedna stránka HTML, která v prohlížeči otevírá složky a soubory MUF a MLF, hodnoty záznamu kreslí a zapisuje je jako CSV nebo SQLite |
| [**Moduly nRF**](NRF.md) | PMIC, dvoubarevné světlo a palivoměr baterie pro jednotku na Nordic nRF54 a nPM1300; hlídání VBUS pro její MCUboot |

## Jak to funguje

**Dvě dvojčata na jedné úrovni:** C pro jednotky, počítač a prohlížeč (WebAssembly); Python totéž,
pro zkoušení bez překladu — každé drženo proti druhému.

Knihovny SDK jsou obecné: znají kontejnery — MUF a MLF — a formáty, do kterých exportují, nikdy
to, co v nich projekt drží. **Mezi souborem a knihovnami je vždy lepidlo programu** (glue): tenká
vrstva, která zná svůj profil, pojmenovaný čtvrtým písmenem značky (písmeno pro každý program), a
říká knihovnám, co obsahují tabulky a záznamy. **Písmeno je jen zkratka**, jako FourCC u
kontejneru: na první pohled říká, čí soubor to je; soubor se přesto popisuje sám, takže kdo mu
rozumí, může si napsat jeho lepidlo. **SDK nenese žádné lepidlo — jen knihovny a zásuvku, do které
se lepidlo zapojí** (`tools/mlfseries.h` a `tools/mlfseries.py`: kanál — s orientací podle SEED,
zná-li ji lepidlo lépe než poslední písmeno jména —, stanice, vzorky segmentu). Každý program si
píše své lepidlo a drží ho ve svém repozitáři. Hlava MUF popisuje své hodnoty ve vlastní podobě
jádra, takže jeho exporty hodnoty přečtou bez pomoci; co leží dál — proud bez skupin, místo
stanice, co navrhuje příloha A — je také věc lepidla. Lepidlo v `tests/glue_example.*` je příklad
pro vymyšlený profil `X`, jen pro testy, ne profil SDK.

## Kde co najít

Stránky jsou anglicky.

| | co |
|---|---|
| [`MUF.md`](MUF.md) | **MUF**, formát záznamu — bloky o velikosti sektoru, každý se svým CRC; proudy každý svou rychlostí; každý proud a hodnota popsané v hlavě souboru; profil na jeho jádru pro každé zařízení |
| [`muf/muf.c`](muf/muf.c), [`muf/muf.h`](muf/muf.h) | **zapisovač MUF v C**, pro každou jednotku: hlava a její pokračování, tabulka sady, konstanty, bloky každého proudu, jak se plní, pauzy jako skoky v krocích, index po každých 200 číslovaných blocích, konec |
| [`muf/muf_read.c`](muf/muf_read.c), [`muf/muf_read.h`](muf/muf_read.h) | **čtečka MUF v C**: přes callback — soubor, buffer, prohlížeč — CRC každého bloku, hlava a její skupiny, hodnoty surové i fyzikální, každé typové písmeno |
| [`muf/muf_view.c`](muf/muf_view.c), [`muf/muf_view.h`](muf/muf_view.h) | **čtečka MUF pro stránku v prohlížeči** (WebAssembly, 14 kB po odstranění symbolů): skupiny záznamu a jejich kroky, hodnota skupiny v okně nakreslená, jak ji kreslí osciloskop — každý sloupec pixelů její nejnižší a nejvyšší, chybějící hodnota vynechaná; až tři hodnoty jedním čtením souboru; okno nalezené binárním hledáním v indexových blocích, takže dlouhý záznam se čte tam, kde se ukazuje; bloky předává stránka na žádost modulu |
| [`tools/muf_view.mjs`](tools/muf_view.mjs) | `muf_view.wasm` spuštěný v Node, volání stránky udělaná tak, jak je dělá stránka |
| [`VMFE.md`](VMFE.md), [`vmfe/`](vmfe/) | **VMFE**, Volkov Matroshka File Explorer — jeden soubor HTML otevřený v prohlížeči, nic se neinstaluje a nic se neposílá: dva panely nad složkami počítače a nad tím, co je v souborech MUF a MLF; hodnoty záznamu vypsané s časem, nakreslené, zkontrolované na poškození a zapsané jako CSV nebo SQLite; části souboru MLF vypsané; soubory se kopírují, přesouvají, přejmenovávají a mažou; v pěti jazycích |
| [`tools/muf2csv.c`](tools/muf2csv.c) | MUF do CSV v C, soubor na proud |
| [`tools/mufwrite.py`](tools/mufwrite.py), [`tools/muf.py`](tools/muf.py) | **zapisovač a čtečka v Pythonu** — dvojčata C, zkoušená na počítači bez překladu; čtečka kontroluje index a zapisuje CSV |
| [`tools/muf2gpx.c`](tools/muf2gpx.c), [`tools/muf2gpx.py`](tools/muf2gpx.py) | **MUF do GPX**, dvojčata v C a Pythonu, stejné bajty: poloha nalezená podle svého popisu — dvě hodnoty ve stupních, výška v metrech — čas každého bodu ze startu hlavy a rychlosti proudu, chybějící fix vynechaný |
| [`MLF.md`](MLF.md) | **MLF**, Matroshka Log File — dynamický kontejner vedle MUF: záznamy libovolné délky, jak přicházejí, kodek zvolený pro každý segment, popis rostoucí od konce souboru a smějící se měnit uprostřed souboru; profil na jeho jádru pro každé použití |
| [`NRC.md`](NRC.md) | **NRC**, NIC Rice Codec — bezeztrátové celočíselné řady do jednoho bitového proudu: předpověď, Riceův kód zbytku, žádná tabulka; nesený segmentem MLF nebo balící data jiného kontejneru |
| [`mlf/mlf.c`](mlf/mlf.c), [`mlf/mlf.h`](mlf/mlf.h), [`nrc/nrc.c`](nrc/nrc.c), [`nrc/nrc.h`](nrc/nrc.h) | **jádra MLF a NRC v C99**, jejich jedinou závislostí malloc a free |
| [`tools/mlf.py`](tools/mlf.py), [`tools/nrc.py`](tools/nrc.py) | **tatáž jádra v Pythonu**, dvojčata C |
| [`mseed/mseed.c`](mseed/mseed.c), [`tools/mseed.py`](tools/mseed.py) | **miniSEED 2.4** — celá čísla jako Steim-2 v záznamech po 512 B, blockety 1000 a 1001, bity kvality, vedle FDSN StationXML 1.2; nevázané na žádný kontejner; dvojčata |
| [`iaga/iaga.c`](iaga/iaga.c), [`tools/iaga.py`](tools/iaga.py) | **IAGA-2002** — den magnetometru, minutové hodnoty Gaussovým filtrem INTERMAGNET nebo sekundové hodnoty, rychlejší vzorky převedené na 1 Hz dolní propustí; nevázané na žádný kontejner; dvojčata |
| [`tools/muf2mseed.c`](tools/muf2mseed.c), [`tools/muf2mseed.py`](tools/muf2mseed.py), [`tools/muf2iaga.c`](tools/muf2iaga.c), [`tools/muf2iaga.py`](tools/muf2iaga.py) | **MUF do miniSEED a do IAGA-2002**, hodnoty nalezené podle svého popisu v hlavě; dvojčata |
| [`tools/mlfseries.h`](tools/mlfseries.h), [`tools/mlfseries.c`](tools/mlfseries.c), [`tools/mlfseries.py`](tools/mlfseries.py) | **zásuvka pro lepidlo programu**: projitá řada souborů MLF, použité konfigurace, každý segment předaný lepidlu pro jeho profil (výše, *Jak to funguje*) |
| [`tools/mlf2mseed.c`](tools/mlf2mseed.c), [`tools/mlf2mseed.py`](tools/mlf2mseed.py), [`tools/mlf2iaga.c`](tools/mlf2iaga.c), [`tools/mlf2iaga.py`](tools/mlf2iaga.py) | **MLF do miniSEED a do IAGA-2002** přes lepidlo programu; dvojčata |
| [`tools/mlf2csv.c`](tools/mlf2csv.c), [`tools/mlf2csv.py`](tools/mlf2csv.py) | **MLF do CSV** přes lepidlo programu: jmenované kanály jedné rychlosti v jedné tabulce — čas v UTC, pak surová hodnota každého kanálu; dvojčata |
| [`tools/nrcmeasure.py`](tools/nrcmeasure.py) | **NRC změřený proti Steim-2** na zaznamenaných řadách, miniSEED nebo IAGA-2002, pro každou délku segmentu a každý režim, `--ref` kóduje párové kanály jeden proti druhému — nástroj za `NRC.md` §8 |
| [`BOOTLOG.md`](BOOTLOG.md) | **boot log**, jeden záznam pro každou jednotku — 64 B na start, posledních 64 drží i bez napájení: příčina resetu, firmware, každý krok startu s jeho časem a výsledkem, jak dlouho start trval, jak běh skončil a jeho poslední slova; tentýž záznam čtený jako tentýž text, start na řádek, v `BOOT.LOG` na disku jednotky i tím, kdo čte záznamy přes její spojení |
| [`bootlog/bootlog.c`](bootlog/bootlog.c), [`bootlog/bootlog.h`](bootlog/bootlog.h), [`tools/bootlog.py`](tools/bootlog.py) | **záznam boot logu a jeho řádek**, dvojčata v C a Pythonu, stejné bajty: nový záznam, slovo kroku, záznam zabalený a přečtený s jeho CRC, místo v kruhu, řádek napsaný vlastními jmény jednotky; v C žádná alokace |
| [`NRF.md`](NRF.md), [`nrf/`](nrf/) | **pro jednotku na Nordic nRF54 a nPM1300**, na nRF Connect SDK: PMIC — jeho události, kabel, ship mode, větve napájení, konec nabíjení; dvoubarevné světlo na jeho budičích LED, s jeho vzory; palivoměr Nordic krmený každou sekundu, jeho stav drží jednotka; hlídání VBUS, kdy MCUboot čeká na příkaz na portu USB jen s připojeným kabelem. Sestavené jen pro jednotku, bez dvojčete v Pythonu; na hardwaru neběželo |
| [`tests/`](tests/) | dvojčata držená proti sobě: soubor záznamníku 60 s při 1 kHz zapsaný v C i v Pythonu **stejný bajt po bajtu**, přečtený oběma čtečkami do **stejného CSV bajt po bajtu** a zkontrolovaný jeho obsah; trasa exportovaná do GPX oběma dvojčaty, stejná bajt po bajtu; vzorový soubor MLF zapsaný v C i v Pythonu stejný bajt po bajtu, každá řada přečtená zpět, náhodné řady poslané tam a zpět přes NRC; MUF a MLF do miniSEED a IAGA-2002 a MLF do CSV, obě dvojčata stejné bajty, ObsPy čte záznamy, kde je nainstalované; oba kontejnery přečtené přes svá zrcadla se zničenou hlavou; `muf_view` sestavený pro prohlížeč i pro počítač stejné bajty, každý sloupec nejnižší a nejvyšší z kroků čtečky v Pythonu, sekunda z minuty přečtená přes index ve 237 blocích z 3565; motor VMFE spuštěný v Node: jeho surové CSV stejná tabulka jako z `muf2csv`, jeho CSV a soubor SQLite hodnoty čtečky v Pythonu, části souboru MLF tak, jak je dává čtečka v Pythonu, jeho texty úplné v pěti jazycích, stránka projitá klávesami v Chromiu, kde je Playwright; záznamy boot logu zabalené v Pythonu a znovu v C stejné bajty, jejich řádky stejné bajty se jmény jednotky i bez nich, tabulka `BOOTLOG.md` sečtená na svých 64 B a její příklady řádky, které píše kód |
| [`CONTRIBUTING.md`](CONTRIBUTING.md) | jak přichází změna |

Spuštění testů: `python3 tests/test_muf.py`, `test_gpx.py`, `test_mlf.py`, `test_mseed.py`,
`test_iaga.py`, `test_mlf_export.py`, `test_bootlog.py` (překladač C a Python 3), `test_vmfe.py`
(k tomu Node) a `test_view.py` (k tomu clang s libc WASI a Node); `test_iaga_reference.py` drží
filtry proti SciPy a s nastavenými `BDV_SEC` a `BDV_MIN` vlastní minuty Budkova proti jeho
sekundám.

**Řady, na kterých byl změřen `NRC.md`**, jsou otevřená data, stažená tak, jak jsou:

```
curl -o morc_quiet.mseed "https://geofon.gfz.de/fdsnws/dataselect/1/query?net=GE&sta=MORC&cha=HH?&starttime=2024-01-10T00:00:00&endtime=2024-01-10T00:20:00"
curl -o morc_noto.mseed "https://geofon.gfz.de/fdsnws/dataselect/1/query?net=GE&sta=MORC&cha=HH?&starttime=2024-01-01T07:20:00&endtime=2024-01-01T07:40:00"
curl -o bdv_20240110.sec "https://imag-data.bgs.ac.uk/GIN_V1/GINServices?Request=GetData&format=IAGA2002&testObsys=0&observatoryIagaCode=BDV&samplesPerDay=second&dataStartDate=2024-01-10&dataDuration=1&publicationState=adj-or-rep&orientation=native"
curl -o bdv_20240110.min "https://imag-data.bgs.ac.uk/GIN_V1/GINServices?Request=GetData&format=IAGA2002&testObsys=0&observatoryIagaCode=BDV&samplesPerDay=minute&dataStartDate=2024-01-10&dataDuration=1&publicationState=adj-or-rep&orientation=native"
python3 tools/nrcmeasure.py morc_quiet.mseed morc_noto.mseed --seconds 1,2,4,8,16,32
python3 tools/nrcmeasure.py bdv_20240110.sec --seconds 8,64,512,4096
BDV_SEC=bdv_20240110.sec BDV_MIN=bdv_20240110.min python3 tests/test_iaga_reference.py
```

`nrcmeasure.py` čte miniSEED přes ObsPy a IAGA-2002 sám; stopa je jedna celočíselná řada a šířka
pole nejmenší celobajtová šířka, do které se její hodnoty vejdou.

## Co je otevřené

Další exporty — ULog, EDF, C3D — každý, až ho některý projekt bude potřebovat. Moduly nRF čekají
na jednotku na stole.

Software pod licencí MIT, viz [LICENSE](LICENSE).

## Poděkování

AI asistentovi Claude (Anthropic) za velkou pomoc s tímto projektem.

Vive la résistance ! ✊
