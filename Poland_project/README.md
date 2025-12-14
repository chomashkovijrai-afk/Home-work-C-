# Home-work-C-
# RPN Calculator

![CI Status](https://github.com/username/rpn-calculator/actions/workflows/cpp-test.yml/badge.svg)
![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)

## Описание проекта

Калькулятор выражений в обратной польской записи (RPN) на C++. Читает выражения из `input.txt`, вычисляет и записывает результаты в `output.txt`.

## Пример использования

**input.txt:**
```text
3 2 - 1 +
2 12 6 / -
```

**output.txt:**
```text 
3 2 - 1 + = 2
2 12 6 / - = 0
```


## Инструкция по сборке и запуску

**Требования:** g++ или clang++

С Makefile:

make ./rpn_calculator      # сборка
make clean  # очистка
