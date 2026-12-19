# ООП на C++17


| № | Задача и разбор | Уровень | Тема |
|---|---|---|---|
| 355 | [Социальная сеть](skills/355_twitter/README.md) | Medium | Наблюдатели и виды публикаций |
| 1396 | [Метрополитен](skills/1396_underground/README.md) | Medium | Поездки и тарифные стратегии |
| 3508 | [Маршрутизатор](skills/3508_router/README.md) | Medium | Политики обработки очереди |
| 341 | [Вложенные списки](skills/341_iterator/README.md) | Medium | Составные объекты и итераторы |
| 2296 | [Текстовый редактор](skills/2296_editor/README.md) | Hard | Команды с отменой и повтором |
| 736 | [Интерпретатор Lisp](skills/736_lisp/README.md) | Hard | Дерево выражений и области видимости |
| Свой проект | [Планировщик процессора](skills/cpu/README.md) | Авторская | Диспетчеризация, фабрика и события |

[Как читать диаграммы и разбирать решения](Leetcode.md)

## Сборка и проверка

Нужны CMake 3.20+ и компилятор C++17. Из корня репозитория выполнить команды по очереди.

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_TRY_COMPILE_CONFIGURATION=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
~~~

Для Windows с Visual Studio и Ninja надо открыть x64 Native Tools Command Prompt, добавить `-G Ninja` в первую команду и использовать пустой каталог сборки. Запуск демонстрации первой задачи через CMake одинаков для разных генераторов.

~~~sh
cmake --build build --config Release --target run_355_twitter
~~~

Чтобы запустить другую задачу, после `run_` подставить имя её папки из `skills`. Для проверки одной задачи добавить к команде CTest фильтр, например `-R 355_twitter`.

## Что находится в папке задачи

- `README.md` содержит условие, четыре раздела с разбором, UML, пример и вопрос для защиты.
- `solution.hpp` содержит классы. Каждый пример собирается отдельно.
- `demo.cpp` показывает результат работы в консоли.
- `tests.cpp` проверяет поведение с помощью [CHECK](tests/check.hpp), в том числе в Release.

Ссылки на LeetCode ведут к источникам условий. 
