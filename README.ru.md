<div align="center">

<img src="pictures/NIC-SDK.jpg" width="600" alt="SDK"/>

★ N.I.C. ★

# NIC-SDK

[English](README.md) · [Čeština](README.cs.md) · **Русский**

**Общие библиотеки, форматы и инструменты Project-NIC** — одно место для того, чем пользуется
больше одного проекта, чтобы это было написано один раз и никогда не копировалось: каждый проект
берёт версию и закрепляет её.

[![License: MIT](https://img.shields.io/badge/License-MIT-red.svg)](https://opensource.org/licenses/MIT)
![Version: 0.5.5 — concept](https://img.shields.io/badge/version-0.5.5%20concept-blue.svg)

</div>

> ⚠️ **Концепция 0.5.5:** форматы, их библиотеки и инструменты написаны, и тесты на компьютере
> держат C и Python друг против друга; модули для Nordic nRF54 и nPM1300 собраны только для
> устройства и на оборудовании не запускались.

## Что это

Библиотеки, форматы и инструменты, которыми пользуется больше одного проекта: форматы записи MUF
и MLF, кодек NRC, журнал загрузки (boot log), экспорт в CSV, GPX, miniSEED и IAGA-2002, читатель
для страницы в браузере, проводник файлов VMFE и модули для устройства на Nordic nRF54 и nPM1300.
SDK не называет ни одного проекта; каждый проект берёт версию и закрепляет её.

## Вы это знаете?

Форматы ещё молодые, и ответ может их изменить. Хватит одной фразы. Для GitHub нужна учётная
запись, для почты — нет.

- **Вы пишете данные с небольшого устройства на карту?** В каком формате и что в нём раздражает?
  → [ответить на GitHub](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20%D0%92%D1%8B%20%D0%BF%D0%B8%D1%88%D0%B5%D1%82%D0%B5%20%D0%B4%D0%B0%D0%BD%D0%BD%D1%8B%D0%B5%20%D1%81%20%D0%BD%D0%B5%D0%B1%D0%BE%D0%BB%D1%8C%D1%88%D0%BE%D0%B3%D0%BE%20%D1%83%D1%81%D1%82%D1%80%D0%BE%D0%B9%D1%81%D1%82%D0%B2%D0%B0%20%D0%BD%D0%B0%20%D0%BA%D0%B0%D1%80%D1%82%D1%83%3F&body=%D0%92%D1%8B%20%D0%BF%D0%B8%D1%88%D0%B5%D1%82%D0%B5%20%D0%B4%D0%B0%D0%BD%D0%BD%D1%8B%D0%B5%20%D1%81%20%D0%BD%D0%B5%D0%B1%D0%BE%D0%BB%D1%8C%D1%88%D0%BE%D0%B3%D0%BE%20%D1%83%D1%81%D1%82%D1%80%D0%BE%D0%B9%D1%81%D1%82%D0%B2%D0%B0%20%D0%BD%D0%B0%20%D0%BA%D0%B0%D1%80%D1%82%D1%83%3F%20%D0%92%20%D0%BA%D0%B0%D0%BA%D0%BE%D0%BC%20%D1%84%D0%BE%D1%80%D0%BC%D0%B0%D1%82%D0%B5%20%D0%B8%20%D1%87%D1%82%D0%BE%20%D0%B2%20%D0%BD%D1%91%D0%BC%20%D1%80%D0%B0%D0%B7%D0%B4%D1%80%D0%B0%D0%B6%D0%B0%D0%B5%D1%82%3F%0A%0A%D0%9E%D1%82%D0%B2%D0%B5%D1%82%3A%20) · [по почте](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20%D0%92%D1%8B%20%D0%BF%D0%B8%D1%88%D0%B5%D1%82%D0%B5%20%D0%B4%D0%B0%D0%BD%D0%BD%D1%8B%D0%B5%20%D1%81%20%D0%BD%D0%B5%D0%B1%D0%BE%D0%BB%D1%8C%D1%88%D0%BE%D0%B3%D0%BE%20%D1%83%D1%81%D1%82%D1%80%D0%BE%D0%B9%D1%81%D1%82%D0%B2%D0%B0%20%D0%BD%D0%B0%20%D0%BA%D0%B0%D1%80%D1%82%D1%83%3F&body=%D0%92%D1%8B%20%D0%BF%D0%B8%D1%88%D0%B5%D1%82%D0%B5%20%D0%B4%D0%B0%D0%BD%D0%BD%D1%8B%D0%B5%20%D1%81%20%D0%BD%D0%B5%D0%B1%D0%BE%D0%BB%D1%8C%D1%88%D0%BE%D0%B3%D0%BE%20%D1%83%D1%81%D1%82%D1%80%D0%BE%D0%B9%D1%81%D1%82%D0%B2%D0%B0%20%D0%BD%D0%B0%20%D0%BA%D0%B0%D1%80%D1%82%D1%83%3F%20%D0%92%20%D0%BA%D0%B0%D0%BA%D0%BE%D0%BC%20%D1%84%D0%BE%D1%80%D0%BC%D0%B0%D1%82%D0%B5%20%D0%B8%20%D1%87%D1%82%D0%BE%20%D0%B2%20%D0%BD%D1%91%D0%BC%20%D1%80%D0%B0%D0%B7%D0%B4%D1%80%D0%B0%D0%B6%D0%B0%D0%B5%D1%82%3F%0A%0A%D0%9E%D1%82%D0%B2%D0%B5%D1%82%3A%20)
- **Вы открываете измеренные данные в другой программе?** Какого преобразования не хватает: ULog,
  EDF, C3D или чего-то ещё?
  → [ответить на GitHub](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20%D0%92%D1%8B%20%D0%BE%D1%82%D0%BA%D1%80%D1%8B%D0%B2%D0%B0%D0%B5%D1%82%D0%B5%20%D0%B8%D0%B7%D0%BC%D0%B5%D1%80%D0%B5%D0%BD%D0%BD%D1%8B%D0%B5%20%D0%B4%D0%B0%D0%BD%D0%BD%D1%8B%D0%B5%20%D0%B2%20%D0%B4%D1%80%D1%83%D0%B3%D0%BE%D0%B9%20%D0%BF%D1%80%D0%BE%D0%B3%D1%80%D0%B0%D0%BC%D0%BC%D0%B5%3F&body=%D0%92%D1%8B%20%D0%BE%D1%82%D0%BA%D1%80%D1%8B%D0%B2%D0%B0%D0%B5%D1%82%D0%B5%20%D0%B8%D0%B7%D0%BC%D0%B5%D1%80%D0%B5%D0%BD%D0%BD%D1%8B%D0%B5%20%D0%B4%D0%B0%D0%BD%D0%BD%D1%8B%D0%B5%20%D0%B2%20%D0%B4%D1%80%D1%83%D0%B3%D0%BE%D0%B9%20%D0%BF%D1%80%D0%BE%D0%B3%D1%80%D0%B0%D0%BC%D0%BC%D0%B5%3F%20%D0%9A%D0%B0%D0%BA%D0%BE%D0%B3%D0%BE%20%D0%BF%D1%80%D0%B5%D0%BE%D0%B1%D1%80%D0%B0%D0%B7%D0%BE%D0%B2%D0%B0%D0%BD%D0%B8%D1%8F%20%D0%BD%D0%B5%20%D1%85%D0%B2%D0%B0%D1%82%D0%B0%D0%B5%D1%82%3A%20ULog%2C%20EDF%2C%20C3D%20%D0%B8%D0%BB%D0%B8%20%D1%87%D0%B5%D0%B3%D0%BE-%D1%82%D0%BE%20%D0%B5%D1%89%D1%91%3F%0A%0A%D0%9E%D1%82%D0%B2%D0%B5%D1%82%3A%20) · [по почте](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20%D0%92%D1%8B%20%D0%BE%D1%82%D0%BA%D1%80%D1%8B%D0%B2%D0%B0%D0%B5%D1%82%D0%B5%20%D0%B8%D0%B7%D0%BC%D0%B5%D1%80%D0%B5%D0%BD%D0%BD%D1%8B%D0%B5%20%D0%B4%D0%B0%D0%BD%D0%BD%D1%8B%D0%B5%20%D0%B2%20%D0%B4%D1%80%D1%83%D0%B3%D0%BE%D0%B9%20%D0%BF%D1%80%D0%BE%D0%B3%D1%80%D0%B0%D0%BC%D0%BC%D0%B5%3F&body=%D0%92%D1%8B%20%D0%BE%D1%82%D0%BA%D1%80%D1%8B%D0%B2%D0%B0%D0%B5%D1%82%D0%B5%20%D0%B8%D0%B7%D0%BC%D0%B5%D1%80%D0%B5%D0%BD%D0%BD%D1%8B%D0%B5%20%D0%B4%D0%B0%D0%BD%D0%BD%D1%8B%D0%B5%20%D0%B2%20%D0%B4%D1%80%D1%83%D0%B3%D0%BE%D0%B9%20%D0%BF%D1%80%D0%BE%D0%B3%D1%80%D0%B0%D0%BC%D0%BC%D0%B5%3F%20%D0%9A%D0%B0%D0%BA%D0%BE%D0%B3%D0%BE%20%D0%BF%D1%80%D0%B5%D0%BE%D0%B1%D1%80%D0%B0%D0%B7%D0%BE%D0%B2%D0%B0%D0%BD%D0%B8%D1%8F%20%D0%BD%D0%B5%20%D1%85%D0%B2%D0%B0%D1%82%D0%B0%D0%B5%D1%82%3A%20ULog%2C%20EDF%2C%20C3D%20%D0%B8%D0%BB%D0%B8%20%D1%87%D0%B5%D0%B3%D0%BE-%D1%82%D0%BE%20%D0%B5%D1%89%D1%91%3F%0A%0A%D0%9E%D1%82%D0%B2%D0%B5%D1%82%3A%20)
- **У вас есть длинный ряд измерений?** Можно ли испытать на нём наше сжатие без потерь?
  → [ответить на GitHub](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20%D0%A3%20%D0%B2%D0%B0%D1%81%20%D0%B5%D1%81%D1%82%D1%8C%20%D0%B4%D0%BB%D0%B8%D0%BD%D0%BD%D1%8B%D0%B9%20%D1%80%D1%8F%D0%B4%20%D0%B8%D0%B7%D0%BC%D0%B5%D1%80%D0%B5%D0%BD%D0%B8%D0%B9%3F&body=%D0%A3%20%D0%B2%D0%B0%D1%81%20%D0%B5%D1%81%D1%82%D1%8C%20%D0%B4%D0%BB%D0%B8%D0%BD%D0%BD%D1%8B%D0%B9%20%D1%80%D1%8F%D0%B4%20%D0%B8%D0%B7%D0%BC%D0%B5%D1%80%D0%B5%D0%BD%D0%B8%D0%B9%3F%20%D0%9C%D0%BE%D0%B6%D0%BD%D0%BE%20%D0%BB%D0%B8%20%D0%B8%D1%81%D0%BF%D1%8B%D1%82%D0%B0%D1%82%D1%8C%20%D0%BD%D0%B0%20%D0%BD%D1%91%D0%BC%20%D0%BD%D0%B0%D1%88%D0%B5%20%D1%81%D0%B6%D0%B0%D1%82%D0%B8%D0%B5%20%D0%B1%D0%B5%D0%B7%20%D0%BF%D0%BE%D1%82%D0%B5%D1%80%D1%8C%3F%0A%0A%D0%9E%D1%82%D0%B2%D0%B5%D1%82%3A%20) · [по почте](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20%D0%A3%20%D0%B2%D0%B0%D1%81%20%D0%B5%D1%81%D1%82%D1%8C%20%D0%B4%D0%BB%D0%B8%D0%BD%D0%BD%D1%8B%D0%B9%20%D1%80%D1%8F%D0%B4%20%D0%B8%D0%B7%D0%BC%D0%B5%D1%80%D0%B5%D0%BD%D0%B8%D0%B9%3F&body=%D0%A3%20%D0%B2%D0%B0%D1%81%20%D0%B5%D1%81%D1%82%D1%8C%20%D0%B4%D0%BB%D0%B8%D0%BD%D0%BD%D1%8B%D0%B9%20%D1%80%D1%8F%D0%B4%20%D0%B8%D0%B7%D0%BC%D0%B5%D1%80%D0%B5%D0%BD%D0%B8%D0%B9%3F%20%D0%9C%D0%BE%D0%B6%D0%BD%D0%BE%20%D0%BB%D0%B8%20%D0%B8%D1%81%D0%BF%D1%8B%D1%82%D0%B0%D1%82%D1%8C%20%D0%BD%D0%B0%20%D0%BD%D1%91%D0%BC%20%D0%BD%D0%B0%D1%88%D0%B5%20%D1%81%D0%B6%D0%B0%D1%82%D0%B8%D0%B5%20%D0%B1%D0%B5%D0%B7%20%D0%BF%D0%BE%D1%82%D0%B5%D1%80%D1%8C%3F%0A%0A%D0%9E%D1%82%D0%B2%D0%B5%D1%82%3A%20)

<details>
<summary><b>Другие вопросы</b></summary>

- **Вы теряли данные при отключении питания?** Что с карты ещё удалось прочитать?
  → [ответить на GitHub](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20%D0%92%D1%8B%20%D1%82%D0%B5%D1%80%D1%8F%D0%BB%D0%B8%20%D0%B4%D0%B0%D0%BD%D0%BD%D1%8B%D0%B5%20%D0%BF%D1%80%D0%B8%20%D0%BE%D1%82%D0%BA%D0%BB%D1%8E%D1%87%D0%B5%D0%BD%D0%B8%D0%B8%20%D0%BF%D0%B8%D1%82%D0%B0%D0%BD%D0%B8%D1%8F%3F&body=%D0%92%D1%8B%20%D1%82%D0%B5%D1%80%D1%8F%D0%BB%D0%B8%20%D0%B4%D0%B0%D0%BD%D0%BD%D1%8B%D0%B5%20%D0%BF%D1%80%D0%B8%20%D0%BE%D1%82%D0%BA%D0%BB%D1%8E%D1%87%D0%B5%D0%BD%D0%B8%D0%B8%20%D0%BF%D0%B8%D1%82%D0%B0%D0%BD%D0%B8%D1%8F%3F%20%D0%A7%D1%82%D0%BE%20%D1%81%20%D0%BA%D0%B0%D1%80%D1%82%D1%8B%20%D0%B5%D1%89%D1%91%20%D1%83%D0%B4%D0%B0%D0%BB%D0%BE%D1%81%D1%8C%20%D0%BF%D1%80%D0%BE%D1%87%D0%B8%D1%82%D0%B0%D1%82%D1%8C%3F%0A%0A%D0%9E%D1%82%D0%B2%D0%B5%D1%82%3A%20) · [по почте](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20%D0%92%D1%8B%20%D1%82%D0%B5%D1%80%D1%8F%D0%BB%D0%B8%20%D0%B4%D0%B0%D0%BD%D0%BD%D1%8B%D0%B5%20%D0%BF%D1%80%D0%B8%20%D0%BE%D1%82%D0%BA%D0%BB%D1%8E%D1%87%D0%B5%D0%BD%D0%B8%D0%B8%20%D0%BF%D0%B8%D1%82%D0%B0%D0%BD%D0%B8%D1%8F%3F&body=%D0%92%D1%8B%20%D1%82%D0%B5%D1%80%D1%8F%D0%BB%D0%B8%20%D0%B4%D0%B0%D0%BD%D0%BD%D1%8B%D0%B5%20%D0%BF%D1%80%D0%B8%20%D0%BE%D1%82%D0%BA%D0%BB%D1%8E%D1%87%D0%B5%D0%BD%D0%B8%D0%B8%20%D0%BF%D0%B8%D1%82%D0%B0%D0%BD%D0%B8%D1%8F%3F%20%D0%A7%D1%82%D0%BE%20%D1%81%20%D0%BA%D0%B0%D1%80%D1%82%D1%8B%20%D0%B5%D1%89%D1%91%20%D1%83%D0%B4%D0%B0%D0%BB%D0%BE%D1%81%D1%8C%20%D0%BF%D1%80%D0%BE%D1%87%D0%B8%D1%82%D0%B0%D1%82%D1%8C%3F%0A%0A%D0%9E%D1%82%D0%B2%D0%B5%D1%82%3A%20)
- **Вы открывали старые данные спустя годы?** Каких сведений в файле не хватало?
  → [ответить на GitHub](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20%D0%92%D1%8B%20%D0%BE%D1%82%D0%BA%D1%80%D1%8B%D0%B2%D0%B0%D0%BB%D0%B8%20%D1%81%D1%82%D0%B0%D1%80%D1%8B%D0%B5%20%D0%B4%D0%B0%D0%BD%D0%BD%D1%8B%D0%B5%20%D1%81%D0%BF%D1%83%D1%81%D1%82%D1%8F%20%D0%B3%D0%BE%D0%B4%D1%8B%3F&body=%D0%92%D1%8B%20%D0%BE%D1%82%D0%BA%D1%80%D1%8B%D0%B2%D0%B0%D0%BB%D0%B8%20%D1%81%D1%82%D0%B0%D1%80%D1%8B%D0%B5%20%D0%B4%D0%B0%D0%BD%D0%BD%D1%8B%D0%B5%20%D1%81%D0%BF%D1%83%D1%81%D1%82%D1%8F%20%D0%B3%D0%BE%D0%B4%D1%8B%3F%20%D0%9A%D0%B0%D0%BA%D0%B8%D1%85%20%D1%81%D0%B2%D0%B5%D0%B4%D0%B5%D0%BD%D0%B8%D0%B9%20%D0%B2%20%D1%84%D0%B0%D0%B9%D0%BB%D0%B5%20%D0%BD%D0%B5%20%D1%85%D0%B2%D0%B0%D1%82%D0%B0%D0%BB%D0%BE%3F%0A%0A%D0%9E%D1%82%D0%B2%D0%B5%D1%82%3A%20) · [по почте](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20%D0%92%D1%8B%20%D0%BE%D1%82%D0%BA%D1%80%D1%8B%D0%B2%D0%B0%D0%BB%D0%B8%20%D1%81%D1%82%D0%B0%D1%80%D1%8B%D0%B5%20%D0%B4%D0%B0%D0%BD%D0%BD%D1%8B%D0%B5%20%D1%81%D0%BF%D1%83%D1%81%D1%82%D1%8F%20%D0%B3%D0%BE%D0%B4%D1%8B%3F&body=%D0%92%D1%8B%20%D0%BE%D1%82%D0%BA%D1%80%D1%8B%D0%B2%D0%B0%D0%BB%D0%B8%20%D1%81%D1%82%D0%B0%D1%80%D1%8B%D0%B5%20%D0%B4%D0%B0%D0%BD%D0%BD%D1%8B%D0%B5%20%D1%81%D0%BF%D1%83%D1%81%D1%82%D1%8F%20%D0%B3%D0%BE%D0%B4%D1%8B%3F%20%D0%9A%D0%B0%D0%BA%D0%B8%D1%85%20%D1%81%D0%B2%D0%B5%D0%B4%D0%B5%D0%BD%D0%B8%D0%B9%20%D0%B2%20%D1%84%D0%B0%D0%B9%D0%BB%D0%B5%20%D0%BD%D0%B5%20%D1%85%D0%B2%D0%B0%D1%82%D0%B0%D0%BB%D0%BE%3F%0A%0A%D0%9E%D1%82%D0%B2%D0%B5%D1%82%3A%20)
- **Вы читаете измеренные данные своей программой?** На каком языке? У нас есть C и Python.
  → [ответить на GitHub](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20%D0%92%D1%8B%20%D1%87%D0%B8%D1%82%D0%B0%D0%B5%D1%82%D0%B5%20%D0%B8%D0%B7%D0%BC%D0%B5%D1%80%D0%B5%D0%BD%D0%BD%D1%8B%D0%B5%20%D0%B4%D0%B0%D0%BD%D0%BD%D1%8B%D0%B5%20%D1%81%D0%B2%D0%BE%D0%B5%D0%B9%20%D0%BF%D1%80%D0%BE%D0%B3%D1%80%D0%B0%D0%BC%D0%BC%D0%BE%D0%B9%3F&body=%D0%92%D1%8B%20%D1%87%D0%B8%D1%82%D0%B0%D0%B5%D1%82%D0%B5%20%D0%B8%D0%B7%D0%BC%D0%B5%D1%80%D0%B5%D0%BD%D0%BD%D1%8B%D0%B5%20%D0%B4%D0%B0%D0%BD%D0%BD%D1%8B%D0%B5%20%D1%81%D0%B2%D0%BE%D0%B5%D0%B9%20%D0%BF%D1%80%D0%BE%D0%B3%D1%80%D0%B0%D0%BC%D0%BC%D0%BE%D0%B9%3F%20%D0%9D%D0%B0%20%D0%BA%D0%B0%D0%BA%D0%BE%D0%BC%20%D1%8F%D0%B7%D1%8B%D0%BA%D0%B5%3F%20%D0%A3%20%D0%BD%D0%B0%D1%81%20%D0%B5%D1%81%D1%82%D1%8C%20C%20%D0%B8%20Python.%0A%0A%D0%9E%D1%82%D0%B2%D0%B5%D1%82%3A%20) · [по почте](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20%D0%92%D1%8B%20%D1%87%D0%B8%D1%82%D0%B0%D0%B5%D1%82%D0%B5%20%D0%B8%D0%B7%D0%BC%D0%B5%D1%80%D0%B5%D0%BD%D0%BD%D1%8B%D0%B5%20%D0%B4%D0%B0%D0%BD%D0%BD%D1%8B%D0%B5%20%D1%81%D0%B2%D0%BE%D0%B5%D0%B9%20%D0%BF%D1%80%D0%BE%D0%B3%D1%80%D0%B0%D0%BC%D0%BC%D0%BE%D0%B9%3F&body=%D0%92%D1%8B%20%D1%87%D0%B8%D1%82%D0%B0%D0%B5%D1%82%D0%B5%20%D0%B8%D0%B7%D0%BC%D0%B5%D1%80%D0%B5%D0%BD%D0%BD%D1%8B%D0%B5%20%D0%B4%D0%B0%D0%BD%D0%BD%D1%8B%D0%B5%20%D1%81%D0%B2%D0%BE%D0%B5%D0%B9%20%D0%BF%D1%80%D0%BE%D0%B3%D1%80%D0%B0%D0%BC%D0%BC%D0%BE%D0%B9%3F%20%D0%9D%D0%B0%20%D0%BA%D0%B0%D0%BA%D0%BE%D0%BC%20%D1%8F%D0%B7%D1%8B%D0%BA%D0%B5%3F%20%D0%A3%20%D0%BD%D0%B0%D1%81%20%D0%B5%D1%81%D1%82%D1%8C%20C%20%D0%B8%20Python.%0A%0A%D0%9E%D1%82%D0%B2%D0%B5%D1%82%3A%20)
- **Вы просматриваете длинные записи?** Что вы хотите увидеть первым, открыв файл?
  → [ответить на GitHub](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20%D0%92%D1%8B%20%D0%BF%D1%80%D0%BE%D1%81%D0%BC%D0%B0%D1%82%D1%80%D0%B8%D0%B2%D0%B0%D0%B5%D1%82%D0%B5%20%D0%B4%D0%BB%D0%B8%D0%BD%D0%BD%D1%8B%D0%B5%20%D0%B7%D0%B0%D0%BF%D0%B8%D1%81%D0%B8%3F&body=%D0%92%D1%8B%20%D0%BF%D1%80%D0%BE%D1%81%D0%BC%D0%B0%D1%82%D1%80%D0%B8%D0%B2%D0%B0%D0%B5%D1%82%D0%B5%20%D0%B4%D0%BB%D0%B8%D0%BD%D0%BD%D1%8B%D0%B5%20%D0%B7%D0%B0%D0%BF%D0%B8%D1%81%D0%B8%3F%20%D0%A7%D1%82%D0%BE%20%D0%B2%D1%8B%20%D1%85%D0%BE%D1%82%D0%B8%D1%82%D0%B5%20%D1%83%D0%B2%D0%B8%D0%B4%D0%B5%D1%82%D1%8C%20%D0%BF%D0%B5%D1%80%D0%B2%D1%8B%D0%BC%2C%20%D0%BE%D1%82%D0%BA%D1%80%D1%8B%D0%B2%20%D1%84%D0%B0%D0%B9%D0%BB%3F%0A%0A%D0%9E%D1%82%D0%B2%D0%B5%D1%82%3A%20) · [по почте](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20%D0%92%D1%8B%20%D0%BF%D1%80%D0%BE%D1%81%D0%BC%D0%B0%D1%82%D1%80%D0%B8%D0%B2%D0%B0%D0%B5%D1%82%D0%B5%20%D0%B4%D0%BB%D0%B8%D0%BD%D0%BD%D1%8B%D0%B5%20%D0%B7%D0%B0%D0%BF%D0%B8%D1%81%D0%B8%3F&body=%D0%92%D1%8B%20%D0%BF%D1%80%D0%BE%D1%81%D0%BC%D0%B0%D1%82%D1%80%D0%B8%D0%B2%D0%B0%D0%B5%D1%82%D0%B5%20%D0%B4%D0%BB%D0%B8%D0%BD%D0%BD%D1%8B%D0%B5%20%D0%B7%D0%B0%D0%BF%D0%B8%D1%81%D0%B8%3F%20%D0%A7%D1%82%D0%BE%20%D0%B2%D1%8B%20%D1%85%D0%BE%D1%82%D0%B8%D1%82%D0%B5%20%D1%83%D0%B2%D0%B8%D0%B4%D0%B5%D1%82%D1%8C%20%D0%BF%D0%B5%D1%80%D0%B2%D1%8B%D0%BC%2C%20%D0%BE%D1%82%D0%BA%D1%80%D1%8B%D0%B2%20%D1%84%D0%B0%D0%B9%D0%BB%3F%0A%0A%D0%9E%D1%82%D0%B2%D0%B5%D1%82%3A%20)
- **Вы передаёте данные в формате miniSEED или IAGA-2002?** Из-за чего архив их возвращал?
  → [ответить на GitHub](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20%D0%92%D1%8B%20%D0%BF%D0%B5%D1%80%D0%B5%D0%B4%D0%B0%D1%91%D1%82%D0%B5%20%D0%B4%D0%B0%D0%BD%D0%BD%D1%8B%D0%B5%20%D0%B2%20%D1%84%D0%BE%D1%80%D0%BC%D0%B0%D1%82%D0%B5%20miniSEED%20%D0%B8%D0%BB%D0%B8%20IAGA-2002%3F&body=%D0%92%D1%8B%20%D0%BF%D0%B5%D1%80%D0%B5%D0%B4%D0%B0%D1%91%D1%82%D0%B5%20%D0%B4%D0%B0%D0%BD%D0%BD%D1%8B%D0%B5%20%D0%B2%20%D1%84%D0%BE%D1%80%D0%BC%D0%B0%D1%82%D0%B5%20miniSEED%20%D0%B8%D0%BB%D0%B8%20IAGA-2002%3F%20%D0%98%D0%B7-%D0%B7%D0%B0%20%D1%87%D0%B5%D0%B3%D0%BE%20%D0%B0%D1%80%D1%85%D0%B8%D0%B2%20%D0%B8%D1%85%20%D0%B2%D0%BE%D0%B7%D0%B2%D1%80%D0%B0%D1%89%D0%B0%D0%BB%3F%0A%0A%D0%9E%D1%82%D0%B2%D0%B5%D1%82%3A%20) · [по почте](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20%D0%92%D1%8B%20%D0%BF%D0%B5%D1%80%D0%B5%D0%B4%D0%B0%D1%91%D1%82%D0%B5%20%D0%B4%D0%B0%D0%BD%D0%BD%D1%8B%D0%B5%20%D0%B2%20%D1%84%D0%BE%D1%80%D0%BC%D0%B0%D1%82%D0%B5%20miniSEED%20%D0%B8%D0%BB%D0%B8%20IAGA-2002%3F&body=%D0%92%D1%8B%20%D0%BF%D0%B5%D1%80%D0%B5%D0%B4%D0%B0%D1%91%D1%82%D0%B5%20%D0%B4%D0%B0%D0%BD%D0%BD%D1%8B%D0%B5%20%D0%B2%20%D1%84%D0%BE%D1%80%D0%BC%D0%B0%D1%82%D0%B5%20miniSEED%20%D0%B8%D0%BB%D0%B8%20IAGA-2002%3F%20%D0%98%D0%B7-%D0%B7%D0%B0%20%D1%87%D0%B5%D0%B3%D0%BE%20%D0%B0%D1%80%D1%85%D0%B8%D0%B2%20%D0%B8%D1%85%20%D0%B2%D0%BE%D0%B7%D0%B2%D1%80%D0%B0%D1%89%D0%B0%D0%BB%3F%0A%0A%D0%9E%D1%82%D0%B2%D0%B5%D1%82%3A%20)

</details>

<details>
<summary><b>Технические вопросы</b></summary>

Пять вещей, которых нет ни в одном руководстве, — для тех, кто это уже делал. И здесь достаточно
одного предложения, можно и [по почте](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20%D1%82%D0%B5%D1%85%D0%BD%D0%B8%D1%87%D0%B5%D1%81%D0%BA%D0%B8%D0%B9%20%D0%B2%D0%BE%D0%BF%D1%80%D0%BE%D1%81) по-русски.

- **Файл с заранее занятым местом и обрыв питания:** что вам оставила FAT?
  → [ответить на GitHub](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20A%20record%20file%20with%20its%20room%20taken%20in%20advance%2C%20and%20the%20power%20cut%20in%20the%20middle%3A%20what%20did%20FAT%20leave%20you%3F&body=A%20record%20file%20with%20its%20room%20taken%20in%20advance%2C%20and%20the%20power%20cut%20in%20the%20middle%3A%20what%20did%20FAT%20leave%20you%3F%0A%0AAnswer%3A%20)
- **Сжатие 24-битных рядов без потерь:** что у вас лучше Steim-2?
  → [ответить на GitHub](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20Lossless%20coding%20of%2024-bit%20seismic%20data%20on%20a%20small%20processor%3A%20what%20beats%20Steim-2%20for%20you%3F&body=Lossless%20coding%20of%2024-bit%20seismic%20data%20on%20a%20small%20processor%3A%20what%20beats%20Steim-2%20for%20you%3F%0A%0AAnswer%3A%20)
- **Линейное предсказание вдали от нуля:** среднее или сначала разности?
  → [ответить на GitHub](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20Linear%20prediction%20on%20a%20series%20far%20from%20zero%3A%20do%20you%20carry%20the%20mean%2C%20or%20take%20differences%20first%3F&body=Linear%20prediction%20on%20a%20series%20far%20from%20zero%3A%20do%20you%20carry%20the%20mean%2C%20or%20take%20differences%20first%3F%0A%0AAnswer%3A%20)
- **Страница, работающая с папкой:** что вы делаете в Firefox и Safari?
  → [ответить на GitHub](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20A%20web%20page%20that%20works%20in%20a%20folder%3A%20what%20do%20you%20do%20in%20Firefox%20and%20Safari%3F&body=A%20web%20page%20that%20works%20in%20a%20folder%3A%20what%20do%20you%20do%20in%20Firefox%20and%20Safari%3F%0A%0AAnswer%3A%20)
- **Журнал запусков по 64 байта:** чего не хватало в вашем?
  → [ответить на GitHub](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20A%20boot%20log%20in%2064%20bytes%20a%20start%3A%20what%20do%20you%20wish%20yours%20had%20recorded%3F&body=A%20boot%20log%20in%2064%20bytes%20a%20start%3A%20what%20do%20you%20wish%20yours%20had%20recorded%3F%0A%0AAnswer%3A%20)

</details>

## Части

| часть | что это |
|---|---|
| [**MUF**](MUF.md) | формат записи: блоки размером в сектор, каждый со своим CRC; потоки каждый со своей частотой; каждый поток и каждое значение описаны в голове файла |
| [**MLF**](MLF.md) | Matroshka Log File, динамический контейнер рядом с MUF: записи любой длины по мере поступления, кодек, выбранный для каждого сегмента |
| [**NRC**](NRC.md) | NIC Rice Codec: целочисленные ряды без потерь в один битовый поток, без таблицы |
| [**Журнал загрузки**](BOOTLOG.md) | одна запись для каждого устройства, 64 Б на запуск, последние 64 хранятся и без питания, везде читаются как один и тот же текст |
| **Экспорт** | MUF и MLF в CSV; MUF в GPX; MUF и MLF в miniSEED 2.4 и IAGA-2002 |
| **Читатель для браузера** | читатель MUF для страницы в браузере, на WebAssembly |
| [**VMFE**](VMFE.md) | Volkov Matroshka File Explorer: одна страница HTML, которая открывает в браузере папки и файлы MUF и MLF, рисует значения записи и сохраняет их в CSV или SQLite |
| [**Модули nRF**](NRF.md) | PMIC, двухцветный светодиод и указатель заряда батареи для устройства на Nordic nRF54 и nPM1300; проверка VBUS для его MCUboot |

## Как это работает

**Два близнеца на одном уровне:** C для устройств, компьютера и браузера (WebAssembly); Python —
то же самое, чтобы пробовать без компиляции, — каждый проверяется по другому.

Библиотеки SDK общие: они знают контейнеры — MUF и MLF — и форматы, в которые экспортируют, но
никогда не знают, что проект в них хранит. **Между файлом и библиотеками всегда есть клей
программы** (glue): тонкий слой, который знает свой профиль, названный четвёртой буквой метки
(буква для каждой программы), и говорит библиотекам, что содержат таблицы и записи. **Буква — лишь
сокращение**, как FourCC у контейнера: она с первого взгляда говорит, чей это файл; файл всё равно
описывает себя сам, так что любой, кто его понимает, может написать для него клей. **SDK не несёт
никакого клея — только библиотеки и разъём, в который клей подключается** (`tools/mlfseries.h` и
`tools/mlfseries.py`: канал — с ориентацией по SEED, если клей знает её лучше, чем последняя буква
имени, — станция, отсчёты сегмента). Каждая программа пишет свой клей и хранит его в своём
репозитории. Голова MUF описывает свои значения в собственном виде ядра, поэтому его экспорт читает
значения без помощи; то, что лежит дальше, — поток без групп, место станции, то, что предлагает
приложение A, — тоже дело клея. Клей в `tests/glue_example.*` — пример для выдуманного профиля `X`,
только для тестов, а не профиль SDK.

## Где что найти

Страницы на английском.

| | что |
|---|---|
| [`MUF.md`](MUF.md) | **MUF**, формат записи — блоки размером в сектор, каждый со своим CRC; потоки каждый со своей частотой; каждый поток и каждое значение описаны в голове файла; профиль на его ядре для каждого устройства |
| [`muf/muf.c`](muf/muf.c), [`muf/muf.h`](muf/muf.h) | **писатель MUF на C**, для любого устройства: голова и её продолжения, таблица набора, константы, блоки каждого потока по мере заполнения, паузы как скачки в шагах, индекс после каждых 200 пронумерованных блоков, конец |
| [`muf/muf_read.c`](muf/muf_read.c), [`muf/muf_read.h`](muf/muf_read.h) | **читатель MUF на C**: через callback — файл, буфер, браузер — CRC каждого блока, голова и её группы, значения сырые и физические, каждая буква типа |
| [`muf/muf_view.c`](muf/muf_view.c), [`muf/muf_view.h`](muf/muf_view.h) | **читатель MUF для страницы в браузере** (WebAssembly, 14 кБ без символов): группы записи и их шаги, значение группы в окне, нарисованное так, как рисует осциллограф, — каждый столбец пикселей его наименьшее и наибольшее, отсутствующее значение пропущено; до трёх значений за одно чтение файла; окно находится двоичным поиском по индексным блокам, так что длинная запись читается там, где показывается; блоки передаёт страница по запросу модуля |
| [`tools/muf_view.mjs`](tools/muf_view.mjs) | `muf_view.wasm`, запущенный в Node, вызовы страницы сделаны так, как их делает страница |
| [`VMFE.md`](VMFE.md), [`vmfe/`](vmfe/) | **VMFE**, Volkov Matroshka File Explorer — один файл HTML, открытый в браузере, ничего не устанавливается и никуда не отправляется: две панели над папками компьютера и над тем, что лежит в файлах MUF и MLF; значения записи показаны с их временем, нарисованы, проверены на повреждения и сохранены в CSV или SQLite; части файла MLF показаны списком; файлы копируются, перемещаются, переименовываются и удаляются; на пяти языках |
| [`tools/muf2csv.c`](tools/muf2csv.c) | MUF в CSV на C, файл на поток |
| [`tools/mufwrite.py`](tools/mufwrite.py), [`tools/muf.py`](tools/muf.py) | **писатель и читатель на Python** — близнецы C, проверенные на компьютере без компиляции; читатель проверяет индекс и пишет CSV |
| [`tools/muf2gpx.c`](tools/muf2gpx.c), [`tools/muf2gpx.py`](tools/muf2gpx.py) | **MUF в GPX**, близнецы на C и Python, одни и те же байты: положение, найденное по своему описанию, — два значения в градусах, высота в метрах, — время каждой точки от начала головы и частоты потока, отсутствующий фикс пропущен |
| [`MLF.md`](MLF.md) | **MLF**, Matroshka Log File — динамический контейнер рядом с MUF: записи любой длины по мере поступления, кодек, выбранный для каждого сегмента, описание, растущее от конца файла и способное меняться посреди файла; профиль на его ядре для каждого применения |
| [`NRC.md`](NRC.md) | **NRC**, NIC Rice Codec — целочисленные ряды без потерь в один битовый поток: предсказание, код Райса для остатка, никакой таблицы; переносится сегментом MLF или упаковывает данные другого контейнера |
| [`mlf/mlf.c`](mlf/mlf.c), [`mlf/mlf.h`](mlf/mlf.h), [`nrc/nrc.c`](nrc/nrc.c), [`nrc/nrc.h`](nrc/nrc.h) | **ядра MLF и NRC на C99**, их единственные зависимости — malloc и free |
| [`tools/mlf.py`](tools/mlf.py), [`tools/nrc.py`](tools/nrc.py) | **те же ядра на Python**, близнецы C |
| [`mseed/mseed.c`](mseed/mseed.c), [`tools/mseed.py`](tools/mseed.py) | **miniSEED 2.4** — целые числа как Steim-2 в записях по 512 Б, блокеты 1000 и 1001, биты качества, рядом FDSN StationXML 1.2; не привязаны ни к какому контейнеру; близнецы |
| [`iaga/iaga.c`](iaga/iaga.c), [`tools/iaga.py`](tools/iaga.py) | **IAGA-2002** — сутки магнитометра, минутные значения гауссовым фильтром INTERMAGNET или секундные значения, более частые отсчёты приведены к 1 Гц фильтром нижних частот; не привязаны ни к какому контейнеру; близнецы |
| [`tools/muf2mseed.c`](tools/muf2mseed.c), [`tools/muf2mseed.py`](tools/muf2mseed.py), [`tools/muf2iaga.c`](tools/muf2iaga.c), [`tools/muf2iaga.py`](tools/muf2iaga.py) | **MUF в miniSEED и в IAGA-2002**, значения найдены по своему описанию в голове; близнецы |
| [`tools/mlfseries.h`](tools/mlfseries.h), [`tools/mlfseries.c`](tools/mlfseries.c), [`tools/mlfseries.py`](tools/mlfseries.py) | **разъём для клея программы**: пройденная серия файлов MLF, применённые конфигурации, каждый сегмент передан клею для его профиля (выше, *Как это работает*) |
| [`tools/mlf2mseed.c`](tools/mlf2mseed.c), [`tools/mlf2mseed.py`](tools/mlf2mseed.py), [`tools/mlf2iaga.c`](tools/mlf2iaga.c), [`tools/mlf2iaga.py`](tools/mlf2iaga.py) | **MLF в miniSEED и в IAGA-2002** через клей программы; близнецы |
| [`tools/mlf2csv.c`](tools/mlf2csv.c), [`tools/mlf2csv.py`](tools/mlf2csv.py) | **MLF в CSV** через клей программы: названные каналы одной частоты в одной таблице — время в UTC, затем сырое значение каждого канала; близнецы |
| [`tools/nrcmeasure.py`](tools/nrcmeasure.py) | **NRC, измеренный против Steim-2** на записанных рядах, miniSEED или IAGA-2002, для каждой длины сегмента и каждого режима, `--ref` кодирует парные каналы друг относительно друга, — инструмент за `NRC.md` §8 |
| [`BOOTLOG.md`](BOOTLOG.md) | **журнал загрузки**, одна запись для каждого устройства — 64 Б на запуск, последние 64 хранятся и без питания: причина сброса, прошивка, каждый шаг запуска с его временем и результатом, сколько длился запуск, как закончилась работа и её последние слова; та же запись читается как тот же текст, запуск на строку, в `BOOT.LOG` на диске устройства и тем, кто читает записи через его связь |
| [`bootlog/bootlog.c`](bootlog/bootlog.c), [`bootlog/bootlog.h`](bootlog/bootlog.h), [`tools/bootlog.py`](tools/bootlog.py) | **запись журнала загрузки и её строка**, близнецы на C и Python, одни и те же байты: новая запись, слово шага, запись, упакованная и прочитанная с её CRC, место в кольце, строка, написанная собственными именами устройства; в C никакого выделения памяти |
| [`NRF.md`](NRF.md), [`nrf/`](nrf/) | **для устройства на Nordic nRF54 и nPM1300**, на nRF Connect SDK: PMIC — его события, кабель, ship mode, ветви питания, конец заряда; двухцветный светодиод на его драйверах, с его узорами; указатель заряда Nordic, получающий данные каждую секунду, его состояние хранит устройство; проверка VBUS: MCUboot ждёт команду на порту USB, только когда подключён кабель. Собрано только для устройства, без близнеца на Python; на оборудовании не запускалось |
| [`tests/`](tests/) | близнецы, проверенные друг по другу: файл регистратора на 60 с при 1 кГц, записанный на C и на Python, **одинаковый байт в байт**, прочитанный обоими читателями в **одинаковый CSV байт в байт**, и его содержимое проверено; трек, экспортированный в GPX обоими близнецами, одинаковый байт в байт; образцовый файл MLF, записанный на C и на Python, одинаковый байт в байт, каждый ряд прочитан обратно, случайные ряды прогнаны туда и обратно через NRC; MUF и MLF в miniSEED и IAGA-2002 и MLF в CSV, оба близнеца — одни и те же байты, ObsPy читает записи там, где он установлен; оба контейнера прочитаны через свои зеркала с уничтоженной головой; `muf_view`, собранный для браузера и для компьютера, — одни и те же байты, каждый столбец — наименьшее и наибольшее из шагов читателя на Python, секунда из минуты прочитана через индекс в 237 блоках из 3565; движок VMFE, запущенный в Node: его сырой CSV — та же таблица, что у `muf2csv`, его CSV и файл SQLite — значения читателя на Python, части файла MLF — такие, какими их даёт читатель на Python, его тексты полны на пяти языках, страница пройдена клавишами в Chromium, где есть Playwright; записи журнала загрузки, упакованные на Python и снова на C, — одни и те же байты, их строки — одни и те же байты с именами устройства и без них, таблица `BOOTLOG.md` сосчитана до её 64 Б, а её примеры — строки, которые пишет код |
| [`CONTRIBUTING.md`](CONTRIBUTING.md) | как приходит изменение |

Запуск тестов: `python3 tests/test_muf.py`, `test_gpx.py`, `test_mlf.py`, `test_mseed.py`,
`test_iaga.py`, `test_mlf_export.py`, `test_bootlog.py` (компилятор C и Python 3), `test_vmfe.py`
(ещё Node) и `test_view.py` (ещё clang с libc WASI и Node); `test_iaga_reference.py` сверяет
фильтры с SciPy, а при заданных `BDV_SEC` и `BDV_MIN` — собственные минуты Будкова с его
секундами.

**Ряды, на которых измерен `NRC.md`**, — открытые данные, скачанные как есть:

```
curl -o morc_quiet.mseed "https://geofon.gfz.de/fdsnws/dataselect/1/query?net=GE&sta=MORC&cha=HH?&starttime=2024-01-10T00:00:00&endtime=2024-01-10T00:20:00"
curl -o morc_noto.mseed "https://geofon.gfz.de/fdsnws/dataselect/1/query?net=GE&sta=MORC&cha=HH?&starttime=2024-01-01T07:20:00&endtime=2024-01-01T07:40:00"
curl -o bdv_20240110.sec "https://imag-data.bgs.ac.uk/GIN_V1/GINServices?Request=GetData&format=IAGA2002&testObsys=0&observatoryIagaCode=BDV&samplesPerDay=second&dataStartDate=2024-01-10&dataDuration=1&publicationState=adj-or-rep&orientation=native"
curl -o bdv_20240110.min "https://imag-data.bgs.ac.uk/GIN_V1/GINServices?Request=GetData&format=IAGA2002&testObsys=0&observatoryIagaCode=BDV&samplesPerDay=minute&dataStartDate=2024-01-10&dataDuration=1&publicationState=adj-or-rep&orientation=native"
python3 tools/nrcmeasure.py morc_quiet.mseed morc_noto.mseed --seconds 1,2,4,8,16,32
python3 tools/nrcmeasure.py bdv_20240110.sec --seconds 8,64,512,4096
BDV_SEC=bdv_20240110.sec BDV_MIN=bdv_20240110.min python3 tests/test_iaga_reference.py
```

`nrcmeasure.py` читает miniSEED через ObsPy, а IAGA-2002 сам; трасса — один целочисленный ряд, а
ширина поля — наименьшая целая ширина в байтах, в которую помещаются её значения.

## Что открыто

Ещё экспорт — ULog, EDF, C3D — каждый тогда, когда он понадобится проекту. Модули nRF ждут
устройства на столе.

Программы — под лицензией MIT, см. [LICENSE](LICENSE).

## Благодарности

ИИ-ассистенту Claude (Anthropic) — за большую помощь в работе над этим проектом.

Vive la résistance ! ✊
