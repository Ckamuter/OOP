# ООП на C++17 • шесть задач LeetCode и одна авторская

Что должен помнить объект между вызовами методов? В очереди достаточно знать, где лежит первый элемент и сколько мест занято. В массиве со снимками нужно уметь восстановить прошлое значение. В каждой задаче устройство класса зависит от того, на какие вопросы ему предстоит отвечать.

| Задача и условие | Код | Что показать на защите |
|---|---|---|
| [622. Design Circular Queue](https://leetcode.com/problems/design-circular-queue/) | [MyCircularQueue](skills/622_circular_queue.cpp) | Как различить полную и пустую очередь |
| [707. Design Linked List](https://leetcode.com/problems/design-linked-list/) | [MyLinkedList](skills/707_linked_list.cpp) | Кто владеет узлом и что происходит при удалении |
| [729. My Calendar I](https://leetcode.com/problems/my-calendar-i/) | [MyCalendar](skills/729_calendar.cpp) | Почему достаточно проверить двух соседей |
| [901. Online Stock Span](https://leetcode.com/problems/online-stock-span/) | [StockSpanner](skills/901_stock_span.cpp) | Как свернуть несколько дней в одну запись |
| [1146. Snapshot Array](https://leetcode.com/problems/snapshot-array/) | [SnapshotArray](skills/1146_snapshot_array.cpp) | Как читать старые значения без копирования массива |
| [295. Find Median from Data Stream](https://leetcode.com/problems/find-median-from-data-stream/) | [MedianFinder](skills/295_median_finder.cpp) | Как две очереди с приоритетом поддерживают медиану |
| [Авторская • Цепочка радиомаяков](BeaconLine.md) | [BeaconLine](skills/custom_beacon_line.cpp) | Почему запасной маяк иногда не улучшает связь |

[Разбор семи задач](Leetcode.md) объясняет, где пригодится каждая задача, чему она учит, как выбрать алгоритм и как реализовать его в классе. Для самостоятельной тренировки можно сначала прочитать [условие задачи о маяках](BeaconLine.md) и попробовать решить её до просмотра разбора.

## Как запустить

Для LeetCode выберите C++ и замените шаблон содержимым одного из шести файлов с числовым префиксом в `skills`. Секция под `#ifdef LOCAL_TESTS` останется выключенной. Авторская задача запускается локально.

Для локальной проверки всех семи классов нужен компилятор C++17 и CMake 3.20 или новее. Откройте терминал в каталоге с `CMakeLists.txt` и выполните команды по очереди.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_TRY_COMPILE_CONFIGURATION=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

На Windows проверена сборка в x64 Native Tools Command Prompt с MSVC 19.52, Ninja и CMake 4.3.1. Для её повторения добавьте `-G Ninja` в первую команду и используйте пустой каталог сборки. Параметр `CMAKE_TRY_COMPILE_CONFIGURATION` включает Release и для пробной компиляции CMake. В этом режиме прошли все 7 наборов CTest.

Для проверки одной задачи с GCC можно обойтись без CMake.

```sh
g++ -std=c++17 -DLOCAL_TESTS skills/729_calendar.cpp -o calendar
./calendar
```

При прямом запуске успешная проверка завершается с кодом 0 без вывода. При ошибке [CHECK](tests/check.hpp) выводит файл, строку и выражение. Проверки работают и в Release. Каждый тест обращается только к публичным методам класса.

## Что объединяет решения

У каждого класса есть инвариант — свойство, которое должно сохраняться после каждой успешной операции. Например, календарь хранит непересекающиеся встречи. Если бы клиент мог напрямую вставить запись в `events`, алгоритм проверки соседей перестал бы быть надёжным. Поэтому поле закрыто, а изменить расписание можно только через `book`.

Классы используют композицию. Например, `MedianFinder` содержит две очереди и сам согласует их размеры. Общего интерфейса для календаря и очереди здесь нет. Наследование не требуется.
