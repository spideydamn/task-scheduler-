# Шедулер задач

## Описание

Реализация планировщика задач для выполнения графа вычислений, где каждая задача может зависеть от результатов других задач. Проект включает механизм отложенных вычислений с возможностью связывания задач через зависимости.

## Особенности

- Поддержка задач с 0, 1 или 2 аргументами
- Автоматическое определение порядка выполнения задач на основе зависимостей
- Типобезопасное извлечение результатов
- Отложенное выполнение до явного вызова executeAll()

## Структура проекта

```
bin/
    main.cpp       # Пример использования
lib/
    scheduler.h    # Основной класс TTaskScheduler
    task.h         # Базовые классы задач и FutureTaskResult
    any.h          # Реализация типа any для хранения произвольных значений
    space.h        # Пустой класс для отсутствующих аргументов
tests/
    scheduler_test.cpp       # Тесты на Google Test
```

## Пример использования

```cpp
float a = 1;
float b = -2;
float c = 0;

TTaskScheduler scheduler;

auto id1 = scheduler.add([](float a, float c){return -4 * a * c;}, a, c);
auto id2 = scheduler.add([](float b, float v){return b * b + v;}, b, scheduler.getFutureResult<float>(id1));
auto id3 = scheduler.add([](float b, float d){return -b + std::sqrt(d);}, b, scheduler.getFutureResult<float>(id2));
auto id4 = scheduler.add([](float b, float d){return -b - std::sqrt(d);}, b, scheduler.getFutureResult<float>(id2));
auto id5 = scheduler.add([](float a, float v){return v/(2*a);}, a, scheduler.getFutureResult<float>(id3));
auto id6 = scheduler.add([](float a, float v){return v/(2*a);}, a, scheduler.getFutureResult<float>(id4));

scheduler.executeAll();

std::cout << "x1 = " << scheduler.getResult<float>(id5) << std::endl;
std::cout << "x2 = " << scheduler.getResult<float>(id6) << std::endl;
```

## Сборка и тестирование

### Требования
- Компилятор с поддержкой C++17
- CMake ≥ 3.10
- Google Test

## Ограничения реализации

- Все параметры задач должны быть CopyConstructible
- Максимальное количество аргументов задачи - 2
- Для отсутствующих аргументов используется специальный тип Space

## Особенности реализации

- Используется типобезопасная обертка any для хранения результатов
- Применяется техника Type Erasure для работы с различными типами задач
- Используются умные указатели для управления временем жизни задач